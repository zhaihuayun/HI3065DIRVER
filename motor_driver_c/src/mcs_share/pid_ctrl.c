/*****************************************************************************
 * file name:   pid_ctrl.c
 * description: PI regulator with symmetric integral / output clamping.
 *****************************************************************************/
#include "pid_ctrl.h"

void Pid_Ctrl_Init(PidCtrlHandle *pid, float kp, float ki, float limit)
{
    pid->kp = kp;
    pid->ki = ki;
    pid->upperLimit = limit;
    pid->error = 0.0f;
    pid->proption = 0.0f;
    pid->integral = 0.0f;
    pid->output = 0.0f;
}

void Pid_Ctrl_Clear(PidCtrlHandle *pid)
{
    pid->error = 0.0f;
    pid->proption = 0.0f;
    pid->integral = 0.0f;
    pid->output = 0.0f;
}

float Pid_Ctrl_Exec(PidCtrlHandle *pid, float error)
{
    float out;
    float lim = pid->upperLimit;

    pid->error = error;
    pid->proption = pid->kp * error;

    /* Integrate with clamping (anti-windup by limiting the accumulator). */
    pid->integral += pid->ki * error;
    if (pid->integral > lim) {
        pid->integral = lim;
    } else if (pid->integral < -lim) {
        pid->integral = -lim;
    }

    out = pid->proption + pid->integral;
    if (out > lim) {
        out = lim;
    } else if (out < -lim) {
        out = -lim;
    }
    pid->output = out;
    return out;
}
