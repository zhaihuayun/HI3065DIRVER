/*****************************************************************************
 * file name:   pkc_ctrl.c
 * description: Periodic torque-ripple / beat suppression.
 *              P-control injects a compensating current at the 1st and 2nd
 *              mechanical harmonics; K-control tracks their amplitude.
 *****************************************************************************/
#include "pkc_ctrl.h"
#include "user_math.h"
#include "my_constdefs.h"

void Pkc_shift_update(PkcCtrlHandle *pkc, float omega)
{
    /* The phase advance needed to cancel the ripple grows with speed. */
    pkc->p1_shift = pkc->p1_shift_gain * (omega - pkc->p1_shift_omega0);
    pkc->p2_shift = pkc->p2_shift_gain * (omega - pkc->p2_shift_omega0);
}

float Pkc_Pctrl_Exec(PkcCtrlHandle *pkc, float mechAngle, float torqueRipple)
{
    pkc->mech_angle1 = User_AngleNorm(mechAngle + pkc->p1_rc_phase + pkc->p1_shift);
    pkc->mech_angle2 = User_AngleNorm(2.0f * mechAngle + pkc->p2_rc_phase + pkc->p2_shift);

    pkc->angle1_sin = usr_sinf(pkc->mech_angle1);
    pkc->angle1_cos = usr_cosf(pkc->mech_angle1);
    pkc->angle2_sin = usr_sinf(pkc->mech_angle2);
    pkc->angle2_cos = usr_cosf(pkc->mech_angle2);

    pkc->p1_q_out = pkc->p1_gain * torqueRipple * pkc->angle1_cos;
    pkc->p2_q_out = pkc->p2_gain * torqueRipple * pkc->angle2_cos;
    pkc->p_mean_out = User_Lpf(pkc->p_mean_out, torqueRipple, pkc->period_lpf_k);
    pkc->p_total_out = pkc->p1_q_out + pkc->p2_q_out;
    return pkc->p_total_out;
}

float Pkc_Kctrl_Exec(PkcCtrlHandle *pkc, const AxisDq *idq)
{
    pkc->k1_q_filter = User_Lpf(pkc->k1_q_filter, idq->q * pkc->angle1_cos, pkc->period_lpf_k);
    pkc->k2_q_filter = User_Lpf(pkc->k2_q_filter, idq->q * pkc->angle2_cos, pkc->period_lpf_k);
    pkc->k_total_out = pkc->k1_gain * pkc->k1_q_filter + pkc->k2_gain * pkc->k2_q_filter;
    return pkc->k_total_out;
}
