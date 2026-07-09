/**********************************************************************************
* File Name   : sys_defines.h      
* Create Date : 2024.1.18       
* Description :  
***********************************************************************************/
#ifndef _SYS_DEFINES_H_
#define _SYS_DEFINES_H_

#define MTR_SYSTEM_CLOCK_FREQ					(200.0f)        // system clock 200MHz 

#define PFC_TIMER_FREQ							(200.0f)        //200 MHz  

#define PFC_MAX_DUTY							(0.99f)		//pfc max duty
#define PFC_MIN_DUTY							(0.01f)		//pfc min duty

/***MTU3 timer PWM output***/
#define	MTR_TIMER_FREQ							(200.0f)	//200 MHz //2022,12,26

#define	MTR_CARRIER_FREQ						(6.25f)     //(6.67f)//(4.0f)			//4  KHz

#define MTR_DEADTIME							(1.5f)		//1.5 us
#define MTR_DEADTIME_REG                        (MTR_DEADTIME * MTR_TIMER_FREQ)
#define MTR_CARRIER_REG							((MTR_TIMER_FREQ/MTR_CARRIER_FREQ/2)*1000)
#define MTR_CARRIER_REG_HALF              		((MTR_CARRIER_REG)/2)		//carrier count half
#define MTR_CALC_REG_HALF						(MTR_CARRIER_REG_HALF)      //(deadtime + carrier) / 2
#define MTR_MAX_DUTY							(1.0f)			            //max duty
#define MTR_MIN_DUTY							(0.0f)			           //min duty

#define MTR_MAX_DUTY_REG_F						((float)(MTR_CARRIER_REG-1))
#define MTR_MAX_DUTY_REG						(unsigned short)(MTR_CARRIER_REG-1)

#define MTR_MIN_DUTY_REG_F						(1.0f)          //(30.0f)
#define MTR_MIN_DUTY_REG						(1)             //(30)


#define MTR_DUTY_MAX_LIMIT						(unsigned short)(93.0f*MTR_CARRIER_REG/100) //2021.05.31
#define MTR_DUTY_MIN_LIMIT						(unsigned short)(7.0f*MTR_CARRIER_REG/100)
	
#define MTR_AD_TRIGGER_MIN_INTERVAL1			(unsigned short)(10*MTR_TIMER_FREQ) //5us  -->8-9us
#define MTR_AD_TRIGGER_MIN_INTERVAL2			(unsigned short)(6*MTR_TIMER_FREQ)  //5us  -->8-9us

#define MTR_AD_TRIGGER_OFFSET					(2*MTR_TIMER_FREQ) //2us
#define MTR_AD_TRIGGER_NOISE_TIME				(7*MTR_TIMER_FREQ) //dead time(1.5us) + noise time(5.5us) = 7us

#define MTR_MOTOR_SET_DUTY(duty)				(unsigned short)((MTR_MAX_DUTY_REG_F * duty)) //2023.02.17 for debug purpose by song

#endif