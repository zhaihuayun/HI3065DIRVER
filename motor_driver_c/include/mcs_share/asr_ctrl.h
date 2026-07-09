/*****************************************************************************
 * file name:   asr_ctrl.h
 * description: Automatic speed regulator (outer speed PI loop, 28 bytes).
 *****************************************************************************/
#ifndef _ASR_CTRL_H_
#define _ASR_CTRL_H_

#include "my_typedefs.h"

typedef struct {
    volatile float kp;
    volatile float ki;
    volatile float proption;
    volatile float integral;
    volatile float upperLimit;
    volatile float bandWidthFb;
    volatile float bandWidthFb_n;
} AsrCtrlHandle;

void  Asr_Ctrl_Init(AsrCtrlHandle *pAsr);
float Asr_Ctrl_Exec(AsrCtrlHandle *pAsr, float spdRef, float spdFbk);

#endif /* _ASR_CTRL_H_ */
