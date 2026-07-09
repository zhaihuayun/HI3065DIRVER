/*****************************************************************************
 * file name:   cmp_main_init.h
 * description: Compressor control top-level handle and state machine.
 *              CmpCtrlHandle layout (1212 bytes) is reconstructed from the
 *              shipped library debug information.
 *****************************************************************************/
#ifndef _CMP_MAIN_INIT_H_
#define _CMP_MAIN_INIT_H_

#include "my_typedefs.h"
#include "motor_param.h"
#include "pid_ctrl.h"
#include "acr_ctrl.h"
#include "pll_ctrl.h"
#include "observer.h"
#include "mtpa_ctrl.h"
#include "volt_decp_deal.h"
#include "pkc_ctrl.h"
#include "cmp_sub_ctrl.h"

/* Compressor control state machine. */
typedef enum {
    CMP_STA_IDLE      = 0,
    CMP_PFC_OFFSET    = 1,
    CMP_STA_OFFSET    = 2,
    CMP_STA_BOOTSTRAP = 3,
    CMP_STA_PREHEAT   = 4,
    CMP_STA_LOCATION  = 5,
    CMP_STA_KTS_RUN   = 6,
    CMP_STA_ID_CTRL   = 7,
    CMP_STA_MTPA_CTRL = 8,
    CMP_STA_FW_CTRL   = 9,
    CMP_STA_MAX_VOL   = 10
} CmpStaMachEnum;

/* PWM duty-modification bit field. */
typedef union {
    unsigned char val;
    struct {
        unsigned char uMod : 1;
        unsigned char vMod : 1;
        unsigned char wMod : 1;
        unsigned char rsv  : 5;
    } bits;
} mod_str;

