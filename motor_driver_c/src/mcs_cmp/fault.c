/*****************************************************************************
 * file name:   fault.c
 * description: Compressor and PFC protection routines.  Each routine updates
 *              the global fault code and stops the drive when a persistent
 *              abnormal condition is detected.
 *****************************************************************************/
#include "cmp_ctrl.h"
#include "user_math.h"
#include "ctrl_defines.h"
#include "mcu_ctrl_io.h"

unsigned short mtr_over_vol_count = 0;
unsigned short mtr_over_vol_count_limit = MTR_VOL_ERR_OFFSET;
unsigned short mtr_under_vol_count = 0;
unsigned short mtr_under_vol_count_limit = MTR_VOL_ERR_OFFSET;
unsigned short sys_ipfc_uc_counting = 0;

static void cmp_set_fault(CmpCtrlHandle *p, unsigned char code)
{
    p->faultErrCode = code;
    p->globalFaultCode = code;
    CmpCtrl_PwmOutput_Stop();
}

void mtr_over_cur_detect(void)
{
    CmpCtrlHandle *p = &g_cmpCtrl;
    if (p->isFbk > p->overCurrSoftwareLimit) {
        cmp_set_fault(p, MTR_OVER_CUR);
    }
}

void mtr_vol_error_detect(void)
{
    CmpCtrlHandle *p = &g_cmpCtrl;
    float udc = p->udcFdbk1MsFilted;

    if (udc > p->overVoltCheckValLimit) {
        if (++mtr_over_vol_count >= mtr_over_vol_count_limit) {
            cmp_set_fault(p, MTR_OVER_VOL);
        }
    } else {
        mtr_over_vol_count = 0;
    }

    if (udc < p->underVoltCheckValLimit) {
        if (++mtr_under_vol_count >= mtr_under_vol_count_limit) {
            cmp_set_fault(p, MTR_UNDER_VOL);
        }
    } else {
        mtr_under_vol_count = 0;
    }
}

void mtr_shunt_error_detect(void)
{
    CmpCtrlHandle *p = &g_cmpCtrl;
    if (p->curOffsetCalcVal < (float)MTR_SHUNT_ERR_AD_L ||
        p->curOffsetCalcVal > (float)MTR_SHUNT_ERR_AD_H) {
        cmp_set_fault(p, MTR_SHUNT_ERROR);
    }
}

void mtr_lost_phase_detect(void)
{
    CmpCtrlHandle *p = &g_cmpCtrl;
    if (fabsf_local(p->currPhA) < p->lostPhaseCheckCurMin &&
        fabsf_local(p->currPhB) < p->lostPhaseCheckCurMin &&
        p->staMach >= CMP_STA_MTPA_CTRL) {
        if (++p->lostPhaseCheckCnt >= p->lostPhaseCheckNum) {
            cmp_set_fault(p, MTR_LOST_STEP);
        }
    } else {
        p->lostPhaseCheckCnt = 0;
    }
}

void mtr_lost_step_detect(void)
{
    CmpCtrlHandle *p = &g_cmpCtrl;
    if (fabsf_local(p->thetaDelt) > CP_DELTA_THETA_INPUT_CER) {
        if (++p->lostStepCheckCnt >= MTR_LOST_STEP_COUNT) {
            cmp_set_fault(p, MTR_LOST_STEP);
        }
    } else {
        p->lostStepCheckCnt = 0;
    }
}

void mtr_min_spd_error_detect(void)
{
    CmpCtrlHandle *p = &g_cmpCtrl;
    if (p->staMach >= CMP_STA_MTPA_CTRL &&
        fabsf_local(p->spdWeFbk) < p->spdErrCheckOmegaMin) {
        if (++p->spdErrCheckCnt >= MTR_SPEED_ERR_TIME) {
            cmp_set_fault(p, MTR_SPD_ERROR);
        }
    } else {
        p->spdErrCheckCnt = 0;
    }
}

void mtr_ipm_over_temp_detect(void)
{
    CmpCtrlHandle *p = &g_cmpCtrl;
    unsigned int ad = CmpCtrl_TempIpmADValue_Get();
    if (ad > p->ipmTempOverCheckValMax) {
        cmp_set_fault(p, MTR_IPM_TEMP_ERROR);
    }
}

void mtr_motor_olp_detect(float pfc_avg2_cur)
{
    CmpCtrlHandle *p = &g_cmpCtrl;
    if (p->isFbk50msFilted > p->cmpOverLoadCheckCurLimit ||
        pfc_avg2_cur       > p->pfcOverLoadCheckCurLimit) {
        if (++p->cmpOverLoadCheckCnt >= MTR_OL_CONTINUE_TIME) {
            cmp_set_fault(p, MTR_OVER_LOAD);
        }
    } else {
        p->cmpOverLoadCheckCnt = 0;
    }
}

void mtr_ad_ref_error_detect(float mtr_ad_ref)
{
    CmpCtrlHandle *p = &g_cmpCtrl;
    if (mtr_ad_ref < (float)MTR_SHUNT_ERR_AD_L || mtr_ad_ref > (float)MTR_SHUNT_ERR_AD_H) {
        cmp_set_fault(p, MTR_SHUNT_ERROR);
    }
}
