/*****************************************************************************
 * file name:   cmp_sub_ctrl.h
 * description: Sub-controller handles used only by the compressor module:
 *              pre-heat, torque (G-control), flux-weakening, KTS soft start,
 *              open-loop positioning and the compressor speed regulator.
 *****************************************************************************/
#ifndef _CMP_SUB_CTRL_H_
#define _CMP_SUB_CTRL_H_

#include "my_typedefs.h"

/* --- pre-heat (crankcase heating) controller, 28 bytes ------------------ */
typedef struct {
    unsigned char  preHeatEnaFlag;
    unsigned char  preHeatMode;      /* two / three phase heating         */
    unsigned char  preHeatStep;
    unsigned char  preHeatCnt;
    unsigned char  preHeatPowUpFlg;
    unsigned short preHeatRunTime;
    float          preHeatCurrFinal;
    float          preHeatCurrStep;
    float          preOmega;
    unsigned short preMtime;
    unsigned short preCtime;
    unsigned char  prePowerLimit;
} PreheatHandle;

/* --- compressor speed regulator, 76 bytes ------------------------------- */
typedef struct {
    float kp;
    float ki;
    float ctrlFb;
    float initKp;
    float initKi;
    float integral;
    float kpKiRedCoef;
    float torque_max;
    float kpKiRedLower;
    float omega_error_fb;
    float kpki_change_sta_sp;
    float kpki_change_stp_sp;
    float kpki_change_mult_max;
    float inc_dec_change_high_sp;
    float inc_dec_change_high_set;
    float inc_dec_change_low_sp;
    float inc_dec_change_low_set;
    float kpki_change_k;
    float kpki_change_c;
} cmpAsrCtrlHandle;

/* --- torque (G-control) shaping, 100 bytes ------------------------------ */
typedef struct {
    unsigned char gtype_function;
    unsigned char torqueBChangeEnaFlag;
    float start_spd;
    float stop_spd;
    float torque_b;
    float torque_shift;
    float bset_change_spd_high;
    float bset_change_spd_mid;
    float bset_change_spd_low;
    float bset_high_spd_limit_low;
    float bset_high_spd_limit_high;
    float bset_mid_spd_limit;
    float bset_low_spd_limit;
    float bset_change_h_spd_k;
    float bset_change_h_spd_c;
    float bset_change_m_spd_k;
    float bset_change_m_spd_c;
    float bset_change_l_spd_k;
    float bset_change_l_spd_c;
    float high_spd_inc_dec_k;
    float mid_spd_inc_dec_k;
    float low_spd_inc_dec_k;
    float torque_filter;
    float int_d_filter;
    float int_q_filter;
    float torque_lpf_k;
} TorqueCtrlHandle;

/* --- flux weakening, 48 bytes ------------------------------------------- */
typedef struct {
    unsigned char state;
    unsigned char id_max_flg;
    float ctrlFb;
    float fb_const;
    float v1byed_limit;
    float ctrl_err;
    float ki;
    float integral;
    float id_max;
    float id_upper_limit;
    float id_lpf_gain;
    float id_accel_slow;
    float id_max_backup;
} FluxWeakHandle;

/* --- KTS soft start, 28 bytes ------------------------------------------- */
typedef struct {
    unsigned short kts_delay_cnt;
    unsigned short kts_delay_time;
    unsigned char  kts_delay_cnt_ena;
    float          kts_cur;
    float          omega_start;
    float          torque_gain;
    float          omega_change;
    float          omega_start_add;
} KtsCtrlHandle;

/* --- open loop positioning, 20 bytes ------------------------------------ */
typedef struct {
    unsigned short location_ktime;
    unsigned short location_kcnt;
    float          location_time;
    float          location_cur;
    float          id_start;
    float          id_start_step;
} OpenLoopCtrlHandle;

#endif /* _CMP_SUB_CTRL_H_ */
