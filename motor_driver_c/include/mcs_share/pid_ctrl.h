/*****************************************************************************
 * file name:   pid_ctrl.h
 * description: Generic PI regulator with integral anti-windup (28 bytes,
 *              layout matches the original PidCtrlHandle).
 *****************************************************************************/
#ifndef _PID_CTRL_H_
#define _PID_CTRL_H_

#include "my_typedefs.h"

typedef struct {
    volatile float kp;          /* proportional gain                  */
    volatile float ki;          /* integral gain (already * Ts)       */
    volatile float upperLimit;  /* symmetric output/integral clamp    */
    volatile float error;       /* last error (ref - fbk)             */
    volatile float proption;    /* proportional term                  */
    volatile float integral;    /* integral accumulator               */
    volatile float output;      /* saturated output                   */
} PidCtrlHandle;

void  Pid_Ctrl_Init(PidCtrlHandle *pid, float kp, float ki, float limit);
void  Pid_Ctrl_Clear(PidCtrlHandle *pid);
float Pid_Ctrl_Exec(PidCtrlHandle *pid, float error);

#endif /* _PID_CTRL_H_ */
