/*****************************************************************************
 * file name:   mcu_interrupt.c  (HiSilicon 3065H target)
 * description: Peripheral interrupt dispatch.  The IDE-generated
 *              system_init.c registers these callbacks; here they drive the
 *              control tasks at their natural rates:
 *                - compressor current loop  : APT3 peak/valley events
 *                - fan current loop          : ADC2 conversion-done interrupt
 *                - PFC current loop          : APT8 timer event
 *                - speed / slow tasks        : TIMER0/1/2 periodic interrupts
 *
 *              Target-only: excluded from the host build.
 *****************************************************************************/
#include "main.h"
#include "cmp_main_init.h"
#include "cmp_ctrl.h"
#include "fan_main_init.h"
#include "fan_ctrl.h"
#include "pfc_main_init.h"

/* APT3 counter-zero (valley) -> compressor sample + current loop. */
void APT3TimerCallback(void *para)
{
    (void)para;
    CmpCtrl_ValleyPwmTime_Task(&g_cmpCtrl);
}

/* APT3 counter-period (peak) -> second compressor sample + current loop. */
void APT3EventCallback(void *para)
{
    (void)para;
    CmpCtrl_PeakPwmTime_Task(&g_cmpCtrl);
    mtr_poe_int_re_enable();
}

/* APT0 events -> fan bridge protection / PWM period service. */
void APT0TimerCallback(void *para) { (void)para; FanCtrl_PwmTime_Task(&g_fanCtrl); }
void APT0EventCallback(void *para) { (void)para; }

/* APT4 timer (compressor mirror leg). */
void APT4TimerCallback(void *para) { (void)para; }

/* APT8 -> PFC current loop. */
void APT8EventCallback(void *para) { (void)para; PfcCtrl_PwmTime_Task(&g_pfcCtrl); }

/* ADC2 conversion done for the fan shunts. */
void ADC2Interrupt1Callback(ADC_Handle *handle)
{
    (void)handle;
    FanCtrl_PwmTime_Task(&g_fanCtrl);
}

/* Periodic timers: 0.16 ms, 0.32 ms and 1 ms / 1 s task bases. */
void TIMER0CallbackFunction(void *handle)
{
    (void)handle;
    CmpCtrl_0p16msTime_Task(&g_cmpCtrl);
}

void TIMER1CallbackFunction(void *handle)
{
    (void)handle;
    CmpCtrl_0p32msTime_Task(&g_cmpCtrl);
    FanCtrl_0p32msTime_Task(&g_fanCtrl);
    pfcCtrl_0p32msTime_Task(&g_pfcCtrl, 0.0f, 0.0f);
}

static unsigned short s_msDivider;
void TIMER2CallbackFunction(void *handle)
{
    (void)handle;
    CmpCtrl_1msTime_Task(&g_cmpCtrl);
    if (++s_msDivider >= 1000) {
        s_msDivider = 0;
        CmpCtrl_1sTime_Task(&g_cmpCtrl);
    }
}
