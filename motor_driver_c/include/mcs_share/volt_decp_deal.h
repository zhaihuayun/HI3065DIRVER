/*****************************************************************************
 * file name:   volt_decp_deal.h
 * description: Voltage decoupling (feed-forward) between the d and q axes.
 *****************************************************************************/
#ifndef _VOLT_DECP_DEAL_H_
#define _VOLT_DECP_DEAL_H_

#include "my_typedefs.h"
#include "motor_param.h"

typedef struct {
    MotorParHandle *pMtrPar;
} VoltDecpHandle;

void Volt_Decp_Init(VoltDecpHandle *pDecp, MotorParHandle *pMtrPar);
/* Cross-coupling feed-forward voltage: udDecp = -we*Lq*iq, uqDecp = we*(Ld*id+flux). */
void Volt_Decp_Exec(VoltDecpHandle *pDecp, const AxisDq *idq, float we, AxisDq *udqDecp);

#endif /* _VOLT_DECP_DEAL_H_ */
