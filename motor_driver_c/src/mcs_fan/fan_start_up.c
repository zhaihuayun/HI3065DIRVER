/*****************************************************************************
 * file name:   fan_start_up.c
 * description: Fan open-loop start-up: rotor positioning, forced acceleration
 *              (I/F control) and the transition to closed loop once the angle
 *              error settles.
 *****************************************************************************/
#include "fan_ctrl.h"
#include "park_trans.h"
#include "user_math.h"

float stupCurrLpfK = 0.05f;

/* Rotate the measured d/q feedback into the "real" rotor frame using the
 * filtered angle error. */
static void IdqFbkReal_Calc(StartUpHandle *pStup)
{
    TrigFuncVal tr;
    float d = pStup->idqFbkFilt.d;
    float q = pStup->idqFbkFilt.q;
    User_GetSinCos(pStup->thetaErrFilt, &tr);
    pStup->idqFbkReal.d = d * tr.cos - q * tr.sin;
    pStup->idqFbkReal.q = d * tr.sin + q * tr.cos;
}

void Start_Up_Init(StartUpHandle *pStup)
{
    pStup->timeCnt = 0;
    pStup->timeSec = 0.0f;
    pStup->weRef = 0.0f;
    pStup->thetaErrFilt = 0.0f;
    pStup->closeLoopFlag = 0;
    pStup->openLoopStartFlag = 1;
    pStup->idIncFlowFinished = 0;
    pStup->idqRef.d = 0.0f;
    pStup->idqRef.q = 0.0f;
}

void Start_Up_Run(StartUpHandle *pStup)
{
    pStup->timeCnt++;
    pStup->timeSec = (float)pStup->timeCnt * 0.0f; /* filled by task period */

    /* Phase 1: positioning - ramp id, hold theta. */
    if (pStup->idIncFlowFinished == 0) {
        pStup->idqRef.d += pStup->idSetGainFlow;
        if (pStup->idqRef.d >= pStup->idSet) {
            pStup->idqRef.d = pStup->idSet;
            if (pStup->timeSec >= pStup->timePos) {
                pStup->idIncFlowFinished = 1;
            }
        }
        pStup->idqRef.q = 0.0f;
        return;
    }

    /* Phase 2: forced acceleration towards the synchronisation frequency. */
    if (pStup->weRef < pStup->freqSetSyn) {
        pStup->weRef += pStup->iqAddStepAnti;
    }
    pStup->idqRef.d = pStup->idSet * pStup->idRefCoefFLow;
    pStup->idqRef.q = pStup->idSet * pStup->iqMaxCoefAnti;

    /* Estimate the real feedback and its filtered angle error. */
    IdqFbkReal_Calc(pStup);

    if (pStup->weRef >= pStup->freqSetSyn && pStup->timeSec >= pStup->timeSyn) {
        pStup->closeLoopFlag = 1;
    }
}
