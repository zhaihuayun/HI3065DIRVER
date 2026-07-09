/*****************************************************************************
 * file name:   pfc_main_task.c
 * description: Boost PFC cyclic tasks and run-mode state machine.
 *****************************************************************************/
#include "pfc_main_init.h"
#include "user_math.h"
#include "my_constdefs.h"
#include "ctrl_defines.h"
#include "mcu_ctrl_io.h"

/* Fast task: current sampling and boost duty update, at the PWM rate. */
void PfcCtrl_PwmTime_Task(PfcCtrlHandle *pCtrl)
{
    if (pCtrl->pfc_run_state != PFC_CTRL_ACTIVE) {
        return;
    }
    mtr_pfc_ad_ref_calc(pCtrl);
    mtr_pfc_duty_update(pCtrl);
    mtr_pfc_over_cur_detect(pCtrl);
}

/* Slow task: on/off decision and protections. */
void pfcCtrl_0p32msTime_Task(PfcCtrlHandle *pCtrl, float vector_vol, float v1byed_pam)
{
    (void)vector_vol;
    (void)v1byed_pam;

    switch (pCtrl->pfc_run_state) {
        case PFC_CTRL_IDLE:
            PfcCtrl_PwmOutput_Disable();
            if (pCtrl->runMode == PFC_FORCE_OPEN_MODE) {
                pCtrl->pfc_run_state = PFC_CTRL_OFFSET;
            } else if (pCtrl->runMode == PFC_AUTO_RUN_MODE &&
                       pCtrl->avg2_cur > pCtrl->on_cur) {
                pCtrl->pfc_run_state = PFC_CTRL_OFFSET;
            }
            break;

        case PFC_CTRL_OFFSET:
            /* Acquire the shunt reference before enabling. */
            pCtrl->ref_ad = (float)PfcCtrl_currInductADValue_Get();
            pCtrl->pfc_run_state = PFC_CTRL_INACTIVE;
            break;

        case PFC_CTRL_INACTIVE:
            mtr_pfc_var_re_init();
            PfcCtrl_PwmOutput_Enable();
            pCtrl->pfc_run_state = PFC_CTRL_ACTIVE;
            break;

        case PFC_CTRL_ACTIVE:
            mtr_pfc_voltage_fluctuate_protect_process();
            if (pCtrl->runMode == PFC_FORCE_CLOSE_MODE ||
                (pCtrl->runMode == PFC_AUTO_RUN_MODE && pCtrl->avg2_cur < pCtrl->off_cur)) {
                PfcCtrl_PwmOutput_Disable();
                pCtrl->pfc_run_state = PFC_CTRL_IDLE;
            }
            break;

        default:
            pCtrl->pfc_run_state = PFC_CTRL_IDLE;
            break;
    }
}

void PfcCtrl_MainLoop_Task(void)
{
    PfcCtrlHandle *p = &g_pfcCtrl;
    /* Slow boost-ratio bookkeeping. */
    if (p->udcFdbkFilted > 1.0f) {
        float rectPeak = (float)PfcCtrl_voltRectADValue_Get() * p->udcSampleGain;
        if (rectPeak > 1.0f) {
            p->boost_ratio = User_Lpf(p->boost_ratio, p->udcFdbkFilted / rectPeak,
                                      p->boost_lpf_k);
        }
    }
}
