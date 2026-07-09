/*****************************************************************************
 * file name:   mtpa_ctrl.h
 * description: Maximum torque per ampere current distribution (4 bytes,
 *              only holds a pointer to the machine parameters).
 *****************************************************************************/
#ifndef _MTPA_CTRL_H_
#define _MTPA_CTRL_H_

#include "my_typedefs.h"
#include "motor_param.h"

typedef struct {
    MotorParHandle *pMtrPar;
} MptaCtrlHandle;

void Mtpa_Ctrl_Init(MptaCtrlHandle *pMtpa, MotorParHandle *pMtrPar);
/* Given a torque-current command on the q-axis, compute the optimal id/iq. */
void Mtpa_Ctrl_Exec(MptaCtrlHandle *pMtpa, float isRef, AxisDq *idqRef);

#endif /* _MTPA_CTRL_H_ */
