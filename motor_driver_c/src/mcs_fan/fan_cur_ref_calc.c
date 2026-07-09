/*****************************************************************************
 * file name:   fan_cur_ref_calc.c
 * description: Fan current reference distribution with voltage-limited flux
 *              weakening.  Splits the torque command into id/iq references.
 *****************************************************************************/
#include "fan_sub_ctrl.h"
#include "user_math.h"

void Curr_Ref_Init(CurRefCalcHandle *pCalc)
{
    pCalc->idFilted = 0.0f;
    pCalc->Id_max   = 0.0f;
}

float Curr_Ref_Calc(CurRefCalcHandle *pCalc, float torqeIn, float thetaErrIn)
{
    float iqRef = torqeIn;
    float idFw;

    /* Limit the torque current to the configured maximum. */
    if (iqRef >  pCalc->Iq_max) { iqRef =  pCalc->Iq_max; }
    if (iqRef < -pCalc->Iq_max) { iqRef = -pCalc->Iq_max; }

    /* Flux-weakening current proportional to the tracking error when the
     * stator voltage saturates. */
    idFw = -pCalc->idMaxCoef * fabsf_local(thetaErrIn);
    if (idFw < -pCalc->Id_max) { idFw = -pCalc->Id_max; }
    pCalc->idFilted = User_Lpf(pCalc->idFilted, idFw, pCalc->idFilterCoef);

    return iqRef;
}
