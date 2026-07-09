/*****************************************************************************
 * file name:   torque_ctrl.c
 * description: G-control torque shaping for reciprocating compressors.
 *              Superimposes a rotor-position dependent torque component to
 *              cancel the pulsating load torque of a single-cylinder pump.
 *****************************************************************************/
#include "cmp_ctrl.h"
#include "user_math.h"
#include "ctrl_defines.h"

float torque_k = 0.0f;
float mtr_torque_ctrl_post_k = 0.0f;

void mtr_torque_gctrl(CmpCtrlHandle *pCtrl)
{
    TorqueCtrlHandle *tc = &pCtrl->torqueCtrl;
    float spd, bset;

    if (tc->gtype_function == OFF) {
        return;
    }

    spd = fabsf_local(pCtrl->spdWeFbk);

    /* Select the torque-B set point by speed band. */
    if (spd >= tc->bset_change_spd_high) {
        bset = tc->bset_high_spd_limit_high;
    } else if (spd >= tc->bset_change_spd_mid) {
        bset = tc->bset_change_m_spd_k * spd + tc->bset_change_m_spd_c;
    } else {
        bset = tc->bset_change_l_spd_k * spd + tc->bset_change_l_spd_c;
    }
    if (bset > tc->bset_high_spd_limit_high) { bset = tc->bset_high_spd_limit_high; }
    if (bset < tc->bset_low_spd_limit)       { bset = tc->bset_low_spd_limit; }

    tc->torque_b = User_Lpf(tc->torque_b, bset, tc->torque_lpf_k);

    /* Position dependent torque ripple compensation (mechanical 1st order). */
    torque_k = tc->torque_b * usr_sinf(pCtrl->thetaFbk + tc->torque_shift);
    mtr_torque_ctrl_post_k = torque_k;

    pCtrl->torqueTotal += torque_k;
}
