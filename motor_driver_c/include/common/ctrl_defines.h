/**********************************************************************************
* File Name   : ctrl_defines.h      
* Create Date : 2024.1.18       
* Description :  
***********************************************************************************/
#ifndef _CTRL_DEFINES_H_
#define _CTRL_DEFINES_H_

#include "sys_defines.h"

#define OFF							            (0U) // disable
#define ON							            (1U) // enable

// observer calculation way
#define SIN							            (0U) // delta theta calc method 1
#define ATAN1							        (1U) // delta theta calc method 2
#define ATAN2							        (2U) // delta theta calc method 3
#define ANGLE_CALC_WAY						    ATAN2

#define ACCDEC_RATIO_CHANGE					    (OFF) // in the command near,accelerated speed switch disable
#define LDQ_CALC_UPDATA						    (ON)

// phase current 
#define MTR_CURRENT_RATIO				        (0.63662f)		 

// Eprom section
#define EPROM_PARAM_CNT					        (223)  

#define FAN_EPROM_PARAM_CNT				        (152)	

// Module process period
#define COMP_ACCDEC_PERIOD				        (0.001f)		//accelerated and decelerated run period(s)
#define COMP_PREHEAT_PERIOD				        (0.001f)		//preheating run period(s)

//6.25KHz
#define PFC_PAM_RUN_PERIOD				        (0.00032f)
#define MTR_ACR_RUN_PERIOD				        (0.00016f)
#define MTR_PWM_PERIOD_HALF				        (0.00008f)
#define MTR_ASR_RUN_PERIOD				        (0.00032f)		//asr module run period(s)
#define MTR_FW_RUN_PERIOD				        (0.00032f)

#define MTR_MOOR_POLE_PAIR                      (3)//(4)
#define MTR_HIGH_SPD_DEC_OMEGA_MARGIN           (MTR_MOOR_POLE_PAIR*10.0f* 2.0f * 3.1415926f) //10Hz margin 

#define MTR_CHANGE_TO_MECH_SPEED                ((float)(1.0f/(MTR_MOOR_POLE_PAIR * 2.0f * 3.1415926f)))

#define MTR_ACR_INT_LIMIT                       (80.0f) 

#define CP_CURRENT_ROTATE_ANGLE				    (90.0f)			//motor rotor location after q axis current change angle

/*======================Observer Module===================*/
#if	(ANGLE_CALC_WAY == SIN)					    //sin 
	#define CP_DELTA_THETA_MAX				    (0.99483)
	#define CP_DELTA_THETA_MIN				    (-0.99483)
#elif (ANGLE_CALC_WAY == ATAN1)				    //atan
	#define CP_DELTA_THETA_MAX				    (1.39626f)
	#define CP_DELTA_THETA_MIN				    (-1.39626f)
#elif (ANGLE_CALC_WAY == ATAN2)				    //atan2
	#define CP_DELTA_THETA_INPUT_MAX		    (6.0f)
	#define CP_DELTA_THETA_INPUT_CER		    (4.0f)
	#define CP_DELTA_THETA_INPUT_LOW		    (1.8f)
	#define CP_DELTA_THETA_SETL_0			    (0.0f)
	#define CP_DELTA_THETA_SETL_1			    (1.029f)
	#define CP_DELTA_THETA_SETL_2			    (-0.244f)
	#define CP_DELTA_THETA_SETM_0			    (0.6072f)
	#define CP_DELTA_THETA_SETM_1			    (0.3219f)
	#define CP_DELTA_THETA_SETM_2			    (-0.0358f)
	#define CP_DELTA_THETA_SETH_0			    (0.9857f)
	#define CP_DELTA_THETA_SETH_1			    (0.1157f)
	#define CP_DELTA_THETA_SETH_2			    (-0.00764f)
#endif

/*============current and voltage filter gain==============*/
//#define MTR_ED_LPF_GAIN						    (0.014137f)		//ed voltage lpf gain(fb = 9Hz),100ms
#define MTR_ED_LPF_GAIN						    (0.028274f)		//ed voltage lpf gain(fb = 9Hz),100ms
#define MTR_ED_1MS_GAIN						    (0.5f)			//ed voltage 1ms filter gain
#define MTR_ED_2MS_GAIN						    (0.25f)			//ed voltage 2ms filter gain
#define MTR_ED_100MS_GAIN					    (0.005f)		//ed voltage 100ms filter gain

/*======================Lpf filter===================*/
#define MCU_AD_CONVER_REF_VOL				    (3.3f) 
#define MCU_AD_CONVER_ACCURACY				    (4096.f)

#define MTR_ED_VOL_RATIO                        (0.1144043f)     //3.3*1420/(4096*10)=0.1144043

