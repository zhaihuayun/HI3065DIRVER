/*****************************************************************************
 * file name:   fan_main_init.h
 * description: DC fan control top-level handle and state machine.
 *              FanCtrlHandle layout (1284 bytes) recovered from the shipped
 *              library debug information.
 *****************************************************************************/
#ifndef _FAN_MAIN_INIT_H_
#define _FAN_MAIN_INIT_H_

#include "my_typedefs.h"
#include "motor_param.h"
#include "acr_ctrl.h"
#include "pll_ctrl.h"
#include "asr_ctrl.h"
#include "volt_decp_deal.h"
#include "svpwm_curr_triger.h"
#include "curr_phase_sample.h"
#include "fan_sub_ctrl.h"

/* Fan control internal state machine. */
typedef enum {
    FAN_MACH_IDLE       = 0,
    FAN_MACH_OFFSET     = 1,
    FAN_MACH_BOOTSTRAP  = 2,
    FAN_MACH_WINDDETECT = 3,
    FAN_MACH_STARTUP    = 4,
    FAN_MACH_CLOSELOOP  = 5
} FanStaMachEnum;

/* Fan run stage reported through the MCP interface. */
typedef enum {
    FAN_STA_IDLE         = 0,
    FAN_STA_ACC_NORMAL   = 1,
    FAN_STA_DEC_NORMAL   = 2,
    FAN_STA_CONST_NORMAL = 3,
    FAN_STA_ACC_OVERLD   = 4,
    FAN_STA_DEC_OVERLD   = 5,
    FAN_STA_CONST_OVERLD = 6,
    FAN_STA_FAULT        = 7,
    FAN_STA_STOP         = 8
} FanStageEnum;

typedef void (*FanVoidFunc)(void);

/* Fan control top-level handle (1284 bytes). */
typedef struct {
    unsigned short   stageFdbk;
    FanStageEnum     ctrlStage;
    FanStaMachEnum   staMach;
    unsigned char    startCmd;
    unsigned char    reStartCmd;
    unsigned char    directionCmd;
    unsigned char    reStartEnable;
    unsigned short   reStartEnaDelayCnt;
    unsigned char    reStartAllowCnt;
    unsigned char    faultExitFlag;
    unsigned short   bootStrapCnt;
    unsigned short   bootStrapSta;
    unsigned char    pwmOutEnaFlag;
    unsigned short   faultErrorCode;
    unsigned short   faultErrorFdbk;
    unsigned char    faultErrorFdbkClrEna;
    unsigned short   faultErrorFdbkClrCnt;
    unsigned char    faultErrorFdbkClrCntBegin;
    unsigned char    faultCheckEnable;
    float            udcFilted;
    float            spdFreqSet;
    float            spdWeSet;
    float            spdWeGet;
    float            spdWeRef;
    float            spdWeFbk;
    float            spdWeFbkFilted;
    float            thetaFbk;
    float            thetaRotor;
    float            thetaUdqDecp;
    float            thetaUsDrv;
    float            thetaDelt;
    float            thetaDeltFilted;
    float            torqueVal;
    float            iphRms;
    float            iphFilt;
    AxisUvw          iuvwFbk;
    AxisAlBe         ialbeFbk;
    AxisDq           idqFbk;
    AxisDq           idqFbkFilted;
    AxisDq           idqRef;
    AxisDq           idqRefFilted;
    AxisDq           udqAcr;
    AxisDq           udqDecp;
    float            usDecp;
    float            usDivUdcRatio;
    TrigFuncVal      trigVal;
    SpdCtrlHandle    spdCtrl;
    StartUpHandle    startUp;
    WindDetectHandle windDetect;
    AcrCtrlHandle    acrCtrl;
    VoltDecpHandle   voltDecp;
    ThetaDeltHandle  thetaDeltCalc;
    PllCtrlHandle    pllCtrl;
    AsrCtrlHandle    asrCtrl;
    CurRefCalcHandle curRefCalc;
    FaultDealHandle  faultDeal;
    FanE2DataHandle  fanE2Data;
    SvPwmCurTrgHandle svPwmCurTrg;
    CurrSampleHandle curPhaSample;
    FanVoidFunc      Func_PoeInt_Enable;
    FanVoidFunc      Func_BootStrap_Enable;
    FanVoidFunc      Func_BootStrap_Disable;
    FanVoidFunc      Func_PwmOutput_Enable;
    FanVoidFunc      Func_PwmOutput_Disable;
    MotorParHandle   mtrPar;
    float            spdMaxHz;
    float            spdMinHz;
    float            curSampleGain;
    float            stupCurPosA;
    float            stupTimPosS;
    float            stupTimSynS;
    float            stupFreqSynHz;
    float            stupAntiTorqeCoef;
    float            stupFlowTorqeCoef;
    float            idqFilterFreq;
    float            iphFilterCoef;
    float            udcFilterFc;
    float            udcFilterCoef;
    float            idqFilterCoef;
    float            thetaDeltFilterCoef;
    AxisDq           idqRefFilterCoef;
    float            thetaDeltRefCoef;
    float            usLimitRateCoef;
    float            periodPwmSec;
    float            periodPllCtrlSec;
    float            periodAsrCtrlSec;
    unsigned short   reStartEnaHoldTime;
    unsigned char    reStartAllowCntMax;
    unsigned short   faultErrorFdbkClrCntMax;
    float            ipmOverTempValue;
    float            ipmOverTempRecValue;
} FanCtrlHandle;

extern FanCtrlHandle g_fanCtrl;

void FanCtrl_PowerOn_Init(void);
void FanCtrl_ReStart_Init(FanCtrlHandle *pCtrl);

#endif /* _FAN_MAIN_INIT_H_ */
