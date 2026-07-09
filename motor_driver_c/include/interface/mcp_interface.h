/***************************************************************************** 
 * file name:   mcp_interface.h
 * copyright:   
 * author:      Motor Driver Team. 
 * description: 
 *****************************************************************************/
#ifndef __MCP_INTERFACE_H__
#define __MCP_INTERFACE_H__

#include "my_typedefs.h"

extern unsigned char fanEpromDataReady;
extern unsigned char cmpEpromDataReady;

extern void PfcCtrl_PowerOn_Init(void);
extern void CmpCtrl_PowerOn_Init(void);
extern void FanCtrl_PowerOn_Init(void);
extern void MtrCtrl_E2Data_Init(void);
extern void CmpCtrl_E2Data_Read(void);
extern void FanCtrl_E2Data_Read(void);
extern void PfcCtrl_MainLoop_Task(void);
extern void FanCtrl_MainLoop_Task(void);

/////////////////////////////////////////////////////////////////////////////////
// pfc related
/////////////////////////////////////////////////////////////////////////////////
/**
 * @functionName: PfcCtrl_RunMode_Set
 * @description: pfc function on/off setting 
 * @Param: pfc_onoff_cmd_8s => setting pfc control select
 *         	pfc_onoff_cmd=1: Enable pfc function
 *         	pfc_onoff_cmd=2: Disable pfc function
 *         other: Control according to EEPROM Settings
 * @return: true => setting successfuly
 *          false => setting unsuccessfuly
 */
bool_t PfcCtrl_RunMode_Set(char runModeVal);

/**
 * @functionName: PfcCtrl_UdcFbk_Get
 * @description: get dc bus voltage
 * @Param: udcFbkV => dc bus voltage(unit:1V)
 * @return: true => get successfully
 *          false => get unsuccessfully
 */
bool_t PfcCtrl_UdcFbk_Get(long *udcFbkV);

/**
 * @functionName: PfcCtrl_CurrRms_Get
 * @description: get conversion side average current
 * @Param: curRms => conversion side average current(unit:0.2A)
 * @return: true => get successfully
 *          false => get unsuccessfully
 */
bool_t PfcCtrl_CurrRms_Get(long *curRms);

/////////////////////////////////////////////////////////////////////////////////
// compressor related
/////////////////////////////////////////////////////////////////////////////////
/**
 * @fileName: CmpCtrl_Speed_Set
 * @description: compressor speed setting
 * @Param: spdCmd01Hz => compressor command speed(unit:0.1rps)
 * @return: true => setting successfully
 *          false => setting unsuccessfully
 */
bool_t CmpCtrl_Speed_Set(short spdCmd01Hz);

/**
 * @fileName: CmpCtrl_Accel_Set
 * @description: compressor accelerated setting
 * @Param: accCmd01HzPs => compressor accelerated setting(unit:0.1rps)
 * @return: true => setting successfully
 *          false => setting successfully
 */
bool_t CmpCtrl_Accel_Set(short accCmd01HzPs);

/**
 * @functionName: CmpCtrl_PreHeatCmd_Set
 * @description: preheat power setting
 * @Param: powerCmdW => preheat power setting(unit:1W)
 * @return: true => setting successfully
 *          false => setting unsuccessfully
 */
bool_t CmpCtrl_PreHeatCmd_Set(short powerCmdW);

/**
 * @functionName: CmpCtrl_SpeedRef_Get
 * @description: get compressor rotor speed
 * @Param: speedRefRps => get rotor speed(0.1rps)
 * @return: true => get successfully
 *          false => get unsuccessfully
 */
bool_t CmpCtrl_SpeedRef_Get(long *speedRefRps);


/**
 * @functionName: CmpCtrl_PowerOut_Get
 * @description: get total power value
 * @Param: power_w => get board power(unit:1W)
 * @return: true => get successfully
 *          false => get unsuccessfully
 */
