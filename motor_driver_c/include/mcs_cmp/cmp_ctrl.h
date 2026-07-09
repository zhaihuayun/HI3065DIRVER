/*****************************************************************************
 * file name:   cmp_ctrl.h
 * description: Internal compressor control routines (motor loop, SVPWM duty
 *              handling, fault detection, mode switching, tasks).
 *****************************************************************************/
#ifndef _CMP_CTRL_H_
#define _CMP_CTRL_H_

#include "cmp_main_init.h"

/* --- motor.c : loop maths ---------------------------------------------- */
void  mtr_motor_ctrl_init(CmpCtrlHandle *pCtrl);
void  mtr_motor_status_update(void);
void  mtr_rotor_angle_est(void);
void  mtr_accel_decel_speed(unsigned char pfc_state);
void  mtr_accel_decel_update(void);
float mtr_asr_pi_ctrl(void);
void  mtr_machine_ldq_calc(void);
void  mtr_pll_gain_update(void);

/* --- svpwm.c : duty generation ----------------------------------------- */
void  mtr_uvw_duty_calc(void);
void  mtr_uvw_duty_modify(void);
void  mtr_ad_trigger_modify(void);
void  mtr_mod_ratio_calc(void);

/* --- opl_ctrl.c / kts_ctrl.c : start up -------------------------------- */
bool_t mtr_rotor_position(CmpCtrlHandle *pCtrl);
void   mtr_startup_way_kts(CmpCtrlHandle *pCtrl);

/* --- torque_ctrl.c / fw_ctrl.c ----------------------------------------- */
void  mtr_torque_gctrl(CmpCtrlHandle *pCtrl);
float mtr_flux_weakening_run(FluxWeakHandle *pFlwk, float vq_ref, float omega,
                             float v1byed_nomax, float id_ref,
                             float v1_max_time, float v1_max_etime);

/* --- cmp_common.c ------------------------------------------------------ */
void  mtr_over_load_down_spd(float pfc_lpf_50ms_cur);
void  mtr_get_shunt_ref_ad(void);
void  Curr_Sample_Get(void);

/* --- cmp_mode_switch.c / cmp_preheat_ctrl.c ---------------------------- */
void  CmpCtrl_Mode_Swtich(CmpCtrlHandle *pCtrl);
void  CmpCtrl_Preheat_Deal(void);

/* --- fault.c ----------------------------------------------------------- */
void  mtr_over_cur_detect(void);
void  mtr_vol_error_detect(void);
void  mtr_shunt_error_detect(void);
void  mtr_lost_phase_detect(void);
void  mtr_lost_step_detect(void);
void  mtr_min_spd_error_detect(void);
void  mtr_ipm_over_temp_detect(void);
void  mtr_motor_olp_detect(float pfc_avg2_cur);
void  mtr_ad_ref_error_detect(float mtr_ad_ref);

/* --- cmp_main_task.c : cyclic tasks ------------------------------------ */
void  CmpCtrl_PeakPwmTime_Task(CmpCtrlHandle *pCtrl);
void  CmpCtrl_ValleyPwmTime_Task(CmpCtrlHandle *pCtrl);
void  CmpCtrl_0p16msTime_Task(CmpCtrlHandle *pCtrl);
void  CmpCtrl_0p32msTime_Task(CmpCtrlHandle *pCtrl);
void  CmpCtrl_1msTime_Task(CmpCtrlHandle *pCtrl);
void  CmpCtrl_1sTime_Task(CmpCtrlHandle *pCtrl);

/* --- E2 parameter loading (mcp_interface) ------------------------------ */
void  CmpCtrl_E2Data_Read(void);
void  MtrCtrl_E2Data_Init(void);

#endif /* _CMP_CTRL_H_ */
