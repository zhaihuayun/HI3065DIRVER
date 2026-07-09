/*****************************************************************************
 * file name:   fan_fault_deal.c
 * description: Fan protection routines.  Each check increments a debounce
 *              counter and raises the corresponding fault code on the shared
 *              fault handle when the condition persists.
 *****************************************************************************/
#include "fan_ctrl.h"
#include "user_math.h"
#include "ctrl_defines.h"

/* The fault code is stored on the fan control handle; the checks receive the
 * fault-deal sub-handle and set a flag consumed by the main task. */
static unsigned short g_fanFaultCode = FAN_ZERO_SPEED;

unsigned short FanFaultCode_Get(void) { return g_fanFaultCode; }
void           FanFaultCode_Clear(void) { g_fanFaultCode = FAN_ZERO_SPEED; }

void Fault_Deal_Init(FaultDealHandle *pFltDl)
{
    pFltDl->offsetErrCheckSta = 0;
    pFltDl->offsetErrCheckCnt = 0;
    pFltDl->overCurCheckCnt = 0;
    pFltDl->lossSynCheckCnt = 0;
    pFltDl->rotorLockCheckCnt = 0;
    pFltDl->rotorLockKHCheckCnt = 0;
    pFltDl->speedEstLowCheckCnt = 0;
    pFltDl->speedEstErrCheckCnt = 0;
    pFltDl->lossPhaseACheckCnt = 0;
    pFltDl->lossPhaseBCheckCnt = 0;
    pFltDl->lossPhaseCCheckCnt = 0;
    pFltDl->overLoadCheckCnt = 0;
    g_fanFaultCode = FAN_ZERO_SPEED;
}

void CurrOffsetErrCheck_Fan(FaultDealHandle *pFltDl, const AxisUvw *curOffset)
{
    if (curOffset->u < (float)MTR_SHUNT_ERR_AD_L || curOffset->u > (float)MTR_SHUNT_ERR_AD_H ||
        curOffset->v < (float)MTR_SHUNT_ERR_AD_L || curOffset->v > (float)MTR_SHUNT_ERR_AD_H) {
        pFltDl->offsetErrCheckSta = 1;
        g_fanFaultCode = FAN_SHUNT_ERROR;
    }
}

void OverCurrSoftwareCheck(FaultDealHandle *pFltDl, const AxisUvw *currIn)
{
    float imax = fabsf_local(currIn->u);
    if (fabsf_local(currIn->v) > imax) { imax = fabsf_local(currIn->v); }
    if (fabsf_local(currIn->w) > imax) { imax = fabsf_local(currIn->w); }

    if (imax > pFltDl->overCurLimitValue) {
        if (++pFltDl->overCurCheckCnt >= pFltDl->overCurCheckCntMax) {
            g_fanFaultCode = FAN_OVER_CUR;
        }
    } else {
        pFltDl->overCurCheckCnt = 0;
    }
}

void LossSyncErrCheck(FaultDealHandle *pFltDl, float thetaErrIn)
{
    if (pFltDl->lossSynCheckEna == 0) { return; }
    if (fabsf_local(thetaErrIn) > pFltDl->lossSynLimitValue) {
        if (++pFltDl->lossSynCheckCnt >= pFltDl->lossSynCheckCntMax) {
            g_fanFaultCode = FAN_LOST_STEP;
        }
    } else {
        pFltDl->lossSynCheckCnt = 0;
    }
}

void rotorLockErrCheck(FaultDealHandle *pFltDl, float thetaErrIn)
{
    if (pFltDl->rotorLockCheckEna == 0) { return; }
    if (fabsf_local(thetaErrIn) > pFltDl->rotorLockLimitValue) {
        if (++pFltDl->rotorLockCheckCnt >= pFltDl->rotorLockCheckEnaCntMax) {
            g_fanFaultCode = FAN_LOST_PHASE_OR_LOCKED;
        }
    } else {
        pFltDl->rotorLockCheckCnt = 0;
    }
}

void rotorLockKHErrCheck(FaultDealHandle *pFltDl, float usDutyIn)
{
    if (pFltDl->rotorLockKHCheckEna == 0) { return; }
    if (usDutyIn > pFltDl->rotorLockKHLimitValue) {
        if (++pFltDl->rotorLockKHCheckCnt >= pFltDl->rotorLockCheckEnaCntMax) {
            g_fanFaultCode = FAN_LOST_PHASE_OR_LOCKED;
        }
    } else {
        pFltDl->rotorLockKHCheckCnt = 0;
    }
}

void spdEstTooLowErrCheck(FaultDealHandle *pFltDl, float spdEstIn)
{
    if (fabsf_local(spdEstIn) < pFltDl->speedEstLowLimitValue) {
        if (++pFltDl->speedEstLowCheckCnt >= pFltDl->speedEstLowCheckCntMax) {
            g_fanFaultCode = FAN_LOST_STEP;
        }
    } else {
        pFltDl->speedEstLowCheckCnt = 0;
    }
}

void spdEstFluctErrCheck(FaultDealHandle *pFltDl, float spdRefIn, float spdFbkIn)
{
    if (fabsf_local(spdRefIn - spdFbkIn) > pFltDl->speedEstErrLimitValue) {
        if (++pFltDl->speedEstErrCheckCnt >= pFltDl->speedEstErrCheckCntMax) {
            g_fanFaultCode = FAN_SPEED_ERROR;
        }
    } else {
        pFltDl->speedEstErrCheckCnt = 0;
    }
}

void LossPhaseErrCheck(FaultDealHandle *pFltDl, const AxisUvw *currIn)
{
    if (fabsf_local(currIn->u) < pFltDl->lossPhaseLimitValue) {
        if (++pFltDl->lossPhaseACheckCnt >= pFltDl->lossPhaseCheckCntMax) {
            g_fanFaultCode = FAN_LOST_PHASE;
        }
    } else {
        pFltDl->lossPhaseACheckCnt = 0;
    }
    if (fabsf_local(currIn->v) < pFltDl->lossPhaseLimitValue) {
        if (++pFltDl->lossPhaseBCheckCnt >= pFltDl->lossPhaseCheckCntMax) {
            g_fanFaultCode = FAN_LOST_PHASE;
        }
    } else {
        pFltDl->lossPhaseBCheckCnt = 0;
    }
    if (fabsf_local(currIn->w) < pFltDl->lossPhaseLimitValue) {
        if (++pFltDl->lossPhaseCCheckCnt >= pFltDl->lossPhaseCheckCntMax) {
            g_fanFaultCode = FAN_LOST_PHASE;
        }
    } else {
        pFltDl->lossPhaseCCheckCnt = 0;
    }
}

void OverLoadErrCheck(FaultDealHandle *pFltDl, float curRmsIn)
{
    if (curRmsIn > pFltDl->overLoadLimitValue) {
        if (++pFltDl->overLoadCheckCnt >= 1000) {
            g_fanFaultCode = FAN_IPM_OVER_LOAD;
        }
    } else {
        pFltDl->overLoadCheckCnt = 0;
    }
}

void Fault_Deal_InPwmPeriod(FaultDealHandle *pFltDl)
{
    (void)pFltDl;   /* per-PWM checks dispatched from the task with data */
}

void Fault_Deal_In32msPeriod(FaultDealHandle *pFltDl)
{
    (void)pFltDl;
}

void Fault_Deal_WhenReStart(FaultDealHandle *pFltDl)
{
    Fault_Deal_Init(pFltDl);
}
