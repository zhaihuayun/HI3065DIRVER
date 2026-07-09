/*****************************************************************************
 * file name:   acr_ctrl.c
 * description: Current loop (d/q PI regulators) with a bandwidth ramp so the
 *              loop gain rises smoothly during start-up.
 *****************************************************************************/
#include "acr_ctrl.h"
#include "ctrl_defines.h"

void Acr_Ctrl_Init(AcrCtrlHandle *pAcr)
{
    Pid_Ctrl_Init(&pAcr->pidId, pAcr->idKpInit, pAcr->idqKiInit, MTR_ACR_INT_LIMIT);
    Pid_Ctrl_Init(&pAcr->pidIq, pAcr->iqKpInit, pAcr->idqKiInit, MTR_ACR_INT_LIMIT);
    pAcr->bandWidthFb = pAcr->bandWidthFbBegin;
}

static void Acr_BandwidthRamp(AcrCtrlHandle *pAcr)
{
    if (pAcr->bandWidthFb < pAcr->bandWidthFbFinal) {
        pAcr->bandWidthFb += pAcr->bandWidthFbStep;
        if (pAcr->bandWidthFb > pAcr->bandWidthFbFinal) {
            pAcr->bandWidthFb = pAcr->bandWidthFbFinal;
        }
        pAcr->pidId.kp += pAcr->idKpStep;
        pAcr->pidIq.kp += pAcr->iqKpStep;
        pAcr->pidId.ki += pAcr->idqKiStep;
        pAcr->pidIq.ki += pAcr->idqKiStep;
    }
}

void Acr_Ctrl_Exec(AcrCtrlHandle *pAcr, const AxisDq *refDq, const AxisDq *fbkDq,
                   float overMod, AxisDq *udqOut)
{
    Acr_BandwidthRamp(pAcr);

    /* Scale the output clamp with the available bus voltage margin. */
    pAcr->pidId.upperLimit = overMod;
    pAcr->pidIq.upperLimit = overMod;

    udqOut->d = Pid_Ctrl_Exec(&pAcr->pidId, refDq->d - fbkDq->d);
    udqOut->q = Pid_Ctrl_Exec(&pAcr->pidIq, refDq->q - fbkDq->q);
}
