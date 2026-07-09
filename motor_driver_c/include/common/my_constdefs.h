/**********************************************************************************
* File Name   : my_constdefs.h      
* Create Date : 2024.1.18       
* Description :  
***********************************************************************************/
#ifndef _MY_CONSTDEFS_H_
#define _MY_CONSTDEFS_H_

#define MTR_FLG				(1U)
#define MTR_CLR				(0U)
#define HIGH				(1U)
#define LOW				    (0U)

#define PREHEAT_DIS		    (0x00)
#define PREHEAT_ENA		    (0x01)

#define NORMAL_MODE			(0x00)
#define OLAD_MODE			(0x01)

//
#define PFC_CTRL_IDLE       (0x00)
#define PFC_CTRL_OFFSET     (0x01)
#define	PFC_CTRL_INACTIVE   (0x02)
#define	PFC_CTRL_ACTIVE		(0x03)

//pfc run_cmd
#define	PFC_STOP			(0x00)
#define	PFC_START			(0x01)

//run_cmd
#define	MTR_STOP			(0x00)
#define	MTR_START			(0x01)

#define MTR_CUR_NULL		(0x00)				/*don't detect current*/
#define MTR_CUR_UV			(0x01)				/*detect U,V phase current flag*/
#define MTR_CUR_UW			(0x02)				/*detect U,W phase current flag*/
#define MTR_CUR_VU			(0x03)				/*detect V,U phase current flag*/
#define MTR_CUR_VW			(0x04)				/*detect V,W phase current flag*/
#define MTR_CUR_WU			(0x05)				/*detect W,U phase current flag*/
#define MTR_CUR_WV			(0x06)				/*detect W,V phase current flag*/

//2020.05 by song
#define FAN_CUR_NULL		(0x00)				/*don't detect current*/
#define FAN_CUR_UV			(0x01)				/*detect U,V phase current flag*/
#define FAN_CUR_UW			(0x02)				/*detect U,W phase current flag*/
#define FAN_CUR_VU			(0x03)				/*detect V,U phase current flag*/
#define FAN_CUR_VW			(0x04)				/*detect V,W phase current flag*/
#define FAN_CUR_WU			(0x05)				/*detect W,U phase current flag*/
#define FAN_CUR_WV			(0x06)				/*detect W,V phase current flag*/

#define ISZERO(D)			((D < 0.000001f)&&(D > -0.000001f))

/******************Constant********************/
#define PIBY3				(1.0471975f)		//PI/3
#define PIBY2				(1.5707963f)		//PI/2
#define PI 				    (3.1415926f)		//3.14159265358979
#define PI2				    (6.2831853f)		//6.28318530717958
#define SQR2				(1.4142135f)		//sqrt(2)
#define SQR3				(1.7320508f)		//sqrt(3)
#define SQR3BY1				(0.5773502f)		//1/sqrt(3)
#define SQR3BY2				(0.8660254f)		//sqrt(3)/2
#define SQR8BYPI			(0.9003163f)		//sqrt(8)/PI
#define PIBYSQR8			(1.1107207f)		//PI/sqrt(8)
#define PI2DIV3				(2.0943951f)		//PI2/3
#define SQR2BYSQR3			(0.8164966f)		//sqrt(2)/sqrt(3)
#define	RADI2DEG			(57.2957795f)       // 1 / pi * 180


#endif /* MY_TYPE_DEFINE_H_ */