/*****************************************************************************
 * file name:   acr_ctrl.h
 * description: Automatic current regulator (d/q current PI loop, 100 bytes).
 *****************************************************************************/
#ifndef _ACR_CTRL_H_
#define _ACR_CTRL_H_

#include "my_typedefs.h"
#include "pid_ctrl.h"

typedef struct {
    PidCtrlHandle  pidId;               /* d-axis current PI            */
    PidCtrlHandle  pidIq;               /* q-axis current PI            */
    volatile float bandWidthFb;         /* current-loop bandwidth (Hz)  */
    volatile float bandWidthFbStep;     /* bandwidth ramp step          */
    volatile float bandWidthFbBegin;    /* startup bandwidth            */
    volatile float bandWidthFbFinal;    /* running bandwidth            */
    volatile float ctrlFb;              /* control period (s)           */
    volatile float idKpStep;
    volatile float iqKpStep;
    volatile float idKpInit;
    volatile float iqKpInit;
    volatile float idqKiStep;
    volatile float idqKiInit;
} AcrCtrlHandle;

void Acr_Ctrl_Init(AcrCtrlHandle *pAcr);
void Acr_Ctrl_Exec(AcrCtrlHandle *pAcr, const AxisDq *refDq, const AxisDq *fbkDq,
                   float overMod, AxisDq *udqOut);

#endif /* _ACR_CTRL_H_ */
