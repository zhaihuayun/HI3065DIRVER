/*****************************************************************************
 * file name:   motor_param.h
 * description: Permanent magnet synchronous motor (PMSM) electrical parameters.
 *****************************************************************************/
#ifndef _MOTOR_PARAM_H_
#define _MOTOR_PARAM_H_

#include "my_typedefs.h"

/* Machine parameters shared by every control module (layout matches the
 * original MotorParHandle, 68 bytes). */
typedef struct {
    float polePair;     /* number of pole pairs                        */
    float rsOhm;        /* stator resistance (ohm)                     */
    float ld_H;         /* d-axis inductance (H)                       */
    float lq_H;         /* q-axis inductance (H)                       */
    float fluxWb;       /* rotor permanent-magnet flux linkage (Wb)    */
    float jKgm2;        /* rotational inertia (kg*m^2)                 */
    float fluxDiv2;     /* fluxWb / 2, cached                          */
    float ldMax;        /* upper bound of Ld when online-updated       */
    float ldMin;        /* lower bound of Ld                           */
    float lqMax;        /* upper bound of Lq                           */
    float lqMin;        /* lower bound of Lq                           */
    float ldGain;       /* Ld saturation update gain                   */
    float lqGain;       /* Lq saturation update gain                   */
    float ldqDelta;     /* (Lq - Ld), cached for saliency torque       */
    float pi2PolePair;  /* 2*pi*polePair, elec->mech conversion cache  */
    float mtpa_kc;      /* MTPA coefficient 1                          */
    float mtpa_kc2;     /* MTPA coefficient 2                          */
} MotorParHandle;

void MotorParam_Init(MotorParHandle *par);
void MotorParam_LdqUpdate(MotorParHandle *par, float idRef, float iqRef);

#endif /* _MOTOR_PARAM_H_ */
