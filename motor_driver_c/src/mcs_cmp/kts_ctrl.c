/*****************************************************************************
 * file name:   kts_ctrl.c
 * description: KTS (torque-current based) open-loop to closed-loop hand over.
 *              Forces a q-axis current and ramps the electrical frequency up
 *              until the observer estimate is trustworthy.
 *****************************************************************************/
#include "cmp_ctrl.h"
#include "user_math.h"
#include "ctrl_defines.h"

void mtr_startup_way_kts(CmpCtrlHandle *pCtrl)
{
    KtsCtrlHandle *kts = &pCtrl->ktsCtrl;

    /* Inject forced current and ramp the reference speed. */
    pCtrl->idqRef.d = 0.0f;
    pCtrl->idqRef.q = kts->kts_cur;

    if (pCtrl->spdWeRef < kts->omega_start) {
        pCtrl->spdWeRef += kts->omega_start_add;
    }

    /* Advance the forced angle by the reference speed. */
    pCtrl->thetaFbk = User_AngleNorm(pCtrl->thetaFbk + pCtrl->spdWeRef * MTR_ACR_RUN_PERIOD);
    User_GetSinCos(pCtrl->thetaFbk, &pCtrl->trigVal);

    /* Hold at omega_change before switching to full closed loop. */
    if (pCtrl->spdWeRef >= kts->omega_change) {
        if (kts->kts_delay_cnt_ena) {
            if (++kts->kts_delay_cnt >= kts->kts_delay_time) {
                pCtrl->mtpaRunEnaFlag = MTR_FLG;
            }
        }
    }
}
