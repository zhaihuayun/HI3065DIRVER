/*****************************************************************************
 * file name:   pfc_main_init.h
 * description: Power factor correction (boost PFC) control handle (244 bytes)
 *              and public entry points.
 *****************************************************************************/
#ifndef _PFC_MAIN_INIT_H_
#define _PFC_MAIN_INIT_H_

#include "my_typedefs.h"

typedef struct {
    unsigned char  runMode;         /* auto / force-on / force-off       */
    unsigned char  pfc_run_state;   /* idle/offset/inactive/active       */
    unsigned char  ctrlState;
    unsigned char  ready_flg;
    unsigned short tgre;
    float          pfcSampleGain;
    float          udcSampleGain;
    float          ref_ad;
    float          a_lower_limit;
    float          a_upper_limit;
    float          ed_limit;
    float          a_ratio;
    float          b_ratio;
    float          ctrlFb;
    float          gain;
    float          gainCoef;
    float          kp;
    float          ki;
    float          integral;
    float          pi_out;
    float          ed_cmd;
    float          on_cur;
    float          off_cur;
    float          filter_cur;
    float          filter_lpf_k;
    float          pfc_cur;
    float          avg1_cur;
    float          avg1_lpf_k;
    float          avg2_cur;
    float          avg2_lpf_k;
    float          boost_ratio;
    float          boost_filter;
    float          boost_lpf_k;
    float          cur_limit;
    float          udcFdbk;
    float          udcFdbkFilted;
    float          vsDecpMaxFilted;
    float          vsDecpMaxFilterCoef;
    unsigned char  surgePoeRunReEnableFlag;
    unsigned char  surgePoeTrigerCnt;
    unsigned char  surgePoeTrigerCntLimit;
    unsigned long  surgePoeFlagClearCnt;
    unsigned long  surgePoeFlagClearCntLimit;
    unsigned char  surgePoeFlagClearCntEnable;
    unsigned long  surgePoeIntReEnableCnt;
    unsigned long  surgePoeIntReEnableCntLimit;
    unsigned char  surgePoeIntReEnableCntEnable;
    float          surgePoeTrigerCurLimit;
    unsigned char  voltIncreaseAbormalFlag;
    unsigned char  voltDecreaseAbormalFlag;
    float          edRefLowLimitSetting;
    unsigned char  pfc_carrier_freq;
    unsigned short pfc_carrier_reg;
    float          pfc_pwm_run_period;
    unsigned short overUdcCnt;
    unsigned short overUdcCntMax;
    unsigned long  abormalRecoverCnt;
    unsigned short abormalRecoverCntMax;
    unsigned short voltDecreaseRecoveryCnt;
    unsigned short voltDecreaseRecoveryCntLimit;
    float          gainCoefDecreaseStep;
    float          gainCoefMuliti;
    unsigned short abormalRecoverStartPoint;
    float          udcProtectUpper;
    float          udcFluctIdMaxCoef;
    float          udcDecreasIdMaxCoef;
    float          udcFluctEdLimitStep;
    float          edLimitBackup;
    float          edLimitPartial;
    float          edLimitDecreaseLimit;
} PfcCtrlHandle;

extern PfcCtrlHandle g_pfcCtrl;

void PfcCtrl_PowerOn_Init(void);
void PfcCtrl_ReStart_Init(PfcCtrlHandle *pCtrl);
void mtr_pfc_ctrl_init(PfcCtrlHandle *pCtrl, unsigned char info);
void mtr_pfc_var_re_init(void);
void mtr_pfc_ad_ref_calc(PfcCtrlHandle *pCtrl);
void mtr_pfc_duty_update(PfcCtrlHandle *pCtrl);
void mtr_pfc_voltage_fluctuate_protect_process(void);

/* PFC protection helpers (implemented here, declared for the compressor). */
void mtr_pfc_over_cur_detect(PfcCtrlHandle *pCtrl);
void mtr_pfc_shunt_err_detect(PfcCtrlHandle *pCtrl);
void mtr_pfc_ad_ref_err_detect(float pfc_ad_ref);

/* Cyclic tasks. */
void PfcCtrl_PwmTime_Task(PfcCtrlHandle *pCtrl);
void pfcCtrl_0p32msTime_Task(PfcCtrlHandle *pCtrl, float vector_vol, float v1byed_pam);
void PfcCtrl_MainLoop_Task(void);

#endif /* _PFC_MAIN_INIT_H_ */
