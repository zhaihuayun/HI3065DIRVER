/*****************************************************************************
 * file name:   fan_spd_ctrl.c
 * description: Fan speed regulator with speed-band dependent acceleration and
 *              over-load speed reduction.  Returns the torque-current command.
 *****************************************************************************/
#include "fan_sub_ctrl.h"
#include "user_math.h"

void Spd_Ctrl_Init(SpdCtrlHandle *pSpdCtrl)
{
    pSpdCtrl->overLoadFlag = 0;
    pSpdCtrl->spdConstStatus = 0;
    pSpdCtrl->spdIncrsStatus = 0;
    pSpdCtrl->spdDecrsStatus = 0;
    pSpdCtrl->currFiltStableCtrl = 0.0f;
}

float Spd_Ctrl_Exec(SpdCtrlHandle *pSpdCtrl, float spdRefIn, float spdSetIn, float curRmsIn)
{
    float accRate;
    float spdRef = spdRefIn;

    /* Filter the phase current used for the over-load decision. */
    pSpdCtrl->currFiltStableCtrl = User_Lpf(pSpdCtrl->currFiltStableCtrl,
                                            curRmsIn, pSpdCtrl->currFiltCoefStableCtrl);

    /* Over-load detection with hysteresis. */
    if (pSpdCtrl->currFiltStableCtrl > pSpdCtrl->currOverLoadStartSpdDown) {
        pSpdCtrl->overLoadFlag = 1;
    } else if (pSpdCtrl->currFiltStableCtrl < pSpdCtrl->currOverLoadStopSpdDown) {
        pSpdCtrl->overLoadFlag = 0;
    }

    /* Pick the acceleration rate according to the speed band / load. */
    if (pSpdCtrl->overLoadFlag) {
        accRate = pSpdCtrl->spdWeAccRateOverLoad;
    } else if (spdSetIn > pSpdCtrl->spdWeHighStableCtrl) {
        accRate = pSpdCtrl->spdWeAccRateHighStable;
    } else if (spdSetIn < pSpdCtrl->spdWeLowStableCtrl) {
        accRate = pSpdCtrl->spdWeAccRateLowStable;
    } else {
        accRate = pSpdCtrl->spdWeAccRateNormal;
    }

    /* Ramp the reference speed towards the set point. */
    if (spdRef < spdSetIn) {
        pSpdCtrl->spdIncrsStatus = 1;
        pSpdCtrl->spdDecrsStatus = 0;
        pSpdCtrl->spdConstStatus = 0;
        spdRef += accRate;
        if (spdRef > spdSetIn) { spdRef = spdSetIn; }
    } else if (spdRef > spdSetIn) {
        pSpdCtrl->spdIncrsStatus = 0;
        pSpdCtrl->spdDecrsStatus = 1;
        pSpdCtrl->spdConstStatus = 0;
        spdRef -= accRate;
        if (spdRef < spdSetIn) { spdRef = spdSetIn; }
    } else {
        pSpdCtrl->spdConstStatus = 1;
    }

    if (spdRef < pSpdCtrl->spdWeSetMin) {
        spdRef = pSpdCtrl->spdWeSetMin;
    }
    return spdRef;
}
