/*****************************************************************************
 * file name:   svpwm_curr_triger.h
 * description: Space vector PWM generation with ADC current sampling trigger.
 *              Supports single / dual / triple shunt reconstruction.
 *****************************************************************************/
#ifndef _SVPWM_CURR_TRIGER_H_
#define _SVPWM_CURR_TRIGER_H_

#include "my_typedefs.h"

typedef enum {
    SINGLE_RESISTOR = 0,
    TWO_RESISTORS   = 1,
    THREE_RESISTORS = 2
} SampleMode;

/* SVPWM current trigger tuning parameters (12 bytes). */
typedef struct {
    float sampleWindow;     /* minimum window (in duty) for sampling  */
    float dutyModMinLimit;  /* lower duty modification limit          */
    float dutyModMaxLimit;  /* upper duty modification limit          */
} SvPwmCurTrgParam;

/* Callback prototypes used to push the computed compare registers. */
typedef void (*PwmDutySetFunc)(float dutyU, float dutyV, float dutyW);
typedef void (*CurTrigDutySetFunc)(float dutyTrigA, float dutyTrigB);

/* SVPWM current-trigger handle (60 bytes). */
typedef struct {
    unsigned char      sectorNum;           /* current sector 1..6       */
    unsigned char      sectorPrev;          /* previous sector           */
    float              dutyLeft[3];         /* rising-edge duties        */
    float              dutyRight[3];        /* falling-edge duties       */
    float              dutyCurTrigFirst;    /* first ADC trigger duty    */
    float              dutyCurTrigSecond;   /* second ADC trigger duty   */
    SvPwmCurTrgParam   svpwmPar;
    SampleMode         sampleMode;
    PwmDutySetFunc     Func_PwmDuty_Set;
    CurTrigDutySetFunc Func_CurTrigDuty_Set;
} SvPwmCurTrgHandle;

void SvPwm_Vars_Init(SvPwmCurTrgHandle *pSv, SampleMode mode);
void SvPwm_Param_Update(SvPwmCurTrgHandle *pSv, const SvPwmCurTrgParam *par);
/* Compute the SVPWM duties for the given stationary voltage vector, then
 * update PWM compare and ADC trigger registers through the callbacks. */
void SvPwm_Curr_Triger_Exec(SvPwmCurTrgHandle *pSv, const AxisAlBe *ualbe, float udc);

#endif /* _SVPWM_CURR_TRIGER_H_ */
