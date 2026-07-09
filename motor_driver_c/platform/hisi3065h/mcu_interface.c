/*****************************************************************************
 * file name:   mcu_interface.c  (HiSilicon 3065H target)
 * description: Hardware access layer for the HiSilicon 3065H (RISC-V core).
 *              Maps the control-library primitives (mcu_ctrl_io.h / mtr_hw_io.h)
 *              onto the chip HAL peripherals configured in system_init.c:
 *                - APT0/APT3/APT8 : three PWM bridges (fan / compressor / PFC)
 *                - ADC0/ADC1/ADC2 : phase-current, bus-voltage, temperature
 *                - GPIO           : bit-banged I2C for the parameter EEPROM
 *
 *              This file is compiled ONLY as part of the on-target firmware
 *              (it depends on the HiSilicon SDK headers via "main.h").  It is
 *              excluded from the host build.  The signatures are identical to
 *              those in mcu_ctrl_io.h so the control library links unchanged.
 *****************************************************************************/
#include "main.h"          /* SDK: APT/ADC/GPIO handles + HAL prototypes */
#include "sys_defines.h"

/* Handles created by the IDE-generated system_init.c. */
extern APT_Handle  g_apt0;   /* fan bridge        */
extern APT_Handle  g_apt3;   /* compressor bridge */
extern APT_Handle  g_apt8;   /* PFC boost switch  */
extern ADC_Handle  g_adc0;   /* compressor shunts */
extern ADC_Handle  g_adc1;   /* fan shunts        */
extern ADC_Handle  g_adc2;   /* bus / temperature */
extern GPIO_Handle g_gpio1;  /* I2C SCL/SDA       */

#define IIC_SCL_PIN  GPIO_PIN_0
#define IIC_SDA_PIN  GPIO_PIN_1

/* ---- helpers -------------------------------------------------------- */
static unsigned short duty_to_reg(float duty)
{
    if (duty > MTR_MAX_DUTY) { duty = MTR_MAX_DUTY; }
    if (duty < MTR_MIN_DUTY) { duty = MTR_MIN_DUTY; }
    return (unsigned short)(duty * MTR_MAX_DUTY_REG_F);
}

/* ---- Compressor bridge (APT3) --------------------------------------- */
void CmpCtrl_PwmOutput_Start(void) { HAL_APT_StartModule(RUN_APT3); }
void CmpCtrl_PwmOutput_Stop(void)  { HAL_APT_StopModule(RUN_APT3); }
void CmpCtrl_BootStrap_Start(void) { DCL_APT_ForcePWMOutputLow(g_apt3.baseAddress); }
void CmpCtrl_BootStrap_Stop(void)  { DCL_APT_DisableForceOutput(g_apt3.baseAddress); }
void CmpCtrl_PwmPhaseU_Enable(void)  {}
void CmpCtrl_PwmPhaseV_Enable(void)  {}
void CmpCtrl_PwmPhaseW_Enable(void)  {}
void CmpCtrl_PwmPhaseU_Disable(void) {}
void CmpCtrl_PwmPhaseV_Disable(void) {}
void CmpCtrl_PwmPhaseW_Disable(void) {}

void CmpCtrl_PwmDuty_Set(float dutyU, float dutyV, float dutyW)
{
    DCL_APT_SetCounterCompare(g_apt3.baseAddress, APT_COMPARE_REFERENCE_A, duty_to_reg(dutyU));
    /* APT4/APT5 mirror APT3 for the V/W legs on this board. */
    DCL_APT_SetCounterCompare((APT_RegStruct *)APT4_BASE, APT_COMPARE_REFERENCE_A, duty_to_reg(dutyV));
    DCL_APT_SetCounterCompare((APT_RegStruct *)APT5_BASE, APT_COMPARE_REFERENCE_A, duty_to_reg(dutyW));
}

void CmpCtrl_CurTrigDuty_Set(float dutyAdcTrigA, float dutyAdcTrigB)
{
    DCL_APT_SetADCTriggerCountPeriod(g_apt3.baseAddress, APT_COMPARE_REFERENCE_C,
                                     (unsigned short)(dutyAdcTrigA * MTR_MAX_DUTY_REG_F));
    DCL_APT_SetADCTriggerCountPeriod(g_apt3.baseAddress, APT_COMPARE_REFERENCE_D,
                                     (unsigned short)(dutyAdcTrigB * MTR_MAX_DUTY_REG_F));
}

/* ---- Fan bridge (APT0) ---------------------------------------------- */
void FanCtrl_PwmOutput_Start(void) { HAL_APT_StartModule(RUN_APT0); }
void FanCtrl_PwmOutput_Stop(void)  { HAL_APT_StopModule(RUN_APT0); }
void FanCtrl_BootStrap_Start(void) { DCL_APT_ForcePWMOutputLow(g_apt0.baseAddress); }
void FanCtrl_BootStrap_Stop(void)  { DCL_APT_DisableForceOutput(g_apt0.baseAddress); }
void FanCtrl_PoeInt_Enable(void)   { HAL_APT_IRQService(&g_apt0); }

void FanCtrl_PwmDuty_Set(float dutyU, float dutyV, float dutyW)
{
    DCL_APT_SetCounterCompare(g_apt0.baseAddress, APT_COMPARE_REFERENCE_A, duty_to_reg(dutyU));
    DCL_APT_SetCounterCompare((APT_RegStruct *)APT1_BASE, APT_COMPARE_REFERENCE_A, duty_to_reg(dutyV));
    DCL_APT_SetCounterCompare((APT_RegStruct *)APT2_BASE, APT_COMPARE_REFERENCE_A, duty_to_reg(dutyW));
}

