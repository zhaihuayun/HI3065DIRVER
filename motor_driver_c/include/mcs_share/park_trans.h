/*****************************************************************************
 * file name:   park_trans.h
 * description: Park and inverse Park transforms.
 *              Park:      stationary alpha/beta -> rotating d/q
 *              Inv Park:  rotating d/q          -> stationary alpha/beta
 *****************************************************************************/
#ifndef _PARK_TRANS_H_
#define _PARK_TRANS_H_

#include "my_typedefs.h"

void Park_Calc(const AxisAlBe *albe, const TrigFuncVal *trig, AxisDq *dq);
void InvPark_Calc(const AxisDq *dq, const TrigFuncVal *trig, AxisAlBe *albe);

#endif /* _PARK_TRANS_H_ */
