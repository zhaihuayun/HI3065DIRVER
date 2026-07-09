/*****************************************************************************
 * file name:   observer.c
 * description: Extended back-EMF observer in the estimated d/q frame.
 *
 * The extended back-EMF model of a PMSM in the estimated rotating frame is:
 *   ud = Rs*id + Ld*d(id)/dt - we*Lq*iq
 *   uq = Rs*iq + Lq*d(iq)/dt + we*(Ld*id + flux)
 * Re-arranged, the residual voltage (measured minus modelled resistive and
 * inductive drop) equals the extended back-EMF whose vector points along the
 * q-axis when the estimated frame is aligned with the rotor.  The angle error
 * is therefore atan2(-ed, eq).
 *****************************************************************************/
#include "observer.h"
#include "atan2.h"
#include "user_math.h"
#include "ctrl_defines.h"

void Obs_Ctrl_Init(ObsCtrlHandle *pObs, MotorParHandle *pMtrPar)
{
    pObs->pMtrPar = pMtrPar;
    pObs->obsEst = 0.0f;
    pObs->extBemfQBuf = 0.0f;
    pObs->extBemfDq.d = 0.0f;
    pObs->extBemfDq.q = 0.0f;
}

void Obs_ExtBemf_Calc(ObsCtrlHandle *pObs, const AxisDq *udq, const AxisDq *idq,
                      float we, float ctrlPeriod)
{
    const MotorParHandle *p = pObs->pMtrPar;
    float ed, eq;
    (void)ctrlPeriod;

    /* Steady-state extended back-EMF (ignoring the current derivative term,
     * which is negligible at the current-loop rate). */
    ed = udq->d - p->rsOhm * idq->d + we * p->lq_H * idq->q;
    eq = udq->q - p->rsOhm * idq->q - we * p->lq_H * idq->d;

    pObs->extBemfDq.d = ed;
    /* Light filtering of the q component used for speed sign detection. */
    pObs->extBemfQBuf = User_Lpf(pObs->extBemfQBuf, eq, CP_V1_LPF_GAIN);
    pObs->extBemfDq.q = pObs->extBemfQBuf;
}

float Obs_ThetaDelt_Calc(ObsCtrlHandle *pObs)
{
    float ed = pObs->extBemfDq.d;
    float eq = pObs->extBemfDq.q;
    float delta;

    /* When aligned, ed == 0.  A positive ed means the estimate lags. */
    delta = atan2f(-ed, fabsf_local(eq) + 0.000001f);

    if (delta > CP_DELTA_THETA_INPUT_MAX) {
        delta = CP_DELTA_THETA_INPUT_MAX;
    } else if (delta < -CP_DELTA_THETA_INPUT_MAX) {
        delta = -CP_DELTA_THETA_INPUT_MAX;
    }
    pObs->obsEst = delta;
    return delta;
}
