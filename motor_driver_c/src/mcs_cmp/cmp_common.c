/*****************************************************************************
 * file name:   cmp_common.c
 * description: Compressor helpers shared by the tasks: current sampling,
 *              shunt reference measurement and over-load speed reduction.
 *****************************************************************************/
#include "cmp_ctrl.h"
#include "clarke_trans.h"
#include "park_trans.h"
#include "user_math.h"
#include "ctrl_defines.h"
#include "mcu_ctrl_io.h"

/* Read the two low-side shunts, remove the offset and scale to amperes. */
void Curr_Sample_Get(void)
{
    CmpCtrlHandle *p = &g_cmpCtrl;
    float ia, ib;

    ia = ((float)CmpCtrl_currADValueA_Get() - p->curOffsetCalcVal) * p->cmpCurSampleGain;
    ib = ((float)CmpCtrl_currADValueB_Get() - p->curOffsetCalcVal) * p->cmpCurSampleGain;

    p->currPhA = ia;
    p->currPhB = ib;
    p->iuvwFbk.u = ia;
    p->iuvwFbk.v = ib;
    p->iuvwFbk.w = -(ia + ib);

    Clarke_Calc(&p->iuvwFbk, &p->ialbeFbk);
    Park_Calc(&p->ialbeFbk, &p->trigVal, &p->idqFbk);

    p->idqFbkFilted.d = User_Lpf(p->idqFbkFilted.d, p->idqFbk.d, p->idqFbkFilterCoef);
    p->idqFbkFilted.q = User_Lpf(p->idqFbkFilted.q, p->idqFbk.q, p->idqFbkFilterCoef);

    p->isFbk = Sqrt_Asm(p->idqFbk.d * p->idqFbk.d + p->idqFbk.q * p->idqFbk.q);
    p->isFbkFilted = User_Lpf(p->isFbkFilted, p->isFbk, p->isFbkFilterCoef);
}

/* Accumulate the mid-rail offset while the bridge is off (bootstrap phase). */
void mtr_get_shunt_ref_ad(void)
{
    CmpCtrlHandle *p = &g_cmpCtrl;

    p->curOffsetCalcSum += CmpCtrl_currADValueA_Get();
    if (++p->curOffsetCalcCnt >= MTR_SHUNT_AD_COLLECT_CNT) {
        p->curOffsetCalcVal = (float)p->curOffsetCalcSum / (float)MTR_SHUNT_AD_COLLECT_CNT;
        p->curOffsetCalcCnt = 0;
        p->curOffsetCalcSum = 0;
        p->sampleFlag = MTR_FLG;
    }
}

/* Reduce the set speed while overloaded to protect the compressor. */
void mtr_over_load_down_spd(float pfc_lpf_50ms_cur)
{
    CmpCtrlHandle *p = &g_cmpCtrl;

    if (p->isFbk50msFilted > p->cmpOverLoadSpdDownCurLimit ||
        pfc_lpf_50ms_cur   > p->pfcOverLoadSpdDownCurLimit) {
        p->modeState = OLAD_MODE;
        p->spdWeSet -= p->spdWeAccDecOverLoad * MTR_ASR_RUN_PERIOD;
        if (p->spdWeSet < p->spdWeLowerLimit) {
            p->spdWeSet = p->spdWeLowerLimit;
        }
    } else if (p->isFbk50msFilted < p->cmpOverLoadSpdDownRecvCurLimit &&
               pfc_lpf_50ms_cur   < p->pfcOverLoadSpdDownRecvCurLimit) {
        p->modeState = NORMAL_MODE;
    }
}
