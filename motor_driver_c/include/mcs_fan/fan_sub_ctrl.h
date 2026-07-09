/*****************************************************************************
 * file name:   fan_sub_ctrl.h
 * description: Sub-controller handles used by the DC fan module: speed
 *              regulator, open-loop start-up, wind (windmilling) detection,
 *              current-reference calculation, angle-error calculation,
 *              fault handling and the EEPROM parameter block.
 *****************************************************************************/
#ifndef _FAN_SUB_CTRL_H_
#define _FAN_SUB_CTRL_H_

#include "my_typedefs.h"
#include "motor_param.h"

/* --- fan speed regulator, 60 bytes -------------------------------------- */
typedef struct {
    unsigned char overLoadFlag;
    unsigned char spdConstStatus;
    unsigned char spdIncrsStatus;
    unsigned char spdDecrsStatus;
    float currFiltStableCtrl;
    float spdWeSetMin;
    float currOverLoadStopSpdDown;
    float currOverLoadStartSpdDown;
    float spdWeLowStableCtrl;
    float spdWeHighStableCtrl;
    float spdWeAccRateNormal;
    float spdWeAccRateLowStable;
    float spdWeAccRateHighStable;
    float spdWeAccRateOverLoad;
    float currLowStableCtrl;
    float currHighStableCtrl;
    float currFiltCoefStableCtrl;
    float currFiltTimeConst;
} SpdCtrlHandle;

/* --- fan open-loop start-up, 104 bytes ---------------------------------- */
typedef struct {
    volatile unsigned long timeCnt;
    volatile float         timeSec;
    volatile AxisDq        idqRef;
    volatile AxisDq        idqFbkFilt;
    volatile AxisDq        idqFbkReal;
    volatile AxisDq        idqFbkRealFilt;
    volatile float         weRef;
    volatile float         thetaErrFilt;
    volatile int           closeLoopFlag;
    volatile unsigned char openLoopStartFlag;
    volatile unsigned char idIncFlowFinished;
    volatile float         timePos;
    volatile float         timeSyn;
    volatile float         idSet;
    volatile float         iqAddStepAnti;
    volatile float         iqMaxCoefAnti;
    volatile float         idSetGainFlow;
    volatile float         idSetCoefFlow;
    volatile float         idRefCoefFLow;
    volatile float         idqRealCoef;
    volatile float         freqSetSyn;
    volatile float         idqFbkRealFiltCoef;
    MotorParHandle        *pMtrPar;
} StartUpHandle;

/* --- wind (windmilling) detection, 132 bytes ---------------------------- */
typedef struct {
    volatile AxisDq        idqRef;
    volatile AxisDq        idqFbkMax;
    volatile AxisAlBe      ualbeRef;
    volatile float         thetaEst;
    volatile float         thetaEstNext;
    volatile float         thetaEstPrev;
    volatile float         thetaEstError;
    volatile float         pllProptial;
    volatile float         pllIntegral;
    volatile float         wePllOut;
    volatile float         wePllOutFilted;
    volatile float         wePllOutFiltedAbs;
    volatile unsigned short detectTimeCnt;
    volatile unsigned char  detectCycleCnt;
    volatile unsigned long  antiSpeedDownCnt;
    volatile unsigned short antiThetaGoalCnt;
    volatile unsigned char  flowStartFlag;
    volatile unsigned char  antiStartFlag;
    volatile unsigned char  detectEnable;
    volatile unsigned char  detectStatus;
    volatile unsigned char  staticDetDis;
    volatile unsigned char  antiIntialRun;
    volatile float         pllKp;
    volatile float         pllKi;
    volatile float         pllUpperLimit;
    volatile float         wePllOutLpfWc;
    volatile unsigned short timeMaxDetect;
    volatile unsigned char  cycleMaxDetect;
    volatile float         idqLimitDetect;
    volatile float         weMinWindEnable;
    volatile float         weMinWindEnableCoef;
    volatile float         iqMaxSpeedDown;
    volatile float         iqStepSpeedDown;
    volatile float         weMaxAntiEnable;
    volatile float         thetaEstGoalAntiWind;
    volatile float         antiIntialRunPosTime;
    volatile float         antiIntialRunPosTimeGain;
} WindDetectHandle;

