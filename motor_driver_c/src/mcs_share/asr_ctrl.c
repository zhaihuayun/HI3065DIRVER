/*****************************************************************************
 * file name:   asr_ctrl.c
 * description: Speed loop PI regulator producing a torque-current command.
 *****************************************************************************/
#include "asr_ctrl.h"

void Asr_Ctrl_Init(AsrCtrlHandle *pAsr)
{
    pAsr->proption = 0.0f;
    pAsr->integral = 0.0f;
}

float Asr_Ctrl_Exec(AsrCtrlHandle *pAsr, float spdRef, float spdFbk)
{
    float err = spdRef - spdFbk;
    float out;
    float lim = pAsr->upperLimit;

    pAsr->proption = pAsr->kp * err;
    pAsr->integral += pAsr->ki * err;
    if (pAsr->integral > lim) {
        pAsr->integral = lim;
    } else if (pAsr->integral < -lim) {
        pAsr->integral = -lim;
    }

    out = pAsr->proption + pAsr->integral;
    if (out > lim) {
        out = lim;
    } else if (out < -lim) {
        out = -lim;
    }
    return out;
}
