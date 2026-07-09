/*****************************************************************************
 * file name:   fan_main_task.c
 * description: Fan cyclic tasks and main-loop parameter service.
 *   PwmTime_Task    : current loop + SVPWM, once per PWM period
 *   0p32msTime_Task : state machine, speed loop, protections
 *   MainLoop_Task   : background EEPROM parameter service
 *****************************************************************************/
#include "fan_ctrl.h"
#include "clarke_trans.h"
#include "park_trans.h"
#include "user_math.h"
#include "ctrl_defines.h"
#include "e2_data_deal.h"
#include "mcu_ctrl_io.h"

extern unsigned short FanFaultCode_Get(void);

static void fan_current_loop(FanCtrlHandle *p)
{
    AxisAlBe ualbe;
    float overMod;

    Curr_Sample_Calc(&p->curPhaSample, &p->iuvwFbk);
    Clarke_Calc(&p->iuvwFbk, &p->ialbeFbk);
    Park_Calc(&p->ialbeFbk, &p->trigVal, &p->idqFbk);

    p->idqFbkFilted.d = User_Lpf(p->idqFbkFilted.d, p->idqFbk.d, p->idqFilterCoef);
    p->idqFbkFilted.q = User_Lpf(p->idqFbkFilted.q, p->idqFbk.q, p->idqFilterCoef);
    p->iphRms = Sqrt_Asm(p->idqFbk.d * p->idqFbk.d + p->idqFbk.q * p->idqFbk.q);
    p->iphFilt = User_Lpf(p->iphFilt, p->iphRms, p->iphFilterCoef);

    overMod = p->udcFilted * SQR3BY1;
    Volt_Decp_Exec(&p->voltDecp, &p->idqFbkFilted, p->pllCtrl.ctrlFb, &p->udqDecp);
    Acr_Ctrl_Exec(&p->acrCtrl, &p->idqRef, &p->idqFbkFilted, overMod, &p->udqAcr);

    /* Total voltage vector -> stationary frame -> SVPWM. */
    {
        AxisDq udqTot;
        udqTot.d = p->udqAcr.d + p->udqDecp.d;
        udqTot.q = p->udqAcr.q + p->udqDecp.q;
        InvPark_Calc(&udqTot, &p->trigVal, &ualbe);
    }
    p->usDecp = Sqrt_Asm(p->udqAcr.d * p->udqAcr.d + p->udqAcr.q * p->udqAcr.q);
    if (p->udcFilted > 1.0f) {
        p->usDivUdcRatio = p->usDecp / p->udcFilted;
    }
    SvPwm_Curr_Triger_Exec(&p->svPwmCurTrg, &ualbe, p->udcFilted);
}

/* Rotor angle estimation shared by start-up and closed loop. */
static void fan_angle_estimate(FanCtrlHandle *p)
{
    p->thetaDelt = Theta_Delt_Calc(&p->thetaDeltCalc, &p->udqAcr, &p->idqFbkFilted,
                                   p->pllCtrl.ctrlFb);
    p->thetaDeltFilted = User_Lpf(p->thetaDeltFilted, p->thetaDelt, p->thetaDeltFilterCoef);
    p->spdWeFbk = Pll_Ctrl_Exec(&p->pllCtrl, p->thetaDelt);
    p->thetaFbk = User_AngleNorm(p->thetaFbk + p->spdWeFbk * p->periodPllCtrlSec);
    User_GetSinCos(p->thetaFbk, &p->trigVal);
}

void FanCtrl_PwmTime_Task(FanCtrlHandle *pCtrl)
{
    switch (pCtrl->staMach) {
        case FAN_MACH_IDLE:
            return;
        case FAN_MACH_OFFSET:
            Curr_Offset_Calc(&pCtrl->curPhaSample);
            return;
        case FAN_MACH_BOOTSTRAP:
            return;
        case FAN_MACH_WINDDETECT:
            Wind_Detect_Run(&pCtrl->windDetect);
            fan_current_loop(pCtrl);
            return;
        case FAN_MACH_STARTUP:
            Start_Up_Run(&pCtrl->startUp);
            pCtrl->idqRef.d = pCtrl->startUp.idqRef.d;
            pCtrl->idqRef.q = pCtrl->startUp.idqRef.q;
            pCtrl->thetaFbk = User_AngleNorm(pCtrl->thetaFbk +
                                             pCtrl->startUp.weRef * pCtrl->periodPwmSec);
            User_GetSinCos(pCtrl->thetaFbk, &pCtrl->trigVal);
            fan_current_loop(pCtrl);
            fan_angle_estimate(pCtrl);
            break;
        case FAN_MACH_CLOSELOOP:
            fan_current_loop(pCtrl);
            fan_angle_estimate(pCtrl);
            break;
        default:
            break;
    }

    OverCurrSoftwareCheck(&pCtrl->faultDeal, &pCtrl->iuvwFbk);
    LossSyncErrCheck(&pCtrl->faultDeal, pCtrl->thetaDeltFilted);
}