#define PFC_CUR_LPF_GAIN_MAX				    (0.7f)//(1.0f)			//don't filter
#define PFC_CUR_LPF_GAIN_MIN				    (0.5f)		//pfc current 250us filter
#define PFC_AD_TRIG_OFFSET_MAX				    (0.5f)			//pfc current detect ad trigger offset
#define PFC_AD_TRIG_OFFSET_MIN				    (0.2f)	
#define PFC_CUR_MEAN1_LPF_TIME				    (0.001f)		//pfc current Is_mean1 default filter time(s)
#define PFC_CUR_MEAN2_LPF_TIME				    (0.1f)			//pfc current Is mean2 default filter time(s)
#define PFC_LPF_50MS_IS_GAIN				    (0.00125f)		//pfc current Is 50ms filter gain
#define MTR_LPF_50MS_IM_GAIN				    (0.005f)		//motor Im current 50ms filter gain

#define PFC_START_CUR_LIMIT                     (0.1f)//(0.2f)                  //pfc starting iac limit
#define PFC_CUR_LPF_GAIN_CHANGE_LIMIT           (3.0f)//2023.04.13
#define PFC_CUR_LPF_GAIN_CHANGE_STEP            (0.0125f)//2023.04.13
#define PFC_OVER_VDC_COUNT_LIMIT                (8U) //2023.05.19

/*=====================ACR Module====================*/
#define CP_DQ_LPF_GAIN						    (0.0001f)		//d and q axis current filter gain(1ms/1s)
#define CP_V1_LPF_GAIN						    (0.7f)			//vector voltage filter gain(0.357ms)

#define CP_ACR_GAIN_MUL						    (1.0f)			//acr control loop gain coefficient

/*======================accele and decele================*/
#define CP_ACCDEC_RATE_MIN					    (0.1f)			//accdec min omega
#define CP_ACCDEC_RATE_DOWN					    (0.6f)			//accdec down omega
#define CP_PLLASR_GAIN_CSPD					    (15.0f)       //(1.0f) //pll and asr from high to low speed change 由1.0f改成15.0f解决10Hz停机

/*===================== G  torque ====================*/
#define CP_GTORQUE_LPF_K_MUL                    (0.5f) 

/*=====================Beat Supress====================*/
#define CP_ZERO_CROSS_TS								(0.01111f)		//zero cross signal detect period
//#define CP_FREQ_LOW_LIMIT								(90.0f)			//power freq lowlimit(100Hz - 100Hz*10%)
#define CP_DQ_INTEG_FB									(0.6f)			//beatless dq axis integral bandwidth
#define CP_FS_FREQ_FB									(1.8f)			//beatless phase PI bandwidth
#define CP_FS_FREQ_FBN									(2.0f)			//beatless phase PI bandwidth coefficient
#define CP_FCROSS_FREQ									(1500.0f)			
#define CP_ZC_WIDTH_MIN									(36)
#define CP_ED_FREQ_LIMIT								(25.0f)			//ed freq dectection limit(Hz)
#define CP_ED_FREQ_REF									(110.0f)		//ed freq refence(Hz)
#define CP_FLL_LIMIT									(8.0f)			//beatless contrl FLL integral control limit

/*====================motor run mode======================*/
#define MTR_NOR_RUN_MODE								(0x00)			//motor normal run mode
#define MTR_NOR_STOP_MODE								(0x01)			//motor normal stop mode
#define MTR_PREHEAT_MODE								(0x02)			//motor preheating mode
#define MTR_PROTECT_MODE								(0x03)			//motor fault protect mode

/*=====================motor preheat=====================*/
#define MTR_CHANGE_ANGLE								(1.0471975f)	//preheating current phase change angle(rad)
#define MTR_START_ANGLE1								(5.7595865f)	//preheating two phase mode startup angle(rad)
#define MTR_POWER_UP_TIME								(1.0f)			//preheating power up time(s)
#define MTR_START_ANGLE2								(0.0f)			//preheating three phase mode startup angle(rad)

#define MTR_TWO_PHASE_MODE								(0x00)			//preheating two phase mode
#define MTR_THREE_PHASE_MODE							(0x01)			//preheating three phase mode

/*=======================pfc run mode=====================*/

#define PFC_FORCE_ON_CUR							    (1.0f)		//pfc force open current
//#define PFC_DUTY_CHANGE_COUNT_LIMIT						(1000U)//(360U)  //2023.04.06

