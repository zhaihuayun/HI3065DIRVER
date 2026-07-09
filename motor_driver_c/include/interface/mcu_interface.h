/***************************************************************************** 
 * file name:   mcu_interface.h
 * copyright:   
 * author:      Motor Driver Team. 
 * description: 
 *****************************************************************************/
#ifndef __MCU_INTERFACE_H__
#define __MCU_INTERFACE_H__

#include "main.h"  

////////////////////////////////////////////////////////////////////////////////////////////
extern void FanCtrl_BootStrap_Start(void);

extern void FanCtrl_BootStrap_Stop(void);

extern void FanCtrl_PwmOutput_Start(void);

extern void FanCtrl_PwmOutput_Stop(void);

extern void FanCtrl_PoeInt_Enable(void);

extern float FanCtrl_CurrADValueA_Get(void);

extern float FanCtrl_CurrADValueB_Get(void);

extern float FanCtrl_CurrADValueC_Get(void);

extern void FanCtrl_PwmDuty_Set(float dutyU, float dutyV, float dutyW);

extern void FanCtrl_PwmDuty_Update(float *dutyUvwLeft, float *dutyUvwRight);

extern void FanCtrl_CurTrigDuty_Update(float dutyAdcTrigA, float dutyAdcTrigB);

////////////////////////////////////////////////////////////////////////////////////////////
extern void CmpCtrl_BootStrap_Start(void);

extern void CmpCtrl_BootStrap_Stop(void);

extern void CmpCtrl_PwmPhaseU_Enable(void);

extern void CmpCtrl_PwmPhaseV_Enable(void);

extern void CmpCtrl_PwmPhaseW_Enable(void);

extern void CmpCtrl_PwmPhaseU_Disable(void);

extern void CmpCtrl_PwmPhaseV_Disable(void);

extern void CmpCtrl_PwmPhaseW_Disable(void);

extern void CmpCtrl_PwmOutput_Start(void);

extern void CmpCtrl_PwmOutput_Stop(void);

extern void CmpCtrl_PwmDuty_Set(float dutyU, float dutyV, float dutyW);

extern void CmpCtrl_CurTrigDuty_Set(float dutyAdcTrigA, float dutyAdcTrigB);

extern void CmpCtrl_PwmCompReg_Set(short cmpRegU, short cmpRegV, short cmpRegW);

extern void CmpCtrl_CurTrigCompReg_Set(unsigned int compRegA, unsigned int compRegB);

//////////////////////////////////////////////////////////////////////////////////////////// 
extern void PfcCtrl_PwmOutput_Enable(void);

extern void PfcCtrl_PwmOutput_Disable(void);

extern void PfcCtrl_PwmOutput_Start(void);

extern void PfcCtrl_PwmOutput_Stop(void);

extern void PfcCtrl_CurTrigDuty_Set(float dutyAdcTrigA, float dutyAdcTrigB);

extern void PfcCtrl_PeriodReg_Set(unsigned short periodRegVal);

extern void PfcCtrl_PwmCompReg_Set(unsigned short compRegVal);

extern void PfcCtrl_CurTrigCompRegA_Set(unsigned short compRegVal);

extern void PfcCtrl_CurTrigCompRegB_Set(unsigned short compRegVal);

////////////////////////////////////////////////////////////////////////////////////////////
extern unsigned int CmpCtrl_currADValueA_Get(void);

extern unsigned int CmpCtrl_currADValueB_Get(void);

extern unsigned int CmpCtrl_TempIpmADValue_Get(void);

extern unsigned int PfcCtrl_currInductADValue_Get(void);

extern unsigned int PfcCtrl_voltBusADValue_Get(void);

extern unsigned int PfcCtrl_voltRectADValue_Get(void);

extern unsigned int MtrCtrl_TempPipeADValue_Get(void);

extern unsigned int MtrCtrl_TempExhaustADValue_Get(void);

extern unsigned int MtrCtrl_TempFanIpmADValue_Get(void);

extern unsigned int MtrCtrl_TempAmbientADValue_Get(void);

extern void MtrCtrl_IIC_SCL_Set(unsigned char setVal);

extern void MtrCtrl_IIC_SDA_Set(unsigned char setVal);

extern unsigned char MtrCtrl_IIC_SDA_Get(void);

extern void MtrCtrl_IIC_SDA_Mode_Set(unsigned char setVal);

extern void mtr_poe_int_re_enable(void);

extern void MtrCtrl_Peripheral_Start(void); 


#endif

//==============================================================
// End of file.
//==============================================================
