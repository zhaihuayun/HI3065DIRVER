/*****************************************************************************
 * file name:   fan_main_init.c
 * description: Fan control power-on and restart initialisation, including the
 *              wiring of the hardware callback function pointers.
 *****************************************************************************/
#include "fan_ctrl.h"
#include "user_math.h"
#include "ctrl_defines.h"
#include "mcu_ctrl_io.h"

FanCtrlHandle g_fanCtrl;

static void FanCtrl_DefaultParam(FanCtrlHandle *p)
{
    MotorParHandle *m = &p->mtrPar;

    m->polePair = 4.0f;
    m->rsOhm    = 1.0f;
    m->ld_H     = 0.008f;
    m->lq_H     = 0.012f;
    m->fluxWb   = 0.04f;
    m->ldMax = 0.008f; m->ldMin = 0.004f;
    m->lqMax = 0.012f; m->lqMin = 0.006f;
    MotorParam_Init(m);

    p->spdMaxHz = 120.0f;
    p->spdMinHz = 5.0f;
    p->curSampleGain = MCU_AD_CONVER_REF_VOL / MCU_AD_CONVER_ACCURACY;
    p->periodPwmSec    = MTR_PWM_PERIOD_HALF * 2.0f;
    p->periodPllCtrlSec = MTR_ACR_RUN_PERIOD;
    p->periodAsrCtrlSec = MTR_ASR_RUN_PERIOD;
    p->ipmOverTempValue = 3600.0f;
    p->ipmOverTempRecValue = 2000.0f;
    p->reStartEnaHoldTime = 6250;
    p->reStartAllowCntMax = 3;

    /* Regulator gains. */
    p->acrCtrl.bandWidthFbBegin = 150.0f;
    p->acrCtrl.bandWidthFbFinal = 600.0f;
    p->acrCtrl.bandWidthFbStep  = 1.0f;
    p->acrCtrl.ctrlFb = MTR_ACR_RUN_PERIOD;
    p->acrCtrl.idKpInit = m->ld_H * PI2 * p->acrCtrl.bandWidthFbBegin;
    p->acrCtrl.iqKpInit = m->lq_H * PI2 * p->acrCtrl.bandWidthFbBegin;
    p->acrCtrl.idqKiInit = m->rsOhm * PI2 * p->acrCtrl.bandWidthFbBegin * MTR_ACR_RUN_PERIOD;
    p->acrCtrl.idKpStep = m->ld_H * PI2 * p->acrCtrl.bandWidthFbStep;
    p->acrCtrl.iqKpStep = m->lq_H * PI2 * p->acrCtrl.bandWidthFbStep;
    p->acrCtrl.idqKiStep = m->rsOhm * PI2 * p->acrCtrl.bandWidthFbStep * MTR_ACR_RUN_PERIOD;

    p->pllCtrl.initKp = 2.0f * PI2 * 5.0f;
    p->pllCtrl.initKi = (PI2 * 5.0f) * (PI2 * 5.0f) * MTR_ACR_RUN_PERIOD;
    p->pllCtrl.upperLimit =  PI2 * p->spdMaxHz;
    p->pllCtrl.lowerLimit = -PI2 * p->spdMaxHz;

    p->asrCtrl.kp = 0.01f;
    p->asrCtrl.ki = 0.0002f;
    p->asrCtrl.upperLimit = 10.0f;

    p->thetaDeltCalc.ErrLimit = CP_DELTA_THETA_INPUT_MAX;
    p->thetaDeltCalc.pMtrPar = m;

    p->idqFilterCoef = 0.2f;
    p->iphFilterCoef = MTR_LPF_50MS_IM_GAIN;
    p->udcFilterCoef = MTR_ED_1MS_GAIN;
    p->thetaDeltFilterCoef = 0.1f;

    p->spdCtrl.spdWeSetMin = PI2 * p->spdMinHz;
    p->spdCtrl.spdWeAccRateNormal = PI2 * 2.0f * MTR_ASR_RUN_PERIOD;
    p->spdCtrl.spdWeAccRateLowStable = PI2 * 1.0f * MTR_ASR_RUN_PERIOD;
    p->spdCtrl.spdWeAccRateHighStable = PI2 * 3.0f * MTR_ASR_RUN_PERIOD;
    p->spdCtrl.spdWeAccRateOverLoad = PI2 * 0.5f * MTR_ASR_RUN_PERIOD;
    p->spdCtrl.currFiltCoefStableCtrl = MTR_LPF_50MS_IM_GAIN;
}

void FanCtrl_ReStart_Init(FanCtrlHandle *pCtrl)
{
    pCtrl->staMach = FAN_MACH_IDLE;
    pCtrl->ctrlStage = FAN_STA_IDLE;
    pCtrl->faultErrorCode = FAN_ZERO_SPEED;
    pCtrl->spdWeRef = 0.0f;
    pCtrl->spdWeFbk = 0.0f;
    pCtrl->thetaFbk = 0.0f;
    pCtrl->idqRef.d = 0.0f;
    pCtrl->idqRef.q = 0.0f;
    pCtrl->idqFbk.d = 0.0f;
    pCtrl->idqFbk.q = 0.0f;

    Acr_Ctrl_Init(&pCtrl->acrCtrl);
    Pll_Ctrl_Init(&pCtrl->pllCtrl);
    Asr_Ctrl_Init(&pCtrl->asrCtrl);
    Spd_Ctrl_Init(&pCtrl->spdCtrl);
    Start_Up_Init(&pCtrl->startUp);
    Wind_Detect_Init(&pCtrl->windDetect);
    Curr_Ref_Init(&pCtrl->curRefCalc);
    Fault_Deal_Init(&pCtrl->faultDeal);
    Volt_Decp_Init(&pCtrl->voltDecp, &pCtrl->mtrPar);
}

void FanCtrl_PowerOn_Init(void)
{
    FanCtrlHandle *p = &g_fanCtrl;
    unsigned char *b = (unsigned char *)p;
    unsigned int i;
    for (i = 0; i < sizeof(FanCtrlHandle); i++) {
        b[i] = 0;
    }

    FanCtrl_DefaultParam(p);

    /* Wire the hardware callbacks. */
    p->Func_PoeInt_Enable      = FanCtrl_PoeInt_Enable;
    p->Func_BootStrap_Enable   = FanCtrl_BootStrap_Start;
    p->Func_BootStrap_Disable  = FanCtrl_BootStrap_Stop;
    p->Func_PwmOutput_Enable   = FanCtrl_PwmOutput_Start;
    p->Func_PwmOutput_Disable  = FanCtrl_PwmOutput_Stop;

    /* Wire the SVPWM / current sampling callbacks. */
    SvPwm_Vars_Init(&p->svPwmCurTrg, TWO_RESISTORS);
    p->svPwmCurTrg.Func_PwmDuty_Set = FanCtrl_PwmDuty_Set;
    p->svPwmCurTrg.Func_CurTrigDuty_Set = FanCtrl_CurTrigDuty_Update;
    Curr_Sample_Init(&p->curPhaSample, &p->svPwmCurTrg, p->curSampleGain,
                     FanCtrl_CurrADValueA_Get, FanCtrl_CurrADValueB_Get,
                     FanCtrl_CurrADValueC_Get);
    p->thetaDeltCalc.pMtrPar = &p->mtrPar;
    p->startUp.pMtrPar = &p->mtrPar;
    p->curRefCalc.pMtrPar = &p->mtrPar;

    FanCtrl_ReStart_Init(p);
}
