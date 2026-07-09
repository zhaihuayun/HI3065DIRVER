/*****************************************************************************
 * file name:   fan_wind_detect.c
 * description: Windmilling detection.  Before starting, a small probing
 *              voltage is applied and a PLL estimates whether (and how fast)
 *              the fan is already spinning from the wind, so the controller
 *              can catch it or brake it before a normal start.
 *****************************************************************************/
#include "fan_ctrl.h"
#include "park_trans.h"
#include "user_math.h"

void Wind_Detect_Init(WindDetectHandle *pWind)
{
    pWind->thetaEst = 0.0f;
    pWind->thetaEstPrev = 0.0f;
    pWind->pllIntegral = 0.0f;
    pWind->wePllOut = 0.0f;
    pWind->wePllOutFilted = 0.0f;
    pWind->detectTimeCnt = 0;
    pWind->detectCycleCnt = 0;
    pWind->detectEnable = 1;
    pWind->detectStatus = 0;   /* 0: running, 1: done */
    pWind->flowStartFlag = 0;
    pWind->antiStartFlag = 0;
}

void Wind_Detect_Run(WindDetectHandle *pWind)
{
    float err;

    if (pWind->detectEnable == 0) {
        return;
    }

    /* PLL on the estimated angle to recover the freewheeling speed. */
    err = pWind->thetaEstError;
    pWind->pllProptial = pWind->pllKp * err;
    pWind->pllIntegral += pWind->pllKi * err;
    if (pWind->pllIntegral >  pWind->pllUpperLimit) { pWind->pllIntegral =  pWind->pllUpperLimit; }
    if (pWind->pllIntegral < -pWind->pllUpperLimit) { pWind->pllIntegral = -pWind->pllUpperLimit; }

    pWind->wePllOut = pWind->pllProptial + pWind->pllIntegral;
    pWind->wePllOutFilted = User_Lpf(pWind->wePllOutFilted, pWind->wePllOut,
                                     pWind->wePllOutLpfWc);
    pWind->wePllOutFiltedAbs = fabsf_local(pWind->wePllOutFilted);

    /* Integrate the estimated angle. */
    pWind->thetaEstPrev = pWind->thetaEst;
    pWind->thetaEst = User_AngleNorm(pWind->thetaEst + pWind->wePllOut * 0.0f);

    /* Decide the pre-start action once enough cycles have elapsed. */
    if (++pWind->detectTimeCnt >= pWind->timeMaxDetect) {
        pWind->detectTimeCnt = 0;
        if (++pWind->detectCycleCnt >= pWind->cycleMaxDetect) {
            pWind->detectStatus = 1;
            if (pWind->wePllOutFiltedAbs > pWind->weMinWindEnable) {
                pWind->flowStartFlag = 1;   /* catch and follow the wind    */
            }
            if (pWind->wePllOutFilted < -pWind->weMaxAntiEnable) {
                pWind->antiStartFlag = 1;   /* brake reverse wind first     */
            }
        }
    }
}
