/*****************************************************************************
 * file name:   mtpa_ctrl.c
 * description: Maximum torque per ampere current allocation for a salient
 *              PMSM.  For a non salient machine id* = 0.
 *****************************************************************************/
#include "mtpa_ctrl.h"
#include "user_math.h"
#include "my_constdefs.h"

void Mtpa_Ctrl_Init(MptaCtrlHandle *pMtpa, MotorParHandle *pMtrPar)
{
    pMtpa->pMtrPar = pMtrPar;
}

void Mtpa_Ctrl_Exec(MptaCtrlHandle *pMtpa, float isRef, AxisDq *idqRef)
{
    const MotorParHandle *p = pMtpa->pMtrPar;

    if (p->mtpa_kc == 0.0f) {
        /* Surface PMSM: torque comes only from iq. */
        idqRef->d = 0.0f;
        idqRef->q = isRef;
        return;
    }

    /* Salient PMSM MTPA law:
     *   id = kc - sqrt(kc^2 + iq^2 * ... )   (reluctance assisted)
     * Using the cached coefficients derived in MotorParam_Init. */
    idqRef->d = p->mtpa_kc - Sqrt_Asm(p->mtpa_kc * p->mtpa_kc
                                      + isRef * isRef * 0.5f);
    idqRef->q = isRef;
}