#define PFC_AUTO_RUN_MODE								(0x00)		// pfc auto on/off mode
#define PFC_FORCE_OPEN_MODE								(0x01)		// pfc force on mode
#define PFC_FORCE_CLOSE_MODE							(0x02)		// pfc force off mode
#define PFC_BOOST_RATIO_LIMIT							(3.0f)		// pfc control step up ratio up limit
#define PFC_BOOST_RATIO_LPF_FB							(9)			// pfc control step up ratio lpf bandwidht(Hz)

#define PFC_SURGE_POE_FAN_PWM_FREQ                      (16.0f)     //fan motor pwm freq kHz 2022.12.08

/*====================motor protect section=================*/
//#define MTR_SHUNT_ERR_VOL_COEF						(2.4f)		//shunt error decision voltage(1.6 * 1.5*R)
#define MTR_VOL_ERR_OFFSET								(10.0f)		//over voltage or under voltage recover offset
#define MTR_SPEED_ERR_TIME								(5)			//motor run speed < min speed continue time(s)
#define MTR_OL_SPD_TIME									(10)		//motor over load down speed keep time(s)
#define MTR_OL_CONTINUE_TIME							(30)		//motor over load detect continue time(s)
#define MTR_OL_ADDUP_TIME								(180)		//motor over load detect add up time(s)
#define MTR_OL_TOTAL_TIME								(600)		//motor over load detect total time(600)

#define MTR_PHASE_ERR_TIME2								(1563)		//calc motor lost phase time2 500ms(ms) 2022.08.17 change
#define MTR_PHASE_ERR_TIME3								(6250)		//calc motor lost phase time2 2000ms(ms) 2022.08.17change

#define MTR_PHASE_CHECK_START_TIME						(10000)		//motor lost phase check start time

//#define MTR_VOL_FLUCTUATING_PROTECT_MARGIN              (10.0f)         //AC voltage fluctuating detecting margin
#define MTR_VOL_FLUCTUATING_PROTECT_MARGIN              (8.0f)         //2023.05.19

#define MTR_VOL_FLUCTUATING_PROTECT_LEVEL               (410.0f)        //AC voltage protecting level when fluctuating
#define MTR_VOLT_FLUCT_ED_MARGIN                        (20.0f) 	//2021.03.18
 
#define MTR_FAULT_CODE_RELSE_DELAY                      (20000U)        //2021.08.05

/***IPM shunt sample circuit section***/

#define MTR_SHUNT_ERR_AD_L								(1228)		//ipm sample circuit fault detect ad low limit  1.5V 2022.05.11
#define MTR_SHUNT_ERR_AD_H								(2868)		//ipm sample circuit fault detect ad high limie 3.5v

// 理想0.105V 上偏差0.111V  下偏差0.1V
#define MTR_PSHUNT_ERR_AD_L							    (62)		//0.1V low limit  2022.05.11
#define MTR_PSHUNT_ERR_AD_H								(738)		//0.9V hihg limit

#define MTR_LOST_STEP_COUNT								(3)			//motor continuous lost step count
#define MTR_SHUNT_AD_COLLECT_CNT						(512)		//calc shunt refence ad collect count

#define MTR_POWER_FEEDBACK_LOSS_COEF                    (2.35619449f)//(1.11f)        //2021.07.27

#define MTR_PREHEAT_ENABLE_DELAY                        (30000U)  //2021.08.05 

/*====================system fault code=================*/
#define MTR_ZERO_SPEED									(0x00)		//motor speed is zero
#define MTR_HD_OVER_CUR									(0x04)		//hardware over current(IPM)
#define MTR_OVER_CUR									(0x08)		//software over current(IPM)

#define MTR_IPM_TEMP_ERROR                              (0x0C)          //heatsink over temperature 2020.11.19

#define MTR_OVER_LOAD									(0x10)		//over load(IPM)
#define MTR_UNDER_VOL									(0x14)		//under voltage(DC Bus)
#define MTR_OVER_VOL									(0x18)		//over voltage(DC Bus)

#define MTR_SERIAL_COM_ERROR                            (0x1C)          //serial communication abnormal detection

#define MTR_SHUNT_ERROR									(0x20)		//sample ciruit error(Motor)
#define MTR_POWER_FAIL									(0x24)		//power error

#define MTR_SPD_ERROR									(0x28)		//motor speed error 2020.11.19 New Version Reserved

#define MTR_CTRL_POWER_ERROR			        		(0x2C)		//control board power abnormal

#define EE_COMPRE_READ_ERROR                            (0x30)          //2020.12.04
#define EE_FAN_READ_ERROR                               (0x34)          //2020.12.04

#define MTR_LOST_STEP									(0x38)		//lost step

//#define MTR_IPM_TEMP_ERROR							(0x40)		//over temperature(IPM)
#define MTR_TEMP_SENSOR_ERROR							(0x40)		// temperature sensors error

