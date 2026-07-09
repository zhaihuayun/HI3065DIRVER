/*****************************************************************************
 * file name:   fan_param_data.c
 * description: Fan EEPROM parameter reading and conversion into the working
 *              floating point parameter set.
 *****************************************************************************/
#include "fan_ctrl.h"
#include "eeprom.h"
#include "e2_data_deal.h"
#include "ctrl_defines.h"
#include "user_math.h"

#define FAN_E2_BASE_ADDR   (0x0100)

static unsigned short be16(unsigned char h, unsigned char l)
{
    return (unsigned short)((h << 8) | l);
}

bool_t FanCtrl_E2prom_Param_Get(FanE2DataHandle *pE2Data)
{
    return H_EepSequRD(FAN_E2_BASE_ADDR, (unsigned char *)pE2Data, FAN_EPROM_PARAM_CNT);
}

/* Convert the raw EEPROM bytes into engineering units. */
void FanCtrl_Param_Updata(void)
{
    FanCtrlHandle  *p  = &g_fanCtrl;
    FanE2DataHandle *e = &p->fanE2Data;
    MotorParHandle *m  = &p->mtrPar;

    m->polePair = (float)e->FAN_Pol;
    m->rsOhm    = (float)be16(e->FAN_Res_H, e->FAN_Res_L) * 0.001f;
    m->ld_H     = (float)be16(e->FAN_Ld_H,  e->FAN_Ld_L)  * 0.00001f;
    m->lq_H     = (float)be16(e->FAN_Lq_H,  e->FAN_Lq_L)  * 0.00001f;
    m->fluxWb   = (float)be16(e->FAN_Ke_H,  e->FAN_Ke_L)  * 0.0001f;
    MotorParam_Init(m);

    p->spdMaxHz = (float)be16(e->FAN_MaxSpd_H, e->FAN_MaxSpd_L) * 0.1f;
    p->spdMinHz = (float)be16(e->FAN_MinSpd_H, e->FAN_MinSpd_L) * 0.1f;

    p->curSampleGain = (float)be16(e->FAN_ipmSampleGain_H, e->FAN_ipmSampleGain_L) * 0.0001f;
    p->ipmOverTempValue    = (float)e->FAN_IPMOTP;
    p->ipmOverTempRecValue = (float)e->FAN_IPMOTPRec;
}