void FanCtrl_0p32msTime_Task(FanCtrlHandle *pCtrl)
{
    /* Bus voltage feedback. */
    pCtrl->udcFilted = User_Lpf(pCtrl->udcFilted,
                                (float)PfcCtrl_voltBusADValue_Get() * MTR_ED_VOL_RATIO,
                                pCtrl->udcFilterCoef);

    switch (pCtrl->staMach) {
        case FAN_MACH_IDLE:
            pCtrl->Func_PwmOutput_Disable();
            if (pCtrl->startCmd == MTR_START && FanFaultCode_Get() == FAN_ZERO_SPEED) {
                pCtrl->staMach = FAN_MACH_OFFSET;
                pCtrl->curPhaSample.currOffsetSta = 0;
                pCtrl->curPhaSample.currOffsetCnt = 0;
            }
            break;

        case FAN_MACH_OFFSET:
            if (pCtrl->curPhaSample.currOffsetSta != 0) {
                pCtrl->staMach = FAN_MACH_BOOTSTRAP;
                pCtrl->bootStrapCnt = 0;
                pCtrl->Func_BootStrap_Enable();
            }
            break;

        case FAN_MACH_BOOTSTRAP:
            if (++pCtrl->bootStrapCnt >= 100) {
                pCtrl->Func_BootStrap_Disable();
                pCtrl->Func_PwmOutput_Enable();
                pCtrl->staMach = FAN_MACH_WINDDETECT;
            }
            break;

        case FAN_MACH_WINDDETECT:
            if (pCtrl->windDetect.detectStatus != 0) {
                pCtrl->staMach = FAN_MACH_STARTUP;
                Start_Up_Init(&pCtrl->startUp);
            }
            break;

        case FAN_MACH_STARTUP:
            if (pCtrl->startUp.closeLoopFlag != 0) {
                pCtrl->staMach = FAN_MACH_CLOSELOOP;
                pCtrl->spdWeRef = pCtrl->startUp.weRef;
            }
            break;

        case FAN_MACH_CLOSELOOP: {
            float torque;
            pCtrl->spdWeRef = Spd_Ctrl_Exec(&pCtrl->spdCtrl, pCtrl->spdWeRef,
                                            pCtrl->spdWeSet, pCtrl->iphFilt);
            torque = Asr_Ctrl_Exec(&pCtrl->asrCtrl, pCtrl->spdWeRef, pCtrl->spdWeFbk);
            pCtrl->torqueVal = torque;
            pCtrl->idqRef.q = Curr_Ref_Calc(&pCtrl->curRefCalc, torque, pCtrl->thetaDeltFilted);
            pCtrl->idqRef.d = pCtrl->curRefCalc.idFilted;
            if (pCtrl->startCmd == MTR_STOP) {
                pCtrl->staMach = FAN_MACH_IDLE;
                FanCtrl_ReStart_Init(pCtrl);
            }
            break;
        }
        default:
            pCtrl->staMach = FAN_MACH_IDLE;
            break;
    }

    /* Slow protections and stage feedback. */
    spdEstFluctErrCheck(&pCtrl->faultDeal, pCtrl->spdWeRef, pCtrl->spdWeFbk);
    OverLoadErrCheck(&pCtrl->faultDeal, pCtrl->iphFilt);
    pCtrl->faultErrorCode = FanFaultCode_Get();
    if (pCtrl->faultErrorCode != FAN_ZERO_SPEED) {
        pCtrl->staMach = FAN_MACH_IDLE;
        pCtrl->Func_PwmOutput_Disable();
        pCtrl->ctrlStage = FAN_STA_FAULT;
    }
}

void FanCtrl_MainLoop_Task(void)
{
    /* Background: keep the working parameter set in sync with EEPROM. */
    if (fanEpromDataReady == MTR_FLG) {
        FanCtrl_Param_Updata();
    }
}
