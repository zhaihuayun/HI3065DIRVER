/*****************************************************************************
 * file name:   motor_param.c
 * description: PMSM parameter initialisation and online Ld/Lq update.
 *****************************************************************************/
#include "motor_param.h"
#include "user_math.h"
#include "my_constdefs.h"

void MotorParam_Init(MotorParHandle *par)
{
    par->fluxDiv2 = par->fluxWb * 0.5f;
    par->ldqDelta = par->lq_H - par->ld_H;
    par->pi2PolePair = PI2 * par->polePair;
    /* MTPA coefficients for a salient PMSM:
     *   id = (flux - sqrt(flux^2 + 8*(Lq-Ld)^2*iq^2)) / (4*(Lq-Ld))
     * cache the pieces that never change. */
    if (par->ldqDelta > 0.000001f || par->ldqDelta < -0.000001f) {
        par->mtpa_kc  = par->fluxWb / (4.0f * par->ldqDelta);
        par->mtpa_kc2 = 1.0f / (16.0f * par->ldqDelta * par->ldqDelta);
    } else {
        par->mtpa_kc  = 0.0f;
        par->mtpa_kc2 = 0.0f;
    }
}

void MotorParam_LdqUpdate(MotorParHandle *par, float idRef, float iqRef)
{
#if (LDQ_CALC_UPDATA == ON)
    float ld = par->ld_H - par->ldGain * fabsf_local(idRef);
    float lq = par->lq_H - par->lqGain * fabsf_local(iqRef);

    if (ld > par->ldMax) { ld = par->ldMax; }
    if (ld < par->ldMin) { ld = par->ldMin; }
    if (lq > par->lqMax) { lq = par->lqMax; }
    if (lq < par->lqMin) { lq = par->lqMin; }

    par->ldqDelta = lq - ld;
#else
    (void)idRef;
    (void)iqRef;
#endif
}
