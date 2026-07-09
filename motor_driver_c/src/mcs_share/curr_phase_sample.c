/*****************************************************************************
 * file name:   curr_phase_sample.c
 * description: Phase-current offset calibration and reconstruction.
 *****************************************************************************/
#include "curr_phase_sample.h"
#include "ctrl_defines.h"

void Curr_Sample_Init(CurrSampleHandle *pcs, SvPwmCurTrgHandle *pSv, float gain,
                      CurrAdGetFunc getA, CurrAdGetFunc getB, CurrAdGetFunc getC)
{
    int i;
    pcs->currOffsetCnt = 0;
    pcs->currOffsetSta = 0;
    for (i = 0; i < 3; i++) {
        pcs->currOffsetABC[i] = 0.0f;
        pcs->currOffsetSumABC[i] = 0;
    }
    pcs->currSampleGain = gain;
    pcs->currOffsetCntMax = MTR_SHUNT_AD_COLLECT_CNT;
    pcs->pSvPwmCurTrg = pSv;
    pcs->Func_CurrADValueA_Get = getA;
    pcs->Func_CurrADValueB_Get = getB;
    pcs->Func_CurrADValueC_Get = getC;
}

/* Accumulate the mid-rail offset while the bridge is disabled. */
void Curr_Offset_Calc(CurrSampleHandle *pcs)
{
    if (pcs->currOffsetSta != 0) {
        return;
    }
    pcs->currOffsetSumABC[0] += (unsigned long)pcs->Func_CurrADValueA_Get();
    pcs->currOffsetSumABC[1] += (unsigned long)pcs->Func_CurrADValueB_Get();
    if (pcs->Func_CurrADValueC_Get != 0) {
        pcs->currOffsetSumABC[2] += (unsigned long)pcs->Func_CurrADValueC_Get();
    }
    pcs->currOffsetCnt++;

    if (pcs->currOffsetCnt >= pcs->currOffsetCntMax) {
        float inv = 1.0f / (float)pcs->currOffsetCntMax;
        pcs->currOffsetABC[0] = (float)pcs->currOffsetSumABC[0] * inv;
        pcs->currOffsetABC[1] = (float)pcs->currOffsetSumABC[1] * inv;
        pcs->currOffsetABC[2] = (float)pcs->currOffsetSumABC[2] * inv;
        pcs->currOffsetSta = 1;
    }
}

/* The offset must sit near the mid rail; otherwise the shunt / amplifier
 * chain is faulty. */
bool_t CurrOffsetErrCheck(CurrSampleHandle *pcs)
{
    int i;
    for (i = 0; i < 3; i++) {
        float off = pcs->currOffsetABC[i];
        if (off < (float)MTR_SHUNT_ERR_AD_L || off > (float)MTR_SHUNT_ERR_AD_H) {
            return TRUE; /* fault */
        }
    }
    return FALSE;
}

void Curr_Sample_Calc(CurrSampleHandle *pcs, AxisUvw *iuvw)
{
    float ia = (pcs->Func_CurrADValueA_Get() - pcs->currOffsetABC[0]) * pcs->currSampleGain;
    float ib = (pcs->Func_CurrADValueB_Get() - pcs->currOffsetABC[1]) * pcs->currSampleGain;
    float ic;

    if (pcs->pSvPwmCurTrg != 0 &&
        pcs->pSvPwmCurTrg->sampleMode == THREE_RESISTORS &&
        pcs->Func_CurrADValueC_Get != 0) {
        ic = (pcs->Func_CurrADValueC_Get() - pcs->currOffsetABC[2]) * pcs->currSampleGain;
    } else {
        ic = -(ia + ib); /* Kirchhoff reconstruction of the third phase. */
    }

    iuvw->u = ia;
    iuvw->v = ib;
    iuvw->w = ic;
}