/* --- angle-error calculation, 8 bytes ----------------------------------- */
typedef struct {
    float           ErrLimit;
    MotorParHandle *pMtrPar;
} ThetaDeltHandle;

/* --- current reference / flux weakening, 48 bytes ----------------------- */
typedef struct {
    float           idFilted;
    float           Id_max;
    float           idMaxCoef;
    float           Iq_max;
    float           iqMaxValue;
    float           idFilterCoef;
    float           fluxWeakFc;
    float           fluxWeakWc;
    float           usLimit;
    float           usLowerLimit;
    float           usUpperLimit;
    MotorParHandle *pMtrPar;
} CurRefCalcHandle;

/* --- fault handling, 84 bytes ------------------------------------------- */
typedef struct {
    volatile unsigned char  offsetErrCheckSta;
    volatile unsigned char  offsetErrCheckCnt;
    volatile unsigned short overCurCheckCnt;
    volatile unsigned char  lossSynCheckEna;
    volatile unsigned short lossSynCheckCnt;
    volatile unsigned char  rotorLockCheckEna;
    volatile unsigned char  rotorLockKHCheckEna;
    volatile unsigned short rotorLockCheckEnaCnt;
    volatile unsigned short rotorLockCheckCnt;
    volatile unsigned short rotorLockKHCheckCnt;
    volatile unsigned short speedEstLowCheckCnt;
    volatile unsigned short speedEstErrCheckCnt;
    volatile unsigned short lossPhaseACheckCnt;
    volatile unsigned short lossPhaseBCheckCnt;
    volatile unsigned short lossPhaseCCheckCnt;
    volatile unsigned short overLoadCheckCnt;
    volatile unsigned short rotorLockCheckEnaCntMax;
    volatile float          overCurLimitValue;
    volatile unsigned short overCurCheckCntMax;
    volatile float          lossSynLimitValue;
    volatile unsigned short lossSynCheckCntMax;
    volatile float          rotorLockLimitValue;
    volatile float          rotorLockKHLimitValue;
    volatile float          speedEstLowLimitValue;
    volatile unsigned short speedEstLowCheckCntMax;
    volatile float          speedEstErrLimitValue;
    volatile unsigned short speedEstErrCheckCntMax;
    volatile float          lossPhaseLimitValue;
    volatile unsigned short lossPhaseCheckCntMax;
    volatile float          overLoadLimitValue;
} FaultDealHandle;