void FanCtrl_CurTrigDuty_Update(float dutyAdcTrigA, float dutyAdcTrigB)
{
    DCL_APT_SetADCTriggerCountPeriod(g_apt0.baseAddress, APT_COMPARE_REFERENCE_C,
                                     (unsigned short)(dutyAdcTrigA * MTR_MAX_DUTY_REG_F));
    DCL_APT_SetADCTriggerCountPeriod(g_apt0.baseAddress, APT_COMPARE_REFERENCE_D,
                                     (unsigned short)(dutyAdcTrigB * MTR_MAX_DUTY_REG_F));
}

float FanCtrl_CurrADValueA_Get(void) { return (float)HAL_ADC_GetConvResult(&g_adc1, ADC_SOC_NUM0); }
float FanCtrl_CurrADValueB_Get(void) { return (float)HAL_ADC_GetConvResult(&g_adc1, ADC_SOC_NUM1); }
float FanCtrl_CurrADValueC_Get(void) { return (float)HAL_ADC_GetConvResult(&g_adc1, ADC_SOC_NUM2); }

/* ---- PFC boost (APT8) ----------------------------------------------- */
void PfcCtrl_PwmOutput_Enable(void)  { HAL_APT_StartModule(RUN_APT8); }
void PfcCtrl_PwmOutput_Disable(void) { HAL_APT_StopModule(RUN_APT8); }
void PfcCtrl_PwmOutput_Start(void)   { HAL_APT_StartModule(RUN_APT8); }
void PfcCtrl_PwmOutput_Stop(void)    { HAL_APT_StopModule(RUN_APT8); }
void PfcCtrl_PeriodReg_Set(unsigned short v) { DCL_APT_SetTimerPeriod(g_apt8.baseAddress, v); }
void PfcCtrl_PwmCompReg_Set(unsigned short v)
{ DCL_APT_SetCounterCompare(g_apt8.baseAddress, APT_COMPARE_REFERENCE_A, v); }
void PfcCtrl_CurTrigDuty_Set(float a, float b)
{
    DCL_APT_SetADCTriggerCountPeriod(g_apt8.baseAddress, APT_COMPARE_REFERENCE_C,
                                     (unsigned short)(a * MTR_MAX_DUTY_REG_F));
    DCL_APT_SetADCTriggerCountPeriod(g_apt8.baseAddress, APT_COMPARE_REFERENCE_D,
                                     (unsigned short)(b * MTR_MAX_DUTY_REG_F));
}

/* ---- Raw AD getters ------------------------------------------------- */
unsigned int CmpCtrl_currADValueA_Get(void)   { return HAL_ADC_GetConvResult(&g_adc0, ADC_SOC_NUM0); }
unsigned int CmpCtrl_currADValueB_Get(void)   { return HAL_ADC_GetConvResult(&g_adc0, ADC_SOC_NUM1); }
unsigned int CmpCtrl_TempIpmADValue_Get(void) { return HAL_ADC_GetConvResult(&g_adc0, ADC_SOC_NUM2); }
unsigned int PfcCtrl_currInductADValue_Get(void) { return HAL_ADC_GetConvResult(&g_adc2, ADC_SOC_NUM0); }
unsigned int PfcCtrl_voltBusADValue_Get(void)    { return HAL_ADC_GetConvResult(&g_adc2, ADC_SOC_NUM1); }
unsigned int PfcCtrl_voltRectADValue_Get(void)   { return HAL_ADC_GetConvResult(&g_adc2, ADC_SOC_NUM2); }
unsigned int MtrCtrl_TempPipeADValue_Get(void)    { return HAL_ADC_GetConvResult(&g_adc2, ADC_SOC_NUM3); }
unsigned int MtrCtrl_TempExhaustADValue_Get(void) { return HAL_ADC_GetConvResult(&g_adc2, ADC_SOC_NUM4); }
unsigned int MtrCtrl_TempFanIpmADValue_Get(void)  { return HAL_ADC_GetConvResult(&g_adc1, ADC_SOC_NUM4); }
unsigned int MtrCtrl_TempAmbientADValue_Get(void) { return HAL_ADC_GetConvResult(&g_adc2, ADC_SOC_NUM5); }

/* ---- Misc ----------------------------------------------------------- */
void mtr_poe_int_re_enable(void)   { HAL_APT_IRQService(&g_apt3); }
void MtrCtrl_Peripheral_Start(void)
{
    HAL_APT_StartModule(RUN_APT0 | RUN_APT3 | RUN_APT8);
}

/* ---- bit-banged I2C pins (GPIO1) ------------------------------------ */
void MtrCtrl_IIC_SCL_Set(unsigned char v)
{ HAL_GPIO_SetValue(&g_gpio1, IIC_SCL_PIN, v ? GPIO_HIGH_LEVEL : GPIO_LOW_LEVEL); }
void MtrCtrl_IIC_SDA_Set(unsigned char v)
{ HAL_GPIO_SetValue(&g_gpio1, IIC_SDA_PIN, v ? GPIO_HIGH_LEVEL : GPIO_LOW_LEVEL); }
unsigned char MtrCtrl_IIC_SDA_Get(void)
{ return (unsigned char)HAL_GPIO_GetPinValue(&g_gpio1, IIC_SDA_PIN); }
void MtrCtrl_IIC_SDA_Mode_Set(unsigned char out)
{ HAL_GPIO_SetDirection(&g_gpio1, IIC_SDA_PIN, out ? GPIO_OUTPUT_MODE : GPIO_INPUT_MODE); }
void MtrCtrl_DelayUs(unsigned int us) { BASE_FUNC_DELAY_US(us); }
