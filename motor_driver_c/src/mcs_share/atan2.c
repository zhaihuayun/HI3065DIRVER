/*****************************************************************************
 * file name:   atan2.c
 * description: Polynomial arctangent.  atanf approximates arctan on [-1, 1]
 *              and atan2f extends it to the full circle using octant folding.
 *****************************************************************************/
#include "atan2.h"
#include "my_constdefs.h"

/* arctan(x) for |x| <= 1 using a minimax polynomial. */
float atanf(float val)
{
    float x2 = val * val;
    /* 7th order odd polynomial, accurate to ~1e-4 rad on [-1,1]. */
    return ((((0.0208351f * x2 - 0.0851330f) * x2 + 0.1801410f) * x2
             - 0.3302995f) * x2 + 0.9998660f) * val;
}

float atan2f(float y, float x)
{
    float ax, ay, r, angle;

    if (x == 0.0f && y == 0.0f) {
        return 0.0f;
    }
    ax = (x < 0.0f) ? -x : x;
    ay = (y < 0.0f) ? -y : y;

    if (ax >= ay) {
        r = ay / ax;
        angle = atanf(r);           /* first octant           */
    } else {
        r = ax / ay;
        angle = PIBY2 - atanf(r);   /* complement past 45 deg */
    }

    if (x < 0.0f) {
        angle = PI - angle;         /* second/third quadrant  */
    }
    if (y < 0.0f) {
        angle = -angle;             /* mirror below the axis  */
    }
    return angle;
}
