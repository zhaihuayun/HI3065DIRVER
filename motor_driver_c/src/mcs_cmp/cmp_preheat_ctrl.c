/*****************************************************************************
 * file name:   cmp_preheat_ctrl.c
 * description: Crankcase pre-heating.  Circulates a DC current through two or
 *              three windings to warm the compressor oil without turning the
 *              rotor.
 *****************************************************************************/
#include "cmp_ctrl.h"
#include "user_math.h"
#include "ctrl_defines.h"

void CmpCtrl_Preheat_Deal(void)
{
    CmpCtrlHandle *p = &g_cmpCtrl;
    PreheatHandle *ph = &p->preHeatCtrl;

    if (ph->preHeatEnaFlag == PREHEAT_DIS) {
        return;
    }

    /* Ramp the heating current up to its final value. */
    if (ph->preHeatPowUpFlg == 0) {
        p->idqRef.d += ph->preHeatCurrStep;
        if (p->idqRef.d >= ph->preHeatCurrFinal) {
            p->idqRef.d = ph->preHeatCurrFinal;
            ph->preHeatPowUpFlg = 1;
        }
    }
    p->idqRef.q = 0.0f;

    /* Hold the rotor position fixed at the pre-heat start angle. */
    if (ph->preHeatMode == MTR_TWO_PHASE_MODE) {
        p->thetaFbk = MTR_START_ANGLE1;
    } else {
        p->thetaFbk = MTR_START_ANGLE2;
    }
    User_GetSinCos(p->thetaFbk, &p->trigVal);

    if (++ph->preHeatRunTime >= ph->preMtime) {
        ph->preHeatRunTime = 0;
        ph->preHeatEnaFlag = PREHEAT_DIS;   /* pre-heat finished */
    }
}
