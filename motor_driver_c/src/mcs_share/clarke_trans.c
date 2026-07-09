/*****************************************************************************
 * file name:   clarke_trans.c
 * description: Amplitude-invariant Clarke transform.
 *              alpha = iu
 *              beta  = (iu + 2*iv) / sqrt(3)
 *              (assuming iu + iv + iw = 0)
 *****************************************************************************/
#include "clarke_trans.h"
#include "my_constdefs.h"

void Clarke_Calc(const AxisUvw *uvw, AxisAlBe *albe)
{
    albe->alfa = uvw->u;
    albe->beta = (uvw->u + 2.0f * uvw->v) * SQR3BY1;
}
