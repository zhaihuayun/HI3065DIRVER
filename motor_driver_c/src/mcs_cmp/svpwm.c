/*****************************************************************************
 * file name:   svpwm.c
 * description: Compressor SVPWM duty generation and ADC-trigger placement.
 *****************************************************************************/
#include "cmp_ctrl.h"
#include "park_trans.h"
#include "user_math.h"
#include "sys_defines.h"
#include "mcu_ctrl_io.h"

/* Voltage vector (d/q) -> stationary frame -> phase duties. */
void mtr_uvw_duty_calc(void)
{
    CmpCtrlHandle *p = &g_cmpCtrl;
    AxisDq udqTotal;
    AxisAlBe ualbe;
    float ua, ub, uc, umax, umin, ucom, invUdc;
    float dU, dV, dW;

    udqTotal.d = p->udqAcr.d + p->udqDecp.d;
    udqTotal.q = p->udqAcr.q + p->udqDecp.q;

    InvPark_Calc(&udqTotal, &p->trigVal, &ualbe);

    invUdc = (p->udcFdbk1MsFilted > 1.0f) ? (1.0f / p->udcFdbk1MsFilted) : 1.0f;

    ua = ualbe.alfa;
    ub = -0.5f * ualbe.alfa + SQR3BY2 * ualbe.beta;
    uc = -0.5f * ualbe.alfa - SQR3BY2 * ualbe.beta;

    umax = ua; umin = ua;
    if (ub > umax) { umax = ub; } if (uc > umax) { umax = uc; }
    if (ub < umin) { umin = ub; } if (uc < umin) { umin = uc; }
    ucom = 0.5f * (umax + umin);

    dU = 0.5f + (ua - ucom) * invUdc;
    dV = 0.5f + (ub - ucom) * invUdc;
    dW = 0.5f + (uc - ucom) * invUdc;

    if (dU > MTR_MAX_DUTY) { dU = MTR_MAX_DUTY; } if (dU < MTR_MIN_DUTY) { dU = MTR_MIN_DUTY; }
    if (dV > MTR_MAX_DUTY) { dV = MTR_MAX_DUTY; } if (dV < MTR_MIN_DUTY) { dV = MTR_MIN_DUTY; }
    if (dW > MTR_MAX_DUTY) { dW = MTR_MAX_DUTY; } if (dW < MTR_MIN_DUTY) { dW = MTR_MIN_DUTY; }

    p->u_reg = (short)(dU * MTR_MAX_DUTY_REG_F);
    p->v_reg = (short)(dV * MTR_MAX_DUTY_REG_F);
    p->w_reg = (short)(dW * MTR_MAX_DUTY_REG_F);
}

/* Enforce the minimum sampling window for shunt current reconstruction. */
void mtr_uvw_duty_modify(void)
{
    CmpCtrlHandle *p = &g_cmpCtrl;
    short minReg = (short)MTR_DUTY_MIN_LIMIT;
    short maxReg = (short)MTR_DUTY_MAX_LIMIT;

    p->modifyFlag.val = 0;
    if (p->u_reg < minReg) { p->u_reg = minReg; p->modifyFlag.bits.uMod = 1; }
    if (p->v_reg < minReg) { p->v_reg = minReg; p->modifyFlag.bits.vMod = 1; }
    if (p->w_reg < minReg) { p->w_reg = minReg; p->modifyFlag.bits.wMod = 1; }
    if (p->u_reg > maxReg) { p->u_reg = maxReg; }
    if (p->v_reg > maxReg) { p->v_reg = maxReg; }
    if (p->w_reg > maxReg) { p->w_reg = maxReg; }

    CmpCtrl_PwmDuty_Set((float)p->u_reg / MTR_MAX_DUTY_REG_F,
                        (float)p->v_reg / MTR_MAX_DUTY_REG_F,
                        (float)p->w_reg / MTR_MAX_DUTY_REG_F);
}

/* Place the two ADC current triggers just after the counter valley. */
void mtr_ad_trigger_modify(void)
{
    float trigA = (float)MTR_AD_TRIGGER_OFFSET / MTR_MAX_DUTY_REG_F;
    float trigB = (float)MTR_AD_TRIGGER_NOISE_TIME / MTR_MAX_DUTY_REG_F;

    CmpCtrl_CurTrigDuty_Set(trigA, trigB);
}

/* Modulation ratio |Vs|/Udc, drives the flux-weakening decision. */
void mtr_mod_ratio_calc(void)
{
    CmpCtrlHandle *p = &g_cmpCtrl;
    float vs = Sqrt_Asm(p->udqAcr.d * p->udqAcr.d + p->udqAcr.q * p->udqAcr.q);

    p->usDecp = vs;
    if (p->udcFdbk1MsFilted > 1.0f) {
        p->usDivUdcRatioNoMax = vs / p->udcFdbk1MsFilted;
    } else {
        p->usDivUdcRatioNoMax = 0.0f;
    }
    p->usDivUdcRatio = p->usDivUdcRatioNoMax;
    if (p->usDivUdcRatio > p->usDivUdcPamMax) {
        p->usDivUdcRatio = p->usDivUdcPamMax;
        p->usDivUdcSaturFlag = MTR_FLG;
    } else {
        p->usDivUdcSaturFlag = MTR_CLR;
    }
}