bool_t CmpCtrl_PowerOut_Get(long *power_w);

/**
 * @functionName: CmpCtrl_WindingCur_Get
 * @description: get compressors winding current(rms)
 * @Param: winding_cur => winding current(unit:0.2A)
 * @return: true => get successfully
 *          false => get unsuccessfully
 */
bool_t CmpCtrl_WindingCur_Get(long *winding_cur);


/**
 * @functionName: CmpCtrl_RunState_Get
 * @description: compressors control state get
 * @Param: runStateRet => compressor control state
 *      No      Code    Status
 *      1       H'01    Constant speed (digital PAM operation)
 *      2       H'09    Normal acceleration
 *      3       H'0D    Normal deceleration
 *      4       H'11    Constant speed state after over-load
 *      5       H'19    Acceleration state after over-load
 *      6       H'1D    Deceleration state after over-load
 *      7       H'25    Constant speed (digital PAM stop)
 *      8       H'29    Pre-heating status
 * @return: true => get successfully
 *          false => get unsuccessfully
 */
bool_t CmpCtrl_RunState_Get(long *runStateRet);

/**
 * @functionName: CmpCtrl_FaultCode_Get
 * @description: compressor control fault code get
 * @Param:  faultCodeRet => compressor control fault code
 * 		No     	Code	Content
 * 		1		H'00	compressors speed setting is zero(normal stop)
 * 		2		H'04	Compressors hardware momentary over-current			
 * 		3		H'08	Compressors software momentary over-current(Reserved)
 * 		4		H'0C	The heat sink temperature is abnormal
 * 		5		H'10	Compressors over-load proect
 * 		6		H'14	Dc bus under voltage
 * 		7		H'18	Dc bus over voltage
 * 		8		H'1C	Serial communication abnormal(unused)
 * 		9		H'20	Compressor current detection circuit abnormality
 * 		10		H'24	Momentary power failure
 * 		11		H'28	Motor run speed error
 * 		12		H'2C	Control board power supply abnormality
 * 		13		H'30	Reserved
 * 		14		H'34	Compressors loss of phase
 * 		15		H'38	Temperature sensor abnormality
 * 		16		H'40	Compressors loss of synchronism detection
 * 		17		H'44	Converter side software momentary over-current
 * 		18		H'48	Converter side current detection circuit abnormality
 * 		19		H'4c	Converter side hardware momentary over-current
 * 		20		H'50	Reserved
 * 		21		H'51	Chip error
 * @return: true => get successfully
 *          false => get unsuccessfully
 */
bool_t CmpCtrl_FaultCode_Get(long *faultCodeRet);

/**
 * @functionName: CmpCtrl_IPMTmpADValue_Get
 * @description: get IPM temperature out ad value
 * @Param: adValRet => IPM temperature out ad value
 * @return: true => get successfully
 *          false => get unsuccessfully
 */
bool_t CmpCtrl_IPMTmpADValue_Get(unsigned short *adValRet);

/**
 * @functionName: FanCtrl_RunDir_Set
 * @description: fan motor run direction set
 * @Param: runDirCmd => rotor run direction
 * @return: TRUE => setting successfully
 * 			FALSE => setting unsuccessfully 
 */
bool_t FanCtrl_RunDir_Set(char runDirCmd);

/**
 * @functionName: FanCtrl_Speed_Set
 * @description: dc fan speed setting
 * @Param: spdCmd01Hz => dc fan command speed(unit:0.1rps)
 * @return: TRUE => setting successfully
 *          FALSE => setting unsuccessfully
 */
bool_t FanCtrl_Speed_Set(short spdCmd01Hz);

/**
 * @functionName: FanCtrl_Accel_Set
 * @description: fan motor accelerated speed set
 * @Param: accCmd01HzPs => accelerated speed value(unit:0.1rps)
 * @return: TRUE => setting successfully
 * 			FALSE => setting unsuccessfully
 */
