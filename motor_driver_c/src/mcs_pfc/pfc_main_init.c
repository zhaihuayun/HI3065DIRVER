/*****************************************************************************
 * file name:   pfc_main_init.c
 * description: Boost PFC control initialisation and duty/AD-reference maths.
 *****************************************************************************/
#include "pfc_main_init.h"
#include "user_math.h"
#include "my_constdefs.h"
#include "sys_defines.h"
#include "ctrl_defines.h"
#include "mcu_ctrl_io.h"

PfcCtrlHandle g_pfcCtrl;

void mtr_pfc_var_re_init(void)
{
    PfcCtrlHandle *p = &g_pfcCtrl;
    p->integral = 0.0f;
    p->pi_out = 0.0f;
    p->pfc_cur = 0.0f;
    p->avg1_cur = 0.0f;
    p->avg2_cur = 0.0f;
    p->boost_ratio = 1.0f;
    p->overUdcCnt = 0;
}

void mtr_pfc_ctrl_init(PfcCtrlHandle *pCtrl, unsigned char info)
{
    (void)info;
    pCtrl->pfcSampleGain = MCU_AD_CONVER_REF_VOL / MCU_AD_CONVER_ACCURACY;
    pCtrl->udcSampleGain = MTR_ED_VOL_RATIO;
    pCtrl->ed_cmd = 380.0f;               /* target bus voltage           */
    pCtrl->ed_limit = 400.0f;
    pCtrl->edLimitBackup = 400.0f;
    pCtrl->kp = 0.02f;
    pCtrl->ki = 0.0005f;
    pCtrl->a_lower_limit = PFC_MIN_DUTY;
    pCtrl->a_upper_limit = PFC_MAX_DUTY;
    pCtrl->cur_limit = 30.0f;
    pCtrl->filter_lpf_k = PFC_CUR_LPF_GAIN_MIN;
    pCtrl->avg1_lpf_k = PFC_LPF_50MS_IS_GAIN;
    pCtrl->avg2_lpf_k = PFC_LPF_50MS_IS_GAIN;
    pCtrl->boost_lpf_k = 0.01f;
    pCtrl->pfc_pwm_run_period = PFC_PAM_RUN_PERIOD;
    pCtrl->pfc_carrier_reg = (unsigned short)MTR_CARRIER_REG;
    pCtrl->udcProtectUpper = 420.0f;
    pCtrl->overUdcCntMax = PFC_OVER_VDC_COUNT_LIMIT;
    pCtrl->runMode = PFC_AUTO_RUN_MODE;
    pCtrl->on_cur = 1.0f;
    pCtrl->off_cur = 0.5f;
}

void PfcCtrl_ReStart_Init(PfcCtrlHandle *pCtrl)
{
    pCtrl->pfc_run_state = PFC_CTRL_IDLE;
    pCtrl->ctrlState = PFC_CTRL_IDLE;
    pCtrl->ready_flg = MTR_CLR;
    mtr_pfc_var_re_init();
}

void PfcCtrl_PowerOn_Init(void)
{
    PfcCtrlHandle *p = &g_pfcCtrl;
    unsigned char *b = (unsigned char *)p;
    unsigned int i;
    for (i = 0; i < sizeof(PfcCtrlHandle); i++) {
        b[i] = 0;
    }
    mtr_pfc_ctrl_init(p, 0);
    PfcCtrl_ReStart_Init(p);
}

/* Convert the measured bus / inductor-current AD to engineering units. */
void mtr_pfc_ad_ref_calc(PfcCtrlHandle *pCtrl)
{
    pCtrl->udcFdbk = (float)PfcCtrl_voltBusADValue_Get() * pCtrl->udcSampleGain;
    pCtrl->udcFdbkFilted = User_Lpf(pCtrl->udcFdbkFilted, pCtrl->udcFdbk, MTR_ED_2MS_GAIN);

    pCtrl->pfc_cur = (float)PfcCtrl_currInductADValue_Get() * pCtrl->pfcSampleGain;
    pCtrl->filter_cur = User_Lpf(pCtrl->filter_cur, pCtrl->pfc_cur, pCtrl->filter_lpf_k);
    pCtrl->avg1_cur = User_Lpf(pCtrl->avg1_cur, pCtrl->filter_cur, pCtrl->avg1_lpf_k);
    pCtrl->avg2_cur = User_Lpf(pCtrl->avg2_cur, pCtrl->avg1_cur, pCtrl->avg2_lpf_k);
}

/* Voltage-loop PI producing the boost duty. */
void mtr_pfc_duty_update(PfcCtrlHandle *pCtrl)
{
    float err = pCtrl->ed_cmd - pCtrl->udcFdbkFilted;
    unsigned short compReg;

    pCtrl->integral += pCtrl->ki * err;
    if (pCtrl->integral > pCtrl->a_upper_limit) { pCtrl->integral = pCtrl->a_upper_limit; }
    if (pCtrl->integral < pCtrl->a_lower_limit) { pCtrl->integral = pCtrl->a_lower_limit; }

    pCtrl->pi_out = pCtrl->kp * err + pCtrl->integral;
    pCtrl->a_ratio = pCtrl->pi_out;
    if (pCtrl->a_ratio > pCtrl->a_upper_limit) { pCtrl->a_ratio = pCtrl->a_upper_limit; }
    if (pCtrl->a_ratio < pCtrl->a_lower_limit) { pCtrl->a_ratio = pCtrl->a_lower_limit; }

    compReg = (unsigned short)(pCtrl->a_ratio * (float)pCtrl->pfc_carrier_reg);
    PfcCtrl_PwmCompReg_Set(compReg);
}

void mtr_pfc_voltage_fluctuate_protect_process(void)
{
    PfcCtrlHandle *p = &g_pfcCtrl;

    if (p->udcFdbkFilted > p->udcProtectUpper) {
        if (++p->overUdcCnt >= p->overUdcCntMax) {
            p->voltIncreaseAbormalFlag = MTR_FLG;
            PfcCtrl_PwmOutput_Disable();
        }
    } else {
        p->overUdcCnt = 0;
    }
}

void mtr_pfc_over_cur_detect(PfcCtrlHandle *pCtrl)
{
    if (pCtrl->filter_cur > pCtrl->cur_limit) {
        PfcCtrl_PwmOutput_Disable();
        pCtrl->pfc_run_state = PFC_CTRL_IDLE;
    }
}

void mtr_pfc_shunt_err_detect(PfcCtrlHandle *pCtrl)
{
    if (pCtrl->ref_ad < (float)MTR_PSHUNT_ERR_AD_L ||
        pCtrl->ref_ad > (float)MTR_PSHUNT_ERR_AD_H) {
        PfcCtrl_PwmOutput_Disable();
        pCtrl->pfc_run_state = PFC_CTRL_IDLE;
    }
}

void mtr_pfc_ad_ref_err_detect(float pfc_ad_ref)
{
    if (pfc_ad_ref < (float)MTR_PSHUNT_ERR_AD_L ||
        pfc_ad_ref > (float)MTR_PSHUNT_ERR_AD_H) {
        PfcCtrl_PwmOutput_Disable();
    }
}