/* --- EEPROM parameter block (raw bytes, 152 bytes) ---------------------- */
typedef struct {
    unsigned char FAN_reserve[12];
    unsigned char FAN_firms[10];
    unsigned char FAN_comType[20];
    unsigned char FAN_null[10];
    unsigned char FAN_versionH;
    unsigned char FAN_versionL;
    unsigned char FAN_Pol;
    unsigned char FAN_Res_H, FAN_Res_L;
    unsigned char FAN_Ld_H,  FAN_Ld_L;
    unsigned char FAN_Lq_H,  FAN_Lq_L;
    unsigned char FAN_Ke_H,  FAN_Ke_L;
    unsigned char FAN_Kj_COE;
    unsigned char FAN_Kj_BR_H, FAN_Kj_BR_L;
    unsigned char FAN_Kj_BW_H, FAN_Kj_BW_L;
    unsigned char FAN_MaxSpd_H, FAN_MaxSpd_L;
    unsigned char FAN_MinSpd_H, FAN_MinSpd_L;
    unsigned char FAN_ipmShunt_H, FAN_ipmShunt_L;
    unsigned char FAN_ipmSampleGain_H, FAN_ipmSampleGain_L;
    unsigned char FAN_StartCur;
    unsigned char FAN_LTime;
    unsigned char FAN_SyncSpd_H, FAN_SyncSpd_L;
    unsigned char FAN_SyncTime;
    unsigned char FAN_AsrIntGain;
    unsigned char FAN_ResstartWait;
    unsigned char FAN_RestartCount;
    unsigned char FAN_StartUpFailDetTime;
    unsigned char FAN_IPMOverCur;
    unsigned char FAN_IPMOverCurProtect;
    unsigned char FAN_IPMOverCurStopTirp;
    unsigned char FAN_QAxisCur;
    unsigned char FAN_IPMOTP;
    unsigned char FAN_IPMOTPRec;
    unsigned char FAN_LostPhaseCur;
    unsigned char FAN_V1ByEdHigh_H, FAN_V1ByEdHigh_L;
    unsigned char FAN_V1ByEdLow_H,  FAN_V1ByEdLow_L;
    unsigned char FAN_ACRFb;
    unsigned char FAN_IdqFilterFb_H, FAN_IdqFilterFb_L;
    unsigned char FAN_IdqfilterChangeTime;
    unsigned char FAN_PLLFb;
    unsigned char FAN_PLLFbn;
    unsigned char FAN_RotorLockedKhLimit;
    unsigned char FAN_StartRealCurCofe;
    unsigned char FAN_ASRFb;
    unsigned char FAN_ASRFbn;
    unsigned char FAN_FWFb;
    unsigned char FAN_FWIdCurMul;
    unsigned char FAN_FWIdLpfTime;
    unsigned char FAN_FreeRunFWAsrIntGain;
    unsigned char FAN_FreeRunTimes_H, FAN_FreeRunTimes_L;
    unsigned char FAN_FreeRunDirectTimes;
    unsigned char FAN_FreeRunIqStep_H, FAN_FreeRunIqStep_L;
    unsigned char FAN_FreeRunIqMax;
    unsigned char FAN_FreeRunWrMin;
    unsigned char FAN_FreeRunTheatChange_H, FAN_FreeRunTheatChange_L;
    unsigned char FAN_LowSpeedSSSpeed_H, FAN_LowSpeedSSSpeed_L;
    unsigned char FAN_LowSpeedSAcceRate;
    unsigned char FAN_LowSpeedSCur;
    unsigned char FAN_HighSpeedSSSpeed_H, FAN_HighSpeedSSSpeed_L;
    unsigned char FAN_HighSpeedSAcceRate;
    unsigned char FAN_HighSpeedSCur;
    unsigned char FAN_NormalRunAcceRate;
    unsigned char FAN_OverLoadAcceRate;
    unsigned char FAN_ACRStartingFb;
    unsigned char FAN_AntiWindIqAdded;
    unsigned char FAN_AntiWindIdMaxGain;
    unsigned char FAN_AntiWindCurIncTime;
    unsigned char FAN_AntiWindCurlimit;
    unsigned char FAN_AntiWindWrLpfFreq;
    unsigned char FAN_FollStartCurIncGain;
    unsigned char FAN_CurAdMinPulse_H, FAN_CurAdMinPulse_L;
    unsigned char FAN_FolStaCurIncTimeGain;
    unsigned char FAN_LossSynThetaErrLimit;
    unsigned char FAN_RotLockThetaErrLimit;
    unsigned char FAN_IdleStateJudgeSpdCofe;
    unsigned char FAN_RotLockDetDelayTime;
    unsigned char FAN_FreeRunPllKp_H, FAN_FreeRunPllKp_L;
    unsigned char FAN_FreeRunPllKi_H, FAN_FreeRunPllKi_L;
    unsigned char FAN_FolWindStartCurIqCoef;
    unsigned char FAN_FolWindStartCurSetCoef;
    unsigned char FAN_EdFilterFb_H, FAN_EdFilterFb_L;
    unsigned char FAN_cheack;
} FanE2DataHandle;

void   Spd_Ctrl_Init(SpdCtrlHandle *pSpdCtrl);
float  Spd_Ctrl_Exec(SpdCtrlHandle *pSpdCtrl, float spdRefIn, float spdSetIn, float curRmsIn);
void   Start_Up_Init(StartUpHandle *pStup);
void   Start_Up_Run(StartUpHandle *pStup);
void   Wind_Detect_Init(WindDetectHandle *pWind);
void   Wind_Detect_Run(WindDetectHandle *pWind);
float  Theta_Delt_Calc(ThetaDeltHandle *pErr, const AxisDq *udq, const AxisDq *idq, float we);
float  Curr_Ref_Calc(CurRefCalcHandle *pCalc, float torqeIn, float thetaErrIn);
void   Curr_Ref_Init(CurRefCalcHandle *pCalc);

#endif /* _FAN_SUB_CTRL_H_ */
