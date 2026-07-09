/*****************************************************************************
 * file name:   user_math.h
 * description: Fast fixed-cost math helpers used inside the current loop.
 *              Table based sine/cosine, square root and helpers.
 *****************************************************************************/
#ifndef _USER_MATH_H_
#define _USER_MATH_H_

#include "my_typedefs.h"
#include "my_constdefs.h"

/* Normalise an electrical angle into the range [0, 2*pi). */
float User_AngleNorm(float theta);

/* Table based sine and cosine (input in radians). */
float usr_sinf(float theta);
float usr_cosf(float theta);

/* Compute sine and cosine together (cheaper than two calls). */
void  User_GetSinCos(float theta, TrigFuncVal *trig);

/* Newton-Raphson square root. */
float Sqrt_Asm(float val);

/* Absolute value / sign helpers. */
float fabsf_local(float val);
float o_sgn(float val);

/* First order low pass filter helper: y += k * (x - y). */
float User_Lpf(float y, float x, float k);

#endif /* _USER_MATH_H_ */
