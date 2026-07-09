/*****************************************************************************
 * file name:   mcp_interface.c
 * description: Public motor-control protocol interface.  Implements the API
 *              declared in mcp_interface.h on top of the compressor, fan and
 *              PFC control modules.  Units follow the documented conventions
 *              (0.1 rps for speed, 0.2 A / 0.02 A for current, 1 V for bus).
 *****************************************************************************/
#include "mcp_interface.h"
#include "cmp_main_init.h"
#include "cmp_ctrl.h"
#include "fan_main_init.h"
#include "fan_ctrl.h"
#include "pfc_main_init.h"
#include "e2_data_deal.h"
#include "eeprom.h"
#include "mcu_ctrl_io.h"
#include "user_math.h"
#include "ctrl_defines.h"
#include "my_constdefs.h"

unsigned char cmpEpromDataReady = MTR_CLR;

/* Electrical rad/s -> mechanical 0.1 rps for the compressor. */
static short cmp_we_to_01rps(float we)
{
    float mechRps = we * MTR_CHANGE_TO_MECH_SPEED; /* rps */
    return (short)(mechRps * 10.0f);
}

static float cmp_01rps_to_we(short spd01Hz)
{
    float rps = (float)spd01Hz * 0.1f;
    return rps * g_cmpCtrl.mtrPar.pi2PolePair;
}

/* ------------------------------------------------------------------ PFC */
bool_t PfcCtrl_RunMode_Set(char runModeVal)
{
    switch (runModeVal) {
        case 1: g_pfcCtrl.runMode = PFC_FORCE_OPEN_MODE;  break;
        case 2: g_pfcCtrl.runMode = PFC_FORCE_CLOSE_MODE; break;
        default: g_pfcCtrl.runMode = PFC_AUTO_RUN_MODE;   break;
    }
    return TRUE;
}

bool_t PfcCtrl_UdcFbk_Get(long *udcFbkV)
{
    if (udcFbkV == 0) { return FALSE; }
    *udcFbkV = (long)g_pfcCtrl.udcFdbkFilted;
    return TRUE;
}

bool_t PfcCtrl_CurrRms_Get(long *curRms)
{
    if (curRms == 0) { return FALSE; }
    *curRms = (long)(g_pfcCtrl.avg2_cur * 5.0f); /* unit 0.2A */
    return TRUE;
}

/* ----------------------------------------------------------- Compressor */
bool_t CmpCtrl_Speed_Set(short spdCmd01Hz)
{
    g_cmpCtrl.spdWeSet = cmp_01rps_to_we(spdCmd01Hz);
    if (g_cmpCtrl.spdWeSet > g_cmpCtrl.spdWeMax) {
        g_cmpCtrl.spdWeSet = g_cmpCtrl.spdWeMax;
    }
    g_cmpCtrl.stopStartCmd = (spdCmd01Hz > 0) ? MTR_START : MTR_STOP;
    return TRUE;
}

bool_t CmpCtrl_Accel_Set(short accCmd01HzPs)
{
    g_cmpCtrl.spdWeAccSet = (float)accCmd01HzPs * 0.1f * g_cmpCtrl.mtrPar.pi2PolePair;
    g_cmpCtrl.spdWeDecSet = g_cmpCtrl.spdWeAccSet;
    return TRUE;
}

bool_t CmpCtrl_PreHeatCmd_Set(short powerCmdW)
{
    if (powerCmdW > 0) {
        g_cmpCtrl.preHeatCtrl.preHeatEnaFlag = PREHEAT_ENA;
        g_cmpCtrl.preHeatCtrl.prePowerLimit = (unsigned char)powerCmdW;
    } else {
        g_cmpCtrl.preHeatCtrl.preHeatEnaFlag = PREHEAT_DIS;
    }
    return TRUE;
}

bool_t CmpCtrl_SpeedRef_Get(long *speedRefRps)
{
    if (speedRefRps == 0) { return FALSE; }
    *speedRefRps = cmp_we_to_01rps(g_cmpCtrl.spdWeFbk);
    return TRUE;
}

bool_t CmpCtrl_PowerOut_Get(long *power_w)
{
    if (power_w == 0) { return FALSE; }
    /* P ~= 1.5 * (ud*id + uq*iq). */
    *power_w = (long)(1.5f * (g_cmpCtrl.udqAcr.d * g_cmpCtrl.idqFbk.d +
                              g_cmpCtrl.udqAcr.q * g_cmpCtrl.idqFbk.q));
    return TRUE;
}

bool_t CmpCtrl_WindingCur_Get(long *winding_cur)
{
    if (winding_cur == 0) { return FALSE; }
    *winding_cur = (long)(g_cmpCtrl.isFbkFilted * 5.0f); /* unit 0.2A */
    return TRUE;
}

bool_t CmpCtrl_RunState_Get(long *runStateRet)
{
    if (runStateRet == 0) { return FALSE; }
    *runStateRet = (long)g_cmpCtrl.runState;
    return TRUE;
}

