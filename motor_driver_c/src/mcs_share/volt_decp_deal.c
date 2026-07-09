/*****************************************************************************
 * file name:   volt_decp_deal.c
 * description: d/q axis cross-coupling voltage feed-forward.
 *****************************************************************************/
#include "volt_decp_deal.h"

void Volt_Decp_Init(VoltDecpHandle *pDecp, MotorParHandle *pMtrPar)
{
    pDecp->pMtrPar = pMtrPar;
}

void Volt_Decp_Exec(VoltDecpHandle *pDecp, const AxisDq *idq, float we, AxisDq *udqDecp)
{
    const MotorParHandle *p = pDecp->pMtrPar;

    udqDecp->d = -we * p->lq_H * idq->q;
    udqDecp->q =  we * (p->ld_H * idq->d + p->fluxWb);
}
