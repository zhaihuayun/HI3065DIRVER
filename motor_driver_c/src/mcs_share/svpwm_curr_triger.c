/*****************************************************************************
 * file name:   svpwm_curr_triger.c
 * description: 7-segment space vector PWM with ADC current sampling trigger.
 *
 * The stationary voltage vector (alpha/beta) is mapped to the three phase
 * duty cycles using the "min-max injection" method which is numerically
 * identical to classic SVPWM but far cheaper than sector maths:
 *   duty_x = 0.5 + (u_x - (max+min)/2) / udc
 * where u_x are the phase voltages from the inverse Clarke transform.
 *
 * The active sector is still derived because the shunt current sampling
 * instants (ADC triggers) depend on it.
 *****************************************************************************/
#include "svpwm_curr_triger.h"
#include "my_constdefs.h"
#include "sys_defines.h"

void SvPwm_Vars_Init(SvPwmCurTrgHandle *pSv, SampleMode mode)
{
    int i;
    pSv->sectorNum = 0;
    pSv->sectorPrev = 0;
    for (i = 0; i < 3; i++) {
        pSv->dutyLeft[i] = 0.5f;
        pSv->dutyRight[i] = 0.5f;
    }
    pSv->dutyCurTrigFirst = 0.5f;
    pSv->dutyCurTrigSecond = 0.5f;
    pSv->sampleMode = mode;
}

void SvPwm_Param_Update(SvPwmCurTrgHandle *pSv, const SvPwmCurTrgParam *par)
{
    pSv->svpwmPar = *par;
}

/* Sector 1..6 from the phase voltages (used for shunt reconstruction). */
static unsigned char SvPwm_Sector(float ua, float ub, float uc)
{
    unsigned char n = 0;
    if (ua > 0.0f) { n |= 1U; }
    if (ub > 0.0f) { n |= 2U; }
    if (uc > 0.0f) { n |= 4U; }
    /* Map the 3-bit code to the conventional 1..6 sector index. */
    switch (n) {
        case 3: return 1;
        case 1: return 2;
        case 5: return 3;
        case 4: return 4;
        case 6: return 5;
        default: return 6; /* case 2 */
    }
}

void SvPwm_Curr_Triger_Exec(SvPwmCurTrgHandle *pSv, const AxisAlBe *ualbe, float udc)
{
    float ua, ub, uc, umax, umin, ucom;
    float invUdc;
    float dutyU, dutyV, dutyW;

    if (udc < 1.0f) {
        udc = 1.0f;
    }
    invUdc = 1.0f / udc;

    /* Inverse Clarke -> phase voltages. */
    ua = ualbe->alfa;
    ub = -0.5f * ualbe->alfa + SQR3BY2 * ualbe->beta;
    uc = -0.5f * ualbe->alfa - SQR3BY2 * ualbe->beta;

    pSv->sectorPrev = pSv->sectorNum;
    pSv->sectorNum = SvPwm_Sector(ua, ub, uc);

    /* Common-mode (mid-point) injection. */
    umax = ua; umin = ua;
    if (ub > umax) { umax = ub; }
    if (uc > umax) { umax = uc; }
    if (ub < umin) { umin = ub; }
    if (uc < umin) { umin = uc; }
    ucom = 0.5f * (umax + umin);

    dutyU = 0.5f + (ua - ucom) * invUdc;
    dutyV = 0.5f + (ub - ucom) * invUdc;
    dutyW = 0.5f + (uc - ucom) * invUdc;

    /* Clamp to the modulator limits. */
    if (dutyU > MTR_MAX_DUTY) { dutyU = MTR_MAX_DUTY; }
    if (dutyU < MTR_MIN_DUTY) { dutyU = MTR_MIN_DUTY; }
    if (dutyV > MTR_MAX_DUTY) { dutyV = MTR_MAX_DUTY; }
    if (dutyV < MTR_MIN_DUTY) { dutyV = MTR_MIN_DUTY; }
    if (dutyW > MTR_MAX_DUTY) { dutyW = MTR_MAX_DUTY; }
    if (dutyW < MTR_MIN_DUTY) { dutyW = MTR_MIN_DUTY; }

    pSv->dutyLeft[0] = dutyU;
    pSv->dutyLeft[1] = dutyV;
    pSv->dutyLeft[2] = dutyW;

    if (pSv->Func_PwmDuty_Set != 0) {
        pSv->Func_PwmDuty_Set(dutyU, dutyV, dutyW);
    }

    /* Place the two ADC current-sample triggers inside the zero vector so
     * both low side shunts conduct.  Single shunt uses the two active
     * vectors; dual/triple shunt sample around the counter valley. */
    if (pSv->sampleMode == SINGLE_RESISTOR) {
        pSv->dutyCurTrigFirst  = pSv->svpwmPar.dutyModMinLimit;
        pSv->dutyCurTrigSecond = pSv->svpwmPar.dutyModMaxLimit;
    } else {
        pSv->dutyCurTrigFirst  = 0.0f;
        pSv->dutyCurTrigSecond = 0.0f;
    }
    if (pSv->Func_CurTrigDuty_Set != 0) {
        pSv->Func_CurTrigDuty_Set(pSv->dutyCurTrigFirst, pSv->dutyCurTrigSecond);
    }
}
