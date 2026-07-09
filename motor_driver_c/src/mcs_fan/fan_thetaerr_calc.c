/*****************************************************************************
 * file name:   fan_thetaerr_calc.c
 * description: Rotor angle error from the voltage/current model.
 *              theta_err = atan2(-ed, eq) where (ed,eq) is the estimated
 *              extended back-EMF in the estimated rotating frame.
 *****************************************************************************/
#include "fan_sub_ctrl.h"
#include "atan2.h"
#include "user_math.h"

float Theta_Delt_Calc(ThetaDeltHandle *pErr, const AxisDq *udq, const AxisDq *idq, float we)
{
    const MotorParHandle *p = pErr->pMtrPar;
    float ed, eq, delta;

    ed = udq->d - p->rsOhm * idq->d + we * p->lq_H * idq->q;
    eq = udq->q - p->rsOhm * idq->q - we * p->lq_H * idq->d;

    delta = atan2f(-ed, fabsf_local(eq) + 0.000001f);

    if (delta >  pErr->ErrLimit) { delta =  pErr->ErrLimit; }
    if (delta < -pErr->ErrLimit) { delta = -pErr->ErrLimit; }
    return delta;
}
