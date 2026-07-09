/*****************************************************************************
 * file name:   park_trans.c
 * description: Park and inverse Park transforms.
 *****************************************************************************/
#include "park_trans.h"

void Park_Calc(const AxisAlBe *albe, const TrigFuncVal *trig, AxisDq *dq)
{
    dq->d =  albe->alfa * trig->cos + albe->beta * trig->sin;
    dq->q = -albe->alfa * trig->sin + albe->beta * trig->cos;
}

void InvPark_Calc(const AxisDq *dq, const TrigFuncVal *trig, AxisAlBe *albe)
{
    albe->alfa = dq->d * trig->cos - dq->q * trig->sin;
    albe->beta = dq->d * trig->sin + dq->q * trig->cos;
}
