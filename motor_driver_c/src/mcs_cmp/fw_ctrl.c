/*****************************************************************************
 * file name:   fw_ctrl.c
 * description: Flux-weakening controller.  When the required stator voltage
 *              exceeds the available bus voltage, a negative d-axis current is
 *              injected to weaken the rotor flux and extend the speed range.
 *****************************************************************************/
#include "cmp_ctrl.h"
#include "user_math.h"

float mtr_fw_ctrl_id_ref = 0.0f;
float mtr_fw_ctrl_gain_plus_error = 0.0f;
float fw_fb_const_setting = 0.0f;

float mtr_flux_weakening_run(FluxWeakHandle *pFlwk, float vq_ref, float omega,
                             float v1byed_nomax, float id_ref,
                             float v1_max_time, float v1_max_etime)
{
    float err;
    (void)vq_ref;
    (void)omega;
    (void)v1_max_time;
    (void)v1_max_etime;

    /* Error between the voltage ratio and its limit; positive when we run out
     * of voltage headroom. */
    err = v1byed_nomax - pFlwk->v1byed_limit;
    pFlwk->ctrl_err = err;
    mtr_fw_ctrl_gain_plus_error = pFlwk->ki * err;

    pFlwk->integral += pFlwk->ki * err;
    if (pFlwk->integral > 0.0f) {
        pFlwk->integral = 0.0f;         /* id can only be negative */
    }
    if (pFlwk->integral < -pFlwk->id_max) {
        pFlwk->integral = -pFlwk->id_max;
    }

    /* Slew-limit the demagnetising current. */
    pFlwk->ctrlFb = User_Lpf(pFlwk->ctrlFb, pFlwk->integral, pFlwk->id_lpf_gain);
    mtr_fw_ctrl_id_ref = pFlwk->ctrlFb + id_ref;
    return mtr_fw_ctrl_id_ref;
}