bool_t FanCtrl_Accel_Set(short accCmd01HzPs);

/**
 * @functionName: FanCtrl_SpeedFbk_Get
 * @description: get fan motor rotor speed
 * @Param: spdRet01Hz => get rotor speed pointer(unit:0.1rps)
 * @return: TRUE => get successfully
 *          FALSE => get unsuccessfully
 */
bool_t FanCtrl_SpeedFbk_Get(short *spdRet01Hz);

/**
 * @functionName: FanCtrl_CurrRms_Get
 * @description: fan motor phase winding current get
 * @Param: currRet0p02A => get phase winding current(unit:0.02A)
 * @return: TRUE => get successfully
 * 			FALSE => get unsuccessfully
 */
bool_t FanCtrl_CurrRms_Get(long *currRet0p02A);

/**
 * @functionName: FanCtrl_PowerOut_Get
 * @description: fan motor run power get
 * @Param: powerRetW => get fan motor power(unit:1W)
 * @return: TRUE => get successfully
 * 			FALSE => get successfully
 */
bool_t FanCtrl_PowerOut_Get(long *powerRetW);

/**
 * @functionName: FanCtrl_StatusInfo_Get
 * @description: fan motor run status get
 * @Param: statusRet => fan motor status
 *		No		Code	Content
 *		1		H'00	Fan inactive
 *		2		H'01	Fan positive run
 *		3		H'02	Fan negative run
 * @return: TRUE => get successfully
 * 			FALSE => get unsuccessfully
 */
bool_t FanCtrl_StatusInfo_Get(unsigned short *statusRet);

/**
 * @functionName: FanCtrl_FaultCode_Get
 * @description: fan motor control fault code get
 * @Param: faultCodeRet => fan motor control fault code
 * 		No		Code	Contect
 * 		1		H'00	Fan speed setting is zero(normal stop)
 * 		2		H'01	Fan over voltage 
 *		3		H'02	Fan under voltage
 *		4		H'03	Fan loss of phase 
 *		5		H'04	Fan software momentary over-current 
 *		6		H'05	Fan hardware momentary over-current
 * 		3		H'06	Fan current detection circuit abnormality
 * 		5		H'07	Fan loss of synchronism
 * 		6		H'08	Fan startup fail
 * 		7		H'09	Fan over-load 
 * @return: TRUE => get successfully
 *          FALSE => get unsuccessfully
 */
bool_t FanCtrl_FaultCode_Get(unsigned short *faultCodeRet);

/**
 * @functionName: FanCtrl_IPMTmpADValue_Get
 * @description: fan motor IPM temperature AD value get
 * @Param: adValRet => IPM temperature AD value
 * @return: TRUE => get successfully
 * 			FALSE => get unsuccessfully
 */
bool_t FanCtrl_IPMTmpADValue_Get(unsigned short *adValRet);

/**
 * @functionName: MtrCtrl_AmbientADValue_Get
 * @description: get ambient temperature ad value
 * @Param: adValRet => ambient temperature ad value(10bit AD)
 * @return: true => get successfully
 *          false => get unsuccessfully
 */
bool_t MtrCtrl_AmbientADValue_Get(unsigned short *adValRet);

/**
 * @functionName: MtrCtrl_PipeADValue_Get
 * @description: get pipe temperature ad value
 * @Param: adValRet => pipe temperature ad value(10bit AD)
 * @return: true => get successfully
 *          false => get unsuccessfully
 */
bool_t MtrCtrl_PipeADValue_Get(unsigned short *adValRet);

/**
 * @functionName: MtrCtrl_ExhaustADValue_Get
 * @description: get exhaust temperature ad value
 * @Param: adValRet => exhaust temperature ad value(10bit AD)
 * @return: true => get successfully
 *          false => get unsuccessfully
 */
bool_t MtrCtrl_ExhaustADValue_Get(unsigned short *adValRet);

#endif

//==============================================================
// End of file.
//==============================================================
