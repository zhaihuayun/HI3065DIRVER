/*****************************************************************************
 * file name:   demo_main.c
 * description: Host-side smoke test / demonstration driver.  Runs the full
 *              power-on sequence and then pumps the compressor and fan control
 *              tasks for a fixed number of "PWM interrupts", printing the
 *              resulting state so the reconstructed control flow can be
 *              exercised on a PC.  Built only when MOTOR_DRIVER_HOST_DEMO=1.
 *****************************************************************************/
#include <stdio.h>

#include "my_constdefs.h"
#include "mcp_interface.h"
#include "mcu_ctrl_io.h"
#include "cmp_main_init.h"
#include "cmp_ctrl.h"
#include "fan_main_init.h"
#include "fan_ctrl.h"
#include "pfc_main_init.h"

int main(void)
{
    unsigned long i;
    long   cmpSpd = 0, cmpFault = 0, cmpState = 0;
    short  fanSpd = 0;
    unsigned short fanFault = 0;

    printf("HiSilicon 3065H motor driver (C reconstruction) - host demo\n");

    FanCtrl_PwmOutput_Stop();
    CmpCtrl_PwmOutput_Stop();
    PfcCtrl_PwmOutput_Disable();

    PfcCtrl_PowerOn_Init();
    CmpCtrl_PowerOn_Init();
    FanCtrl_PowerOn_Init();

    MtrCtrl_E2Data_Init();
    CmpCtrl_E2Data_Read();
    /* FanCtrl_E2Data_Read() needs a real EEPROM; keep defaults for the demo. */

    /* Speed commands: compressor 300 (30 rps), fan 200 (20 rps). */
    CmpCtrl_Speed_Set(300);
    FanCtrl_Speed_Set(200);
    PfcCtrl_RunMode_Set(1);

    printf("sizeof CmpCtrlHandle=%lu FanCtrlHandle=%lu PfcCtrlHandle=%lu\n",
           (unsigned long)sizeof(CmpCtrlHandle),
           (unsigned long)sizeof(FanCtrlHandle),
           (unsigned long)sizeof(PfcCtrlHandle));

    /* Drive the interrupt-rate tasks manually. */
    for (i = 0; i < 200000UL; i++) {
        CmpCtrl_PeakPwmTime_Task(&g_cmpCtrl);
        CmpCtrl_ValleyPwmTime_Task(&g_cmpCtrl);
        FanCtrl_PwmTime_Task(&g_fanCtrl);
        PfcCtrl_PwmTime_Task(&g_pfcCtrl);

        if ((i & 0x1FF) == 0) {           /* ~ every 512 PWM periods */
            CmpCtrl_0p16msTime_Task(&g_cmpCtrl);
            CmpCtrl_0p32msTime_Task(&g_cmpCtrl);
            FanCtrl_0p32msTime_Task(&g_fanCtrl);
            pfcCtrl_0p32msTime_Task(&g_pfcCtrl, 0.0f, 0.0f);
        }
        if ((i % 20000UL) == 0) {
            CmpCtrl_1msTime_Task(&g_cmpCtrl);
            CmpCtrl_1sTime_Task(&g_cmpCtrl);
        }
    }

    CmpCtrl_SpeedRef_Get(&cmpSpd);
    CmpCtrl_RunState_Get(&cmpState);
    CmpCtrl_FaultCode_Get(&cmpFault);
    FanCtrl_SpeedFbk_Get(&fanSpd);
    FanCtrl_FaultCode_Get(&fanFault);

    printf("cmp: staMach=%d runState=0x%02lX fault=0x%02lX spdFbk(0.1rps)=%ld\n",
           (int)g_cmpCtrl.staMach, cmpState, cmpFault, cmpSpd);
    printf("fan: staMach=%d fault=0x%02X spdFbk(0.1rps)=%d\n",
           (int)g_fanCtrl.staMach, fanFault, fanSpd);
    printf("pfc: runState=%d udcFbkFilted=%.1f\n",
           (int)g_pfcCtrl.pfc_run_state, (double)g_pfcCtrl.udcFdbkFilted);
    printf("demo completed OK\n");
    return 0;
}