#define PFC_OVER_CUR					(0x44)		//software over current(PFC)
#define PFC_SHUNT_ERROR					(0x48)		//sample ciruit error(PFC)
#define PFC_HD_OVER_CUR					(0x4c)		//hardware over current(PFC)

//2020.11.19 for comm to mother board
#define FAN_ZERO_SPEED					(0x00)		//motor speed is zero
#define FAN_OVER_VOLTAGE				(0x01)		//hardware over current(IPM)
#define FAN_UNDER_VOLTAGE				(0x02)		//software over current(IPM)
#define FAN_LOST_PHASE_OR_LOCKED        (0x03)
#define FAN_OVER_CUR					(0x04)		//sample ciruit error(Motor)
#define FAN_HD_OVER_CUR 				(0x06)		//motor speed error
#define FAN_SHUNT_ERROR					(0x06)		//shunt sample cuicit failure
#define FAN_LOST_STEP 				    (0x07)		//lost step

#define FAN_IPM_OVER_TEMP               (0x08)          //over temperature(IPM)
#define FAN_IPM_OVER_LOAD               (0x09)          //over load
#define FAN_START_UP_FAIL               (0x40)          //start up failer

/*===================motor error code=====================*/
#define MTR_ERROR_NULL					(0x00)		//normal
#define MTR_IPM_FO					    (0x01)		//fault signal(FO)
#define MTR_HD_OVERCUR					(0x02)		//hardware over current(IPM)
#define MTR_SW_OVERCUR					(0x03)		//software over current(IPM)
#define MTR_INTSHUNT_ERROR				(0x04)		//sample ciruit error(Motor)
#define PFC_HD_OVERCUR					(0x05)		//hardware over current(PFC)
#define PFC_SW_OVERCUR					(0x06)		//software over current(PFC)
#define PFC_INTSHUNT_ERROR				(0x07)		//sample ciruit error(PFC)
#define MTR_OVERVOL					    (0x08)		//over voltage(DC Bus)
#define MTR_UNDERVOL					(0x09)		//under voltage(DC Bus)
#define MTR_IPM_OVERTEMP				(0x0A)		//over temperature(IPM)
#define MTR_LOST_PHASE					(0x0B)		//lost pahse(Motor)
#define MTR_INTLOST_STEP				(0x0C)		//lost step(Motor)
#define MTR_STARTUP_FAIL				(0x0D)		//startup fail(Motor)
#define MTR_POWER_ERROR					(0x0E)		//power error
#define MTR_SPEED_ERROR					(0x0F)		//speed error
#define MTR_INV_OLP					    (0x10)		//over load(Motor)
#define PFC_COV_OLP					    (0x11)		//over load(PFC)
#define MTR_OC_ERROR					(0x12)          //HD over current fault before COMP starting 

//2020.04 
#define FAN_IPM_FO					    (0x13)		//motor speed is zero
#define FAN_HD_OVERCUR					(0x14)		//hardware over current(IPM)
#define FAN_SW_OVERCUR					(0x15)		//software over current(IPM)
#define FAN_INTSHUNT_ERROR				(0x16)		//sample ciruit error(Motor)
#define FAN_SPEED_ERROR					(0x18)		//motor speed error
#define FAN_INTLOST_STEP				(0x19)		//lost step
#define FAN_IPM_OVERTEMP				(0x1A)		//over temperature(IPM)
#define FAN_LOST_PHASE					(0x1B)		//lost pahse(Motor)
#define FAN_STARTUP_FAIL				(0x1C)		//startup fail(Motor)
#define FAN_OC_ERROR					(0x1D)

/*======================motor status code=================*/
#define MTR_PAM_CONST_SPD				(0x01)		// pam const speed run state
#define MTR_NORMAL_ACCEL				(0x09)		// noraml accelerated speed	state
#define MTR_NORMAL_DECCEL				(0x0D)		// normal decelerated speed	state
#define MTR_OLA_CONST_SPD				(0x11)		// over load const speed	state
#define MTR_OLA_ACCEL					(0x19)		// over load accelerated speed state
#define MTR_OLA_DECCEL					(0x1D)		// over load decelerated speed state
#define MTR_CONST_SPD					(0x25)		// const speed run state
#define MTR_PRERUN_MODE					(0x29)		// preheating run state

/*======================for fan motor control=================*/
#define DCFAN_DRIVER_TYPE               (0x00)      // fan motro drive type 2023.01.03  no fan motor drive at present 
                                                    // 1:outer control board 0: intigrated control baord
#endif /* INC_MTR_CONTROL_PARAM_H_ */