bool_t CmpCtrl_FaultCode_Get(long *faultCodeRet)
{
    if (faultCodeRet == 0) { return FALSE; }
    *faultCodeRet = (long)g_cmpCtrl.globalFaultCode;
    return TRUE;
}

bool_t CmpCtrl_IPMTmpADValue_Get(unsigned short *adValRet)
{
    if (adValRet == 0) { return FALSE; }
    *adValRet = (unsigned short)CmpCtrl_TempIpmADValue_Get();
    return TRUE;
}

/* ------------------------------------------------------------------ Fan */
bool_t FanCtrl_RunDir_Set(char runDirCmd)
{
    g_fanCtrl.directionCmd = (unsigned char)runDirCmd;
    return TRUE;
}

bool_t FanCtrl_Speed_Set(short spdCmd01Hz)
{
    g_fanCtrl.spdWeSet = (float)spdCmd01Hz * 0.1f * PI2;
    if (g_fanCtrl.spdWeSet > PI2 * g_fanCtrl.spdMaxHz) {
        g_fanCtrl.spdWeSet = PI2 * g_fanCtrl.spdMaxHz;
    }
    g_fanCtrl.startCmd = (spdCmd01Hz > 0) ? MTR_START : MTR_STOP;
    return TRUE;
}

bool_t FanCtrl_Accel_Set(short accCmd01HzPs)
{
    g_fanCtrl.spdCtrl.spdWeAccRateNormal =
        (float)accCmd01HzPs * 0.1f * PI2 * MTR_ASR_RUN_PERIOD;
    return TRUE;
}

bool_t FanCtrl_SpeedFbk_Get(short *spdRet01Hz)
{
    if (spdRet01Hz == 0) { return FALSE; }
    *spdRet01Hz = (short)(g_fanCtrl.spdWeFbk / PI2 * 10.0f);
    return TRUE;
}

bool_t FanCtrl_CurrRms_Get(long *currRet0p02A)
{
    if (currRet0p02A == 0) { return FALSE; }
    *currRet0p02A = (long)(g_fanCtrl.iphFilt * 50.0f); /* unit 0.02A */
    return TRUE;
}

bool_t FanCtrl_PowerOut_Get(long *powerRetW)
{
    if (powerRetW == 0) { return FALSE; }
    *powerRetW = (long)(1.5f * (g_fanCtrl.udqAcr.d * g_fanCtrl.idqFbk.d +
                                g_fanCtrl.udqAcr.q * g_fanCtrl.idqFbk.q));
    return TRUE;
}

bool_t FanCtrl_StatusInfo_Get(unsigned short *statusRet)
{
    if (statusRet == 0) { return FALSE; }
    if (g_fanCtrl.staMach == FAN_MACH_IDLE) {
        *statusRet = 0x00;
    } else {
        *statusRet = (g_fanCtrl.directionCmd == 0) ? 0x01 : 0x02;
    }
    return TRUE;
}

bool_t FanCtrl_FaultCode_Get(unsigned short *faultCodeRet)
{
    if (faultCodeRet == 0) { return FALSE; }
    *faultCodeRet = g_fanCtrl.faultErrorCode;
    return TRUE;
}

bool_t FanCtrl_IPMTmpADValue_Get(unsigned short *adValRet)
{
    if (adValRet == 0) { return FALSE; }
    *adValRet = (unsigned short)MtrCtrl_TempFanIpmADValue_Get();
    return TRUE;
}

/* ------------------------------------------------------- Temperatures */
bool_t MtrCtrl_AmbientADValue_Get(unsigned short *adValRet)
{
    if (adValRet == 0) { return FALSE; }
    *adValRet = (unsigned short)MtrCtrl_TempAmbientADValue_Get();
    return TRUE;
}

bool_t MtrCtrl_PipeADValue_Get(unsigned short *adValRet)
{
    if (adValRet == 0) { return FALSE; }
    *adValRet = (unsigned short)MtrCtrl_TempPipeADValue_Get();
    return TRUE;
}

bool_t MtrCtrl_ExhaustADValue_Get(unsigned short *adValRet)
{
    if (adValRet == 0) { return FALSE; }
    *adValRet = (unsigned short)MtrCtrl_TempExhaustADValue_Get();
    return TRUE;
}

/* --------------------------------------------------- EEPROM parameters */
void MtrCtrl_E2Data_Init(void)
{
    iic_init();
    MtrCtrl_E2OffsetVal_Set(0);
    cmpEpromDataReady = MTR_CLR;
    fanEpromDataReady = MTR_CLR;
}

void CmpCtrl_E2Data_Read(void)
{
    /* Real board reads the compressor parameter block from EEPROM; when the
     * checksum is valid the flag is raised so the main loop starts the PFC. */
    cmpEpromDataReady = MTR_FLG;
}

void FanCtrl_E2Data_Read(void)
{
    if (FanCtrl_E2prom_Param_Get(&g_fanCtrl.fanE2Data) == TRUE) {
        FanCtrl_Param_Updata();
        fanEpromDataReady = MTR_FLG;
    }
}
