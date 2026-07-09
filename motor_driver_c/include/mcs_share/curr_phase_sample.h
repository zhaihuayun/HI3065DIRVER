/*****************************************************************************
 * file name:   curr_phase_sample.h
 * description: Phase current sampling, offset calibration and reconstruction.
 *****************************************************************************/
#ifndef _CURR_PHASE_SAMPLE_H_
#define _CURR_PHASE_SAMPLE_H_

#include "my_typedefs.h"
#include "svpwm_curr_triger.h"

typedef float (*CurrAdGetFunc)(void);

/* Current sample handle (52 bytes). */
typedef struct {
    unsigned short     currOffsetCnt;
    unsigned char      currOffsetSta;      /* 0: sampling, 1: done      */
    float              currOffsetABC[3];   /* offset of each phase      */
    unsigned long      currOffsetSumABC[3];
    float              currSampleGain;     /* AD count -> ampere gain   */
    unsigned short     currOffsetCntMax;
    SvPwmCurTrgHandle *pSvPwmCurTrg;
    CurrAdGetFunc      Func_CurrADValueA_Get;
    CurrAdGetFunc      Func_CurrADValueB_Get;
    CurrAdGetFunc      Func_CurrADValueC_Get;
} CurrSampleHandle;

void   Curr_Sample_Init(CurrSampleHandle *pcs, SvPwmCurTrgHandle *pSv, float gain,
                        CurrAdGetFunc getA, CurrAdGetFunc getB, CurrAdGetFunc getC);
void   Curr_Offset_Calc(CurrSampleHandle *pcs);
bool_t CurrOffsetErrCheck(CurrSampleHandle *pcs);
/* Reconstruct the three phase currents according to the sector / mode. */
void   Curr_Sample_Calc(CurrSampleHandle *pcs, AxisUvw *iuvw);

#endif /* _CURR_PHASE_SAMPLE_H_ */
