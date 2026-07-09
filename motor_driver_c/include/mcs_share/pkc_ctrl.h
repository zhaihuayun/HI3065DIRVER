/*****************************************************************************
 * file name:   pkc_ctrl.h
 * description: Periodic beat/torque ripple suppression controller
 *              (P control + K control, 128 bytes).
 *****************************************************************************/
#ifndef _PKC_CTRL_H_
#define _PKC_CTRL_H_

#include "my_typedefs.h"

typedef struct {
    float period_gain;
    float period_lpf_k;
    float p1_shift;
    float p1_shift_gain;
    float p1_shift_omega0;
    float p2_shift;
    float p2_shift_gain;
    float p2_shift_omega0;
    float p1_gain;
    float p2_gain;
    float p1_rc_phase;
    float p2_rc_phase;
    float p1_d_out;
    float p1_q_out;
    float p2_d_out;
    float p2_q_out;
    float p_mean_out;
    float p_total_out;
    float k1_gain;
    float k2_gain;
    float k1_d_filter;
    float k1_q_filter;
    float k2_d_filter;
    float k2_q_filter;
    float k_total_out;
    float mech_angle1;
    float angle1_cos;
    float angle1_sin;
    float mech_angle2;
    float angle2_cos;
    float angle2_sin;
    unsigned char k_dc_cut;
} PkcCtrlHandle;

void  Pkc_shift_update(PkcCtrlHandle *pkc, float omega);
float Pkc_Pctrl_Exec(PkcCtrlHandle *pkc, float mechAngle, float torqueRipple);
float Pkc_Kctrl_Exec(PkcCtrlHandle *pkc, const AxisDq *idq);

#endif /* _PKC_CTRL_H_ */