/* Top level compressor control handle (1212 bytes). */
typedef struct {
    CmpStaMachEnum staMach;
    unsigned char  runState;
    unsigned char  modeState;
    unsigned char  accDecState;
    unsigned char  powerReadyFlag;
    unsigned char  stopStartCmd;
    unsigned char  faultErrCode;
    unsigned char  globalFaultCode;
    unsigned short startStableCnt;
    unsigned short restartWaitCnt;
    unsigned char  mtpaRunEnaFlag;
    float          thetaDelt;
    float          thetaFbk;
    float          thetaComp;
    float          thetaCompK;
    float          thetaCompKGain;
    float          thetaCompKMin;
    float          thetaCompKMax;
    float          thetaCompKChangeScl;
    float          thetaCompKChangeCst;
    float          spdWeSet;
    float          spdWeRef;
    float          spdWeFbk;
    float          spdWePll;
    float          spdWeErr;
    float          spdWeErrFilted;
    float          spdWeAcc;
    float          spdWeDec;
    float          torqueTotal;
    unsigned char  bootStrapCnt;
    unsigned char  restartAllowCnt;
    unsigned char  sampleFlag;
    unsigned char  stopNoFaultFlag;
    unsigned short curOffsetCalcCnt;
    unsigned long  curOffsetCalcSum;
    float          curOffsetCalcVal;
    float          currPhA;
    float          currPhB;
    float          currPhAvr;
    AxisUvw        iuvwFbk;
    AxisAlBe       ialbeFbk;
    AxisDq         idqFbk;
    AxisDq         idqFbkFilted;
    AxisDq         idqFbkFilted2;
    AxisDq         idqRef;
    TrigFuncVal    trigVal;
    float          currPhMax;
    float          isFbk;
    float          isFbkFilted;
    float          isFbk50msFilted;
    AxisDq         udqAcr;
    AxisDq         udqDecp;
    float          usDecp;
    float          usDecpMax;
    float          usDecpMaxBuf;
    float          usDecpFilted;
    float          usDivUdcRatio;
    float          usDivUdcRatioNoMax;
    unsigned char  usDivUdcSaturFlag;
    float          usDivUdcSaturHoldCnt;
    float          udcFdbk1MsFilted;
    float          udcFdbk2MsFilted;
    float          udcFdbk100MsFilted;
    float          dutyVs;
    short          u_reg;
    short          v_reg;
    short          w_reg;
    unsigned short u_old;
    unsigned short v_old;
    unsigned short w_old;
    mod_str        modifyFlag;
    unsigned char  lostStepCheckCnt;
    unsigned short lostPhaseCheckCnt;
    unsigned short lostPhaseCheckUCnt;
    unsigned short lostPhaseCheckVCnt;
    unsigned short lostPhaseCheckWCnt;
    unsigned short pfcShuntErrCheckCnt;
    unsigned short spdErrCheckCnt;
    unsigned short powerErrCheckCnt;
    unsigned short overLoadCheckIntervCnt;
    unsigned short cmpOverLoadCheckCnt;
    unsigned short pfcOverLoadCheckCnt;
    unsigned short cmpOverLoadCheckContinuCnt;
    unsigned short pfcOverLoadCheckContinuCnt;
    unsigned char  cmpCurShuntErrCheckFinishFlag;
    PreheatHandle      preHeatCtrl;
    TorqueCtrlHandle   torqueCtrl;
    FluxWeakHandle     fluxWeakCtrl;
    PkcCtrlHandle      pkcCtrl;
    ObsCtrlHandle      obsCtrl;
    KtsCtrlHandle      ktsCtrl;
    OpenLoopCtrlHandle openLoopCtrl;
    PllCtrlHandle      pllCtrl;
    cmpAsrCtrlHandle   cmpAsrCtrl;
    AcrCtrlHandle      acrCtrl;
    VoltDecpHandle     voltDecp;
    MptaCtrlHandle     mtpaCtrl;
    MotorParHandle     mtrPar;
    unsigned short startStableNum;
    unsigned short restartWaitNum;
    float          spdWeMin;
    float          spdWeMax;
    float          spdWeLowerLimit;
    float          spdWeLowStable;
    float          spdWeErrFilterGain;
    float          spdWeAccSet;
    float          spdWeDecSet;
    float          spdWeAccMin;
    float          spdWeAccVoltSatur;
    float          spdWeAccDecOverLoad;
    float          spdWeAccDecReduce;
    float          spdWeGainParamsChange;
    unsigned char  restartAllowNum;
    float          cmpCurSampleGain;
    float          idqFbkFilterCoef;
    float          idqFbkFilterCoef2;
    float          idqFdbkFilterCoefMin;
    float          idqFbkFilterCoefBackup;
    float          idqFbkFilterCoefDecScl;
    float          idqFbkFilterCoefDecCst;
    float          isFbkFilterCoef;
    float          usDivUdcPam;
    float          usDivUdcPamMax;
    float          usDivUdcSatur;
    float          usDivUdcSaturHoldNum;
    unsigned short pfcShuntErrCheckNum;
    float          pfcShuntErrCheckCurMin;
    unsigned short lostPhaseCheckNum;
    float          lostPhaseCheckCurMin;
    float          spdErrCheckOmegaMin;
    unsigned short ipmTempOverCheckValMax;
    unsigned short ipmTempRecoverCheckValMin;
    float          cmpShuntErrCheckCurLimit;
    float          cmpShuntErrCheckVsDecpLimit;
    float          powerErrCheckVoltLimit;
    float          cmpOverLoadCheckCurLimit;
    float          pfcOverLoadCheckCurLimit;
    float          cmpOverLoadSpdDownCurLimit;
    float          cmpOverLoadSpdDownRecvCurLimit;
    float          pfcOverLoadSpdDownCurLimit;
    float          pfcOverLoadSpdDownRecvCurLimit;
    float          overCurrSoftwareLimit;
    float          overVoltCheckValLimit;
    float          underVoltCheckValLimit;
    float          thetaCompStartId;
    float          thetaCompKGainMax;
    float          thetaCompKGainFilterCoef;
    float          thetaCompKChangeOmegaMin;
    float          idqFdbkFilterCoef2DecOmegaMin;
    float          omegaErrFiltedCoef;
} CmpCtrlHandle;

extern CmpCtrlHandle g_cmpCtrl;

void CmpCtrl_PowerOn_Init(void);
void CmpCtrl_ReStart_Init(CmpCtrlHandle *pCtrl);
void mtr_preheat_var_reset(void);

#endif /* _CMP_MAIN_INIT_H_ */
