/*****************************************************************************
 * file name:   clarke_trans.h
 * description: Clarke transform (three phase UVW -> stationary alpha/beta).
 *****************************************************************************/
#ifndef _CLARKE_TRANS_H_
#define _CLARKE_TRANS_H_

#include "my_typedefs.h"

void Clarke_Calc(const AxisUvw *uvw, AxisAlBe *albe);

#endif /* _CLARKE_TRANS_H_ */
