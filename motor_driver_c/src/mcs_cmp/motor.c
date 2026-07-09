/*****************************************************************************
 * file name:   motor.c
 * description: Compressor field-oriented current loop, speed loop, rotor
 *              angle estimation and speed ramping.
 *****************************************************************************/
#include "cmp_ctrl.h"
#include "clarke_trans.h"
#include "park_trans.h"
#include "user_math.h"
#include "ctrl_defines.h"

/* Globals mirrored from the original cmp_main_task.c. */
float thetaStartup   = 0.0f;
float mtr_speed_ref  = 0.0f;
float mtr_mec_speed_hz = 0.0f;
unsigned char asr_up_stop_check = 0;

void mtr_motor_ctrl_init(CmpCtrlHandle *pCtrl)
{
    MotorParam_Init(&pCtrl->mtrPar);
    Acr_Ctrl_Init(&pCtrl->acrCtrl);
    Pll_Ctrl_Init(&pCtrl->pllCtrl);
}

void mtr_machine_ldq_calc(void)
{
    CmpCtrlHandle *p = &g_cmpCtrl;
    MotorParam_LdqUpdate(&p->mtrPar, p->idqRef.d, p->idqRef.q);
}

/* Update PLL gains as a function of speed (higher speed -> lower gain). */
void mtr_pll_gain_update(void)
{
    CmpCtrlHandle *p = &g_cmpCtrl;
    float w = fabsf_local(p->spdWePll);

    if (w < p->pllCtrl.kiIncOmengaMin) {
        p->pllCtrl.kp = p->pllCtrl.initKp;
        p->pllCtrl.ki = p->pllCtrl.initKi;
    } else {
        p->pllCtrl.kp = p->pllCtrl.initKp * p->pllCtrl.kpKiRedCoef;
        p->pllCtrl.ki = p->pllCtrl.initKi * p->pllCtrl.kpKiRedCoef;
    }
}

/* Sensor-less rotor angle: integrate the PLL speed, correct with the angle
 * error from the observer. */
void mtr_rotor_angle_est(void)
{
    CmpCtrlHandle *p = &g_cmpCtrl;
    float thetaErr;

    /* Extended back-EMF observer -> angle error. */
    Obs_ExtBemf_Calc(&p->obsCtrl, &p->udqAcr, &p->idqFbkFilted, p->spdWePll,
                     MTR_ACR_RUN_PERIOD);
    thetaErr = Obs_ThetaDelt_Calc(&p->obsCtrl);
    p->thetaDelt = thetaErr;

    /* PLL drives the angle error to zero, output is the speed estimate. */
    mtr_pll_gain_update();
    p->spdWePll = Pll_Ctrl_Exec(&p->pllCtrl, thetaErr);

    /* Integrate the estimated speed to obtain the electrical angle. */
    p->thetaFbk += p->spdWePll * MTR_ACR_RUN_PERIOD;
    p->thetaFbk = User_AngleNorm(p->thetaFbk + p->thetaComp);
    User_GetSinCos(p->thetaFbk, &p->trigVal);
}

/* Outer speed PI, executed at the ASR rate. */
float mtr_asr_pi_ctrl(void)
{
    CmpCtrlHandle *p = &g_cmpCtrl;
    cmpAsrCtrlHandle *asr = &p->cmpAsrCtrl;
    float err = p->spdWeRef - p->spdWeFbk;
    float prop, out;

    prop = asr->kp * err;
    asr->integral += asr->ki * err;
    if (asr->integral > asr->torque_max)  { asr->integral = asr->torque_max; }
    if (asr->integral < -asr->torque_max) { asr->integral = -asr->torque_max; }

    out = prop + asr->integral;
    if (out > asr->torque_max)  { out = asr->torque_max; }
    if (out < -asr->torque_max) { out = -asr->torque_max; }
    p->torqueTotal = out;
    return out;
}

/* Ramp the reference speed towards the command respecting accel/decel. */
void mtr_accel_decel_speed(unsigned char pfc_state)
{
    CmpCtrlHandle *p = &g_cmpCtrl;
    float acc = p->spdWeAccSet * MTR_ASR_RUN_PERIOD;
    float dec = p->spdWeDecSet * MTR_ASR_RUN_PERIOD;
    (void)pfc_state;

    if (p->modeState == OLAD_MODE) {
        acc *= p->spdWeAccDecReduce;
        dec *= p->spdWeAccDecReduce;
    }

    if (p->spdWeRef < p->spdWeSet) {
        p->accDecState = MTR_NORMAL_ACCEL;
        p->spdWeRef += acc;
        if (p->spdWeRef > p->spdWeSet) { p->spdWeRef = p->spdWeSet; }
    } else if (p->spdWeRef > p->spdWeSet) {
        p->accDecState = MTR_NORMAL_DECCEL;
        p->spdWeRef -= dec;
        if (p->spdWeRef < p->spdWeSet) { p->spdWeRef = p->spdWeSet; }
    } else {
        p->accDecState = MTR_PAM_CONST_SPD;
    }
}

void mtr_accel_decel_update(void)
{
    CmpCtrlHandle *p = &g_cmpCtrl;

    /* Filtered speed feedback for the outer loop. */
    p->spdWeFbk = User_Lpf(p->spdWeFbk, p->spdWePll, p->spdWeErrFilterGain);
    mtr_mec_speed_hz = p->spdWeFbk * MTR_CHANGE_TO_MECH_SPEED;
}

/* Update run-state code exposed through the MCP interface. */
void mtr_motor_status_update(void)
{
    CmpCtrlHandle *p = &g_cmpCtrl;

    if (p->staMach == CMP_STA_IDLE) {
        p->runState = MTR_ZERO_SPEED;
        return;
    }
    if (p->modeState == OLAD_MODE) {
        switch (p->accDecState) {
            case MTR_NORMAL_ACCEL: p->runState = MTR_OLA_ACCEL;  break;
            case MTR_NORMAL_DECCEL: p->runState = MTR_OLA_DECCEL; break;
            default: p->runState = MTR_OLA_CONST_SPD; break;
        }
    } else {
        switch (p->accDecState) {
            case MTR_NORMAL_ACCEL: p->runState = MTR_NORMAL_ACCEL; break;
            case MTR_NORMAL_DECCEL: p->runState = MTR_NORMAL_DECCEL; break;
            default: p->runState = MTR_PAM_CONST_SPD; break;
        }
    }
}
