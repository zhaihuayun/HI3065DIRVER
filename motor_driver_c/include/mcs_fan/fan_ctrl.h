/*****************************************************************************
 * file name:   fan_ctrl.h
 * description: Internal fan control routines and cyclic tasks.
 *****************************************************************************/
#ifndef _FAN_CTRL_H_
#define _FAN_CTRL_H_

#include "fan_main_init.h"

/* --- cyclic tasks ------------------------------------------------------ */
void FanCtrl_PwmTime_Task(FanCtrlHandle *pCtrl);
void FanCtrl_0p32msTime_Task(FanCtrlHandle *pCtrl);
void FanCtrl_MainLoop_Task(void);

/* --- parameter loading ------------------------------------------------- */
void   FanCtrl_Param_Updata(void);
bool_t FanCtrl_E2prom_Param_Get(FanE2DataHandle *pE2Data);
void   FanCtrl_E2Data_Read(void);

/* --- fault handling ---------------------------------------------------- */
void Fault_Deal_Init(FaultDealHandle *pFltDl);
void Fault_Deal_InPwmPeriod(FaultDealHandle *pFltDl);
void Fault_Deal_In32msPeriod(FaultDealHandle *pFltDl);
void Fault_Deal_WhenReStart(FaultDealHandle *pFltDl);
void CurrOffsetErrCheck_Fan(FaultDealHandle *pFltDl, const AxisUvw *curOffset);
void OverCurrSoftwareCheck(FaultDealHandle *pFltDl, const AxisUvw *currIn);
void LossSyncErrCheck(FaultDealHandle *pFltDl, float thetaErrIn);
void rotorLockErrCheck(FaultDealHandle *pFltDl, float thetaErrIn);
void rotorLockKHErrCheck(FaultDealHandle *pFltDl, float usDutyIn);
void spdEstTooLowErrCheck(FaultDealHandle *pFltDl, float spdEstIn);
void spdEstFluctErrCheck(FaultDealHandle *pFltDl, float spdRefIn, float spdFbkIn);
void LossPhaseErrCheck(FaultDealHandle *pFltDl, const AxisUvw *currIn);
void OverLoadErrCheck(FaultDealHandle *pFltDl, float curRmsIn);

#endif /* _FAN_CTRL_H_ */
