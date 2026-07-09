/*****************************************************************************
 * file name:   pll_ctrl.c
 * description: PLL that turns the observer angle error into a speed estimate.
 *              A PI regulator drives the angle error to zero; its output is
 *              the estimated electrical angular speed.
 *****************************************************************************/
#include "pll_ctrl.h"

void Pll_Ctrl_Init(PllCtrlHandle *pPll)
{
    pPll->kp = pPll->initKp;
    pPll->ki = pPll->initKi;
    pPll->proption = 0.0f;
    pPll->integral = 0.0f;
    pPll->ctrlFb = 0.0f;
}

float Pll_Ctrl_Exec(PllCtrlHandle *pPll, float thetaErr)
{
    float out;

    pPll->proption = pPll->kp * thetaErr;
    pPll->integral += pPll->ki * thetaErr;
    if (pPll->integral > pPll->upperLimit) {
        pPll->integral = pPll->upperLimit;
    } else if (pPll->integral < pPll->lowerLimit) {
        pPll->integral = pPll->lowerLimit;
    }

    out = pPll->proption + pPll->integral;
    if (out > pPll->upperLimit) {
        out = pPll->upperLimit;
    } else if (out < pPll->lowerLimit) {
        out = pPll->lowerLimit;
    }
    pPll->ctrlFb = out;
    return out;
}
