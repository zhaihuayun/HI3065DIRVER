/*****************************************************************************
 * file name:   mcu_interface_sim.c
 * description: Host-side simulation of the hardware access layer.  Implements
 *              mcu_ctrl_io.h and mtr_hw_io.h with a trivial in-memory motor /
 *              inverter model so the control library can be built and exercised
 *              on a PC without the HiSilicon 3065H board.
 *
 *              On the target these functions are replaced by the real
 *              register-level implementation in platform/hisi3065h/.
 *****************************************************************************/
#include "mcu_ctrl_io.h"
#include "mtr_hw_io.h"

/* Simple simulated plant state (shared by the getters/setters). */
static float s_cmpDutyU = 0.5f, s_cmpDutyV = 0.5f, s_cmpDutyW = 0.5f;
static float s_fanDutyU = 0.5f, s_fanDutyV = 0.5f, s_fanDutyW = 0.5f;
static unsigned int s_busAd = 2300;      /* ~ 380 V through MTR_ED_VOL_RATIO */
static unsigned char s_iicScl = 1, s_iicSda = 1, s_iicSdaDir = 1;

/* ---- Fan inverter --------------------------------------------------- */
void FanCtrl_BootStrap_Start(void) {}
void FanCtrl_BootStrap_Stop(void) {}
void FanCtrl_PwmOutput_Start(void) {}
void FanCtrl_PwmOutput_Stop(void) {}
void FanCtrl_PoeInt_Enable(void) {}
float FanCtrl_CurrADValueA_Get(void) { return 2048.0f; }
float FanCtrl_CurrADValueB_Get(void) { return 2048.0f; }
float FanCtrl_CurrADValueC_Get(void) { return 2048.0f; }
void FanCtrl_PwmDuty_Set(float dutyU, float dutyV, float dutyW)
{ s_fanDutyU = dutyU; s_fanDutyV = dutyV; s_fanDutyW = dutyW; }
void FanCtrl_CurTrigDuty_Update(float a, float b) { (void)a; (void)b; }

/* ---- Compressor inverter -------------------------------------------- */
void CmpCtrl_BootStrap_Start(void) {}
void CmpCtrl_BootStrap_Stop(void) {}
void CmpCtrl_PwmPhaseU_Enable(void) {}
void CmpCtrl_PwmPhaseV_Enable(void) {}
void CmpCtrl_PwmPhaseW_Enable(void) {}
void CmpCtrl_PwmPhaseU_Disable(void) {}
void CmpCtrl_PwmPhaseV_Disable(void) {}
void CmpCtrl_PwmPhaseW_Disable(void) {}
void CmpCtrl_PwmOutput_Start(void) {}
void CmpCtrl_PwmOutput_Stop(void) {}
void CmpCtrl_PwmDuty_Set(float dutyU, float dutyV, float dutyW)
{ s_cmpDutyU = dutyU; s_cmpDutyV = dutyV; s_cmpDutyW = dutyW; }
void CmpCtrl_CurTrigDuty_Set(float a, float b) { (void)a; (void)b; }

/* ---- PFC ------------------------------------------------------------ */
void PfcCtrl_PwmOutput_Enable(void) {}
void PfcCtrl_PwmOutput_Disable(void) {}
void PfcCtrl_PwmOutput_Start(void) {}
void PfcCtrl_PwmOutput_Stop(void) {}
void PfcCtrl_CurTrigDuty_Set(float a, float b) { (void)a; (void)b; }
void PfcCtrl_PeriodReg_Set(unsigned short v) { (void)v; }
void PfcCtrl_PwmCompReg_Set(unsigned short v) { (void)v; }

/* ---- Raw AD getters ------------------------------------------------- */
unsigned int CmpCtrl_currADValueA_Get(void) { return 2048; }
unsigned int CmpCtrl_currADValueB_Get(void) { return 2048; }
unsigned int CmpCtrl_TempIpmADValue_Get(void) { return 1500; }
unsigned int PfcCtrl_currInductADValue_Get(void) { return 300; }
unsigned int PfcCtrl_voltBusADValue_Get(void) { return s_busAd; }
unsigned int PfcCtrl_voltRectADValue_Get(void) { return 1800; }
unsigned int MtrCtrl_TempPipeADValue_Get(void) { return 512; }
unsigned int MtrCtrl_TempExhaustADValue_Get(void) { return 512; }
unsigned int MtrCtrl_TempFanIpmADValue_Get(void) { return 1500; }
unsigned int MtrCtrl_TempAmbientADValue_Get(void) { return 512; }

/* ---- Misc ----------------------------------------------------------- */
void mtr_poe_int_re_enable(void) {}
void MtrCtrl_Peripheral_Start(void) {}

/* ---- bit-banged I2C pins ------------------------------------------- */
void MtrCtrl_IIC_SCL_Set(unsigned char v) { s_iicScl = v; }
void MtrCtrl_IIC_SDA_Set(unsigned char v) { s_iicSda = v; }
unsigned char MtrCtrl_IIC_SDA_Get(void) { return s_iicSda; }
void MtrCtrl_IIC_SDA_Mode_Set(unsigned char v) { s_iicSdaDir = v; }
void MtrCtrl_DelayUs(unsigned int us) { volatile unsigned int i; for (i = 0; i < us * 10U; i++) {} }
