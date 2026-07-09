/*****************************************************************************
 * file name:   opl_ctrl.c
 * description: Open-loop rotor positioning (align rotor before start-up).
 *****************************************************************************/
#include "cmp_ctrl.h"
#include "user_math.h"

bool_t mtr_rotor_position(CmpCtrlHandle *pCtrl)
{
    OpenLoopCtrlHandle *opl = &pCtrl->openLoopCtrl;

    /* Ramp id up to the positioning current, hold theta at zero so the rotor
     * aligns with the d-axis. */
    pCtrl->thetaFbk = 0.0f;
    User_GetSinCos(pCtrl->thetaFbk, &pCtrl->trigVal);

    if (opl->id_start < opl->location_cur) {
        opl->id_start += opl->id_start_step;
    } else {
        opl->id_start = opl->location_cur;
        opl->location_kcnt++;
    }
    pCtrl->idqRef.d = opl->id_start;
    pCtrl->idqRef.q = 0.0f;

    /* Positioning complete once we have held the current long enough. */
    if (opl->location_kcnt >= opl->location_ktime) {
        opl->location_kcnt = 0;
        opl->id_start = 0.0f;
        return TRUE;
    }
    return FALSE;
}
