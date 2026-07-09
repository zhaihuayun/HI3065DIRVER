/*****************************************************************************
 * file name:   cmp_main_init.c
 * description: Compressor control power-on and restart initialisation.
 *****************************************************************************/
#include "cmp_main_init.h"
#include "cmp_ctrl.h"
#include "user_math.h"
#include "ctrl_defines.h"

CmpCtrlHandle g_cmpCtrl;

/* Load a conservative default parameter set.  On the real board these are
 * overwritten by CmpCtrl_E2Data_Read() from EEPROM. */
static void CmpCtrl_DefaultParam(CmpCtrlHandle *p)
{
    MotorParHandle *m = &p->mtrPar;

    m->polePair = (float)MTR_MOOR_POLE_PAIR;
    m->rsOhm    = 0.5f;
    m->ld_H     = 0.005f;
    m->lq_H     = 0.010f;
    m->fluxWb   = 0.05f;
    m->jKgm2    = 0.0001f;
    m->ldMax    = 0.005f;  m->ldMin = 0.002f;
    m->lqMax    = 0.010f;  m->lqMin = 0.004f;
    m->ldGain   = 0.0f;    m->lqGain = 0.0f;
    MotorParam_Init(m);

    p->spdWeMin        = m->pi2PolePair * 10.0f;   /* ~10 rps electrical */
    p->spdWeMax        = m->pi2PolePair * 120.0f;
    p->spdWeLowerLimit = m->pi2PolePair * 6.0f;
    p->spdWeAccSet     = m->pi2PolePair * 3.0f;    /* rps/s */
    p->spdWeDecSet     = m->pi2PolePair * 3.0f;
    p->spdWeAccMin     = m->pi2PolePair * 0.5f;
    p->spdWeErrFilterGain = 0.05f;

    p->cmpCurSampleGain   = MCU_AD_CONVER_REF_VOL / MCU_AD_CONVER_ACCURACY;
    p->idqFbkFilterCoef   = 0.2f;
    p->idqFbkFilterCoef2  = 0.05f;
    p->isFbkFilterCoef    = MTR_LPF_50MS_IM_GAIN;

    p->overCurrSoftwareLimit = 30.0f;
    p->overVoltCheckValLimit = 410.0f;
    p->underVoltCheckValLimit = 150.0f;
    p->ipmTempOverCheckValMax = 3600;
    p->ipmTempRecoverCheckValMin = 2000;

    p->startStableNum = 3125;   /* 0.5 s at 6.25 kHz */
    p->restartWaitNum = 6250;
    p->restartAllowNum = 3;

    /* Regulator gains. */
    p->acrCtrl.bandWidthFbBegin = 200.0f;
    p->acrCtrl.bandWidthFbFinal = 800.0f;
    p->acrCtrl.bandWidthFbStep  = 1.0f;
    p->acrCtrl.ctrlFb           = MTR_ACR_RUN_PERIOD;
    p->acrCtrl.idKpInit = m->ld_H * PI2 * p->acrCtrl.bandWidthFbBegin;
    p->acrCtrl.iqKpInit = m->lq_H * PI2 * p->acrCtrl.bandWidthFbBegin;
    p->acrCtrl.idqKiInit = m->rsOhm * PI2 * p->acrCtrl.bandWidthFbBegin * MTR_ACR_RUN_PERIOD;
    p->acrCtrl.idKpStep = m->ld_H * PI2 * p->acrCtrl.bandWidthFbStep;
    p->acrCtrl.iqKpStep = m->lq_H * PI2 * p->acrCtrl.bandWidthFbStep;
    p->acrCtrl.idqKiStep = m->rsOhm * PI2 * p->acrCtrl.bandWidthFbStep * MTR_ACR_RUN_PERIOD;

    p->pllCtrl.initKp = 2.0f * PI2 * CP_FS_FREQ_FB;
    p->pllCtrl.initKi = (PI2 * CP_FS_FREQ_FB) * (PI2 * CP_FS_FREQ_FB) * MTR_ACR_RUN_PERIOD;
    p->pllCtrl.upperLimit =  p->spdWeMax;
    p->pllCtrl.lowerLimit = -p->spdWeMax;

    p->cmpAsrCtrl.initKp = 0.02f;
    p->cmpAsrCtrl.initKi = 0.0005f;
    p->cmpAsrCtrl.torque_max = 20.0f;
    p->cmpAsrCtrl.ctrlFb = MTR_ASR_RUN_PERIOD;

    p->thetaCompKMin = 0.0f;
    p->thetaCompKMax = 1.0f;
}

void mtr_preheat_var_reset(void)
{
    PreheatHandle *ph = &g_cmpCtrl.preHeatCtrl;
    ph->preHeatStep = 0;
    ph->preHeatCnt = 0;
    ph->preHeatPowUpFlg = 0;
    ph->preHeatRunTime = 0;
    ph->preOmega = 0.0f;
}

void CmpCtrl_ReStart_Init(CmpCtrlHandle *pCtrl)
{
    pCtrl->staMach = CMP_STA_IDLE;
    pCtrl->runState = MTR_ZERO_SPEED;
    pCtrl->modeState = NORMAL_MODE;
    pCtrl->accDecState = 0;
    pCtrl->faultErrCode = MTR_ERROR_NULL;
    pCtrl->spdWeRef = 0.0f;
    pCtrl->spdWeFbk = 0.0f;
    pCtrl->spdWePll = 0.0f;
    pCtrl->thetaFbk = 0.0f;
    pCtrl->thetaDelt = 0.0f;
    pCtrl->idqRef.d = 0.0f;
    pCtrl->idqRef.q = 0.0f;
    pCtrl->idqFbk.d = 0.0f;
    pCtrl->idqFbk.q = 0.0f;
    pCtrl->idqFbkFilted.d = 0.0f;
    pCtrl->idqFbkFilted.q = 0.0f;
    pCtrl->udqAcr.d = 0.0f;
    pCtrl->udqAcr.q = 0.0f;
    pCtrl->curOffsetCalcCnt = 0;
    pCtrl->curOffsetCalcSum = 0;

    Acr_Ctrl_Init(&pCtrl->acrCtrl);
    Pll_Ctrl_Init(&pCtrl->pllCtrl);
    pCtrl->cmpAsrCtrl.kp = pCtrl->cmpAsrCtrl.initKp;
    pCtrl->cmpAsrCtrl.ki = pCtrl->cmpAsrCtrl.initKi;
    pCtrl->cmpAsrCtrl.integral = 0.0f;
    Obs_Ctrl_Init(&pCtrl->obsCtrl, &pCtrl->mtrPar);
    Mtpa_Ctrl_Init(&pCtrl->mtpaCtrl, &pCtrl->mtrPar);
    Volt_Decp_Init(&pCtrl->voltDecp, &pCtrl->mtrPar);
    mtr_preheat_var_reset();
}

void CmpCtrl_PowerOn_Init(void)
{
    CmpCtrlHandle *p = &g_cmpCtrl;

    /* Zero the whole handle first. */
    unsigned char *b = (unsigned char *)p;
    unsigned int i;
    for (i = 0; i < sizeof(CmpCtrlHandle); i++) {
        b[i] = 0;
    }

    CmpCtrl_DefaultParam(p);
    CmpCtrl_ReStart_Init(p);
    mtr_motor_ctrl_init(p);
    p->powerReadyFlag = MTR_FLG;
}
