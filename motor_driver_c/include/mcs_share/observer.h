/*****************************************************************************
 * file name:   observer.h
 * description: Extended back-EMF / flux observer used for sensor-less rotor
 *              angle estimation (32 bytes).
 *****************************************************************************/
#ifndef _OBSERVER_H_
#define _OBSERVER_H_

#include "my_typedefs.h"
#include "motor_param.h"

typedef struct {
    float           obsEst;         /* estimated angle error input     */
    float           approx0;        /* polynomial approximation coefs  */
    float           approx1;
    float           approx2;
    float           extBemfQBuf;    /* filtered q-axis back-EMF        */
    AxisDq          extBemfDq;      /* estimated d/q back-EMF          */
    MotorParHandle *pMtrPar;
} ObsCtrlHandle;

void  Obs_Ctrl_Init(ObsCtrlHandle *pObs, MotorParHandle *pMtrPar);
/* Estimate extended back-EMF from voltage / current / speed. */
void  Obs_ExtBemf_Calc(ObsCtrlHandle *pObs, const AxisDq *udq, const AxisDq *idq,
                       float we, float ctrlPeriod);
/* Angle error from the extended back-EMF vector (delta-theta). */
float Obs_ThetaDelt_Calc(ObsCtrlHandle *pObs);

#endif /* _OBSERVER_H_ */
