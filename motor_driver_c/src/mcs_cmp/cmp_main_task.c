/*****************************************************************************
 * file name:   cmp_main_task.c
 * description: Compressor cyclic tasks.
 *   PeakPwmTime / ValleyPwmTime : current loop, twice per PWM period
 *   0p16ms / 0p32ms             : rotor angle estimation, speed loop
 *   1ms                         : bus voltage filtering, protections
 *   1s                          : slow protections / statistics
 *****************************************************************************/
#include "cmp_ctrl.h"
#include "user_math.h"
#include "ctrl_defines.h"
#include "mcu_ctrl_io.h"

/* Run the inner d/q current loop for the current control state. */
static void cmp_current_loop(CmpCtrlHandle *p)
{
    AxisDq overMod;

    /* Bus voltage feed for the modulator. */
    p->udcFdbk1MsFilted = User_Lpf(p->udcFdbk1MsFilted,
                                   (float)PfcCtrl_voltBusADValue_Get() * MTR_ED_VOL_RATIO,
                                   MTR_ED_1MS_GAIN);

    /* Available voltage margin (max modulation). */
    overMod.d = p->udcFdbk1MsFilted * SQR3BY1;
    overMod.q = overMod.d;

    Volt_Decp_Exec(&p->voltDecp, &p->idqFbkFilted, p->spdWePll, &p->udqDecp);
    Acr_Ctrl_Exec(&p->acrCtrl, &p->idqRef, &p->idqFbkFilted, overMod.d, &p->udqAcr);

    mtr_mod_ratio_calc();
    mtr_uvw_duty_calc();
    mtr_uvw_duty_modify();
    mtr_ad_trigger_modify();
}

void CmpCtrl_PeakPwmTime_Task(CmpCtrlHandle *pCtrl)
{
    if (pCtrl->staMach == CMP_STA_IDLE) {
        return;
    }
    Curr_Sample_Get();
    cmp_current_loop(pCtrl);
}

void CmpCtrl_ValleyPwmTime_Task(CmpCtrlHandle *pCtrl)
{
    if (pCtrl->staMach == CMP_STA_OFFSET || pCtrl->staMach == CMP_STA_BOOTSTRAP) {
        mtr_get_shunt_ref_ad();
        return;
    }
    if (pCtrl->staMach == CMP_STA_IDLE) {
        return;
    }
    Curr_Sample_Get();
    cmp_current_loop(pCtrl);
}

/* Rotor angle estimation, at the ACR/observer rate. */
void CmpCtrl_0p16msTime_Task(CmpCtrlHandle *pCtrl)
{
    if (pCtrl->staMach >= CMP_STA_KTS_RUN) {
        mtr_rotor_angle_est();
    }
    mtr_over_cur_detect();
    mtr_lost_step_detect();
}

/* Speed loop and MTPA current allocation. */
void CmpCtrl_0p32msTime_Task(CmpCtrlHandle *pCtrl)
{
    float isRef;

    CmpCtrl_Mode_Swtich(pCtrl);

    if (pCtrl->staMach == CMP_STA_MTPA_CTRL ||
        pCtrl->staMach == CMP_STA_FW_CTRL ||
        pCtrl->staMach == CMP_STA_ID_CTRL) {

        mtr_accel_decel_speed(0);
        mtr_accel_decel_update();

        isRef = mtr_asr_pi_ctrl();
        mtr_torque_gctrl(pCtrl);
        isRef = pCtrl->torqueTotal;

        Mtpa_Ctrl_Exec(&pCtrl->mtpaCtrl, isRef, &pCtrl->idqRef);
        mtr_machine_ldq_calc();

        /* Flux weakening when running out of voltage. */
        if (pCtrl->usDivUdcSaturFlag == MTR_FLG) {
            pCtrl->idqRef.d = mtr_flux_weakening_run(&pCtrl->fluxWeakCtrl,
                                                     pCtrl->udqAcr.q, pCtrl->spdWePll,
                                                     pCtrl->usDivUdcRatioNoMax,
                                                     pCtrl->idqRef.d, 0.0f, 0.0f);
        }
    }
    mtr_motor_status_update();
}

void CmpCtrl_1msTime_Task(CmpCtrlHandle *pCtrl)
{
    pCtrl->udcFdbk2MsFilted = User_Lpf(pCtrl->udcFdbk2MsFilted,
                                       pCtrl->udcFdbk1MsFilted, MTR_ED_2MS_GAIN);
    mtr_vol_error_detect();
    mtr_lost_phase_detect();
    (void)pCtrl;
}

void CmpCtrl_1sTime_Task(CmpCtrlHandle *pCtrl)
{
    pCtrl->isFbk50msFilted = User_Lpf(pCtrl->isFbk50msFilted,
                                      pCtrl->isFbkFilted, MTR_LPF_50MS_IM_GAIN);
    mtr_ipm_over_temp_detect();
    mtr_min_spd_error_detect();
    mtr_motor_olp_detect(0.0f);
}
