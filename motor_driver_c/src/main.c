/*****************************************************************************
 * file name:   main.c
 * description: Application entry point.  Mirrors the initialisation and main
 *              loop of the original firmware.  The periodic control tasks are
 *              driven by peripheral interrupts on the target; the background
 *              loop only sequences start-up, EEPROM loading and slow tasks.
 *****************************************************************************/
#include "my_constdefs.h"
#include "mcp_interface.h"
#include "mcu_ctrl_io.h"
#include "cmp_main_init.h"
#include "fan_main_init.h"
#include "pfc_main_init.h"

/* Speed commands, in 0.1 rps, as in the original main.c. */
short mtr_speed_cmd = 0;
short fan_speed_cmd = 0;

#ifndef MOTOR_DRIVER_HOST_DEMO
int main(void)
{
    /* Ensure all bridges are off before configuring the control blocks. */
    FanCtrl_PwmOutput_Stop();
    CmpCtrl_PwmOutput_Stop();
    PfcCtrl_PwmOutput_Disable();

    PfcCtrl_PowerOn_Init();
    CmpCtrl_PowerOn_Init();
    FanCtrl_PowerOn_Init();

    MtrCtrl_E2Data_Init();
    CmpCtrl_E2Data_Read();
    FanCtrl_E2Data_Read();

    MtrCtrl_Peripheral_Start();

    while (1) {
        CmpCtrl_Speed_Set(mtr_speed_cmd);
        FanCtrl_Speed_Set(fan_speed_cmd);

        if (cmpEpromDataReady == MTR_FLG) {
            PfcCtrl_MainLoop_Task();
        }
        if (fanEpromDataReady == MTR_FLG) {
            FanCtrl_MainLoop_Task();
        }
    }
    return 0;
}
#endif /* MOTOR_DRIVER_HOST_DEMO */
