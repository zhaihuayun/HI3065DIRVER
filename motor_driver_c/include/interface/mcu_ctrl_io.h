/*****************************************************************************
 * file name:   mcu_ctrl_io.h
 * description: Hardware access layer used by the control modules, decoupled
 *              from the HAL headers so the control library builds on any
 *              target (3065H hardware or a host-side simulator).
 *
 *              The signatures match the shipped mcu_interface.h exactly; the
 *              two are kept separate only so the control code does not have
 *              to pull in "main.h"/the full peripheral HAL.
 *****************************************************************************/
#ifndef _MCU_CTRL_IO_H_
#define _MCU_CTRL_IO_H_

/* ---- Fan inverter --------------------------------------------------- */
void  FanCtrl_BootStrap_Start(void);
void  FanCtrl_BootStrap_Stop(void);
void  FanCtrl_PwmOutput_Start(void);
void  FanCtrl_PwmOutput_Stop(void);
void  FanCtrl_PoeInt_Enable(void);
float FanCtrl_CurrADValueA_Get(void);
float FanCtrl_CurrADValueB_Get(void);
float FanCtrl_CurrADValueC_Get(void);
void  FanCtrl_PwmDuty_Set(float dutyU, float dutyV, float dutyW);
void  FanCtrl_CurTrigDuty_Update(float dutyAdcTrigA, float dutyAdcTrigB);

/* ---- Compressor inverter -------------------------------------------- */
void  CmpCtrl_BootStrap_Start(void);
void  CmpCtrl_BootStrap_Stop(void);
void  CmpCtrl_PwmPhaseU_Enable(void);
void  CmpCtrl_PwmPhaseV_Enable(void);
void  CmpCtrl_PwmPhaseW_Enable(void);
void  CmpCtrl_PwmPhaseU_Disable(void);
void  CmpCtrl_PwmPhaseV_Disable(void);
void  CmpCtrl_PwmPhaseW_Disable(void);
void  CmpCtrl_PwmOutput_Start(void);
void  CmpCtrl_PwmOutput_Stop(void);
void  CmpCtrl_PwmDuty_Set(float dutyU, float dutyV, float dutyW);
void  CmpCtrl_CurTrigDuty_Set(float dutyAdcTrigA, float dutyAdcTrigB);

/* ---- PFC ------------------------------------------------------------ */
void  PfcCtrl_PwmOutput_Enable(void);
void  PfcCtrl_PwmOutput_Disable(void);
void  PfcCtrl_PwmOutput_Start(void);
void  PfcCtrl_PwmOutput_Stop(void);
void  PfcCtrl_CurTrigDuty_Set(float dutyAdcTrigA, float dutyAdcTrigB);
void  PfcCtrl_PeriodReg_Set(unsigned short periodRegVal);
void  PfcCtrl_PwmCompReg_Set(unsigned short compRegVal);

/* ---- Raw AD getters ------------------------------------------------- */
unsigned int CmpCtrl_currADValueA_Get(void);
unsigned int CmpCtrl_currADValueB_Get(void);
unsigned int CmpCtrl_TempIpmADValue_Get(void);
unsigned int PfcCtrl_currInductADValue_Get(void);
unsigned int PfcCtrl_voltBusADValue_Get(void);
unsigned int PfcCtrl_voltRectADValue_Get(void);
unsigned int MtrCtrl_TempPipeADValue_Get(void);
unsigned int MtrCtrl_TempExhaustADValue_Get(void);
unsigned int MtrCtrl_TempFanIpmADValue_Get(void);
unsigned int MtrCtrl_TempAmbientADValue_Get(void);

/* ---- Misc ----------------------------------------------------------- */
void  mtr_poe_int_re_enable(void);
void  MtrCtrl_Peripheral_Start(void);

#endif /* _MCU_CTRL_IO_H_ */
