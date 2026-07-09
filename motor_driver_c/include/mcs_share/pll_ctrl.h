/*****************************************************************************
 * file name:   pll_ctrl.h
 * description: Phase locked loop that extracts rotor speed from the angle
 *              error produced by the observer (76 bytes).
 *****************************************************************************/
#ifndef _PLL_CTRL_H_
#define _PLL_CTRL_H_

#include "my_typedefs.h"

typedef struct {
    volatile float kp;
    volatile float ki;
    volatile float proption;
    volatile float integral;
    volatile float upperLimit;
    volatile float lowerLimit;
    volatile float bandWidthFb;
    volatile float bandWidthFb_n;
    volatile float ctrlFb;
    volatile float initKp;
    volatile float initKi;
    volatile float upperLimitGain;
    volatile float lowerLimitGain;
    volatile float kiIncScl;
    volatile float kiIncCst;
    volatile float kiIncMax;
    volatile float kiIncOmengaMin;
    volatile float kpKiRedCoef;
    volatile float kpKiRedLower;
} PllCtrlHandle;

void  Pll_Ctrl_Init(PllCtrlHandle *pPll);
float Pll_Ctrl_Exec(PllCtrlHandle *pPll, float thetaErr);

#endif /* _PLL_CTRL_H_ */
