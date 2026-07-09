/*****************************************************************************
 * file name:   user_math.c
 * description: Fast fixed-cost math helpers.
 *
 * usr_sinf/usr_cosf use a quarter wave table of 1/20 PI (0.05*PI) resolution
 * with linear interpolation, matching the "sin_table_0_05PI" table used by
 * the original library.
 *****************************************************************************/
#include "user_math.h"

/* One quarter of a sine period sampled every 0.05*PI (i.e. 9 degrees).
 * Index 0 -> 0 rad, index 10 -> PI/2 rad.  sin(k * 0.05 * PI). */
static const float sin_table_0_05PI[11] = {
    0.00000000f, 0.15643447f, 0.30901699f, 0.45399050f, 0.58778525f,
    0.70710678f, 0.80901699f, 0.89100652f, 0.95105652f, 0.98768834f,
    1.00000000f
};

#define SINCOS_STEP   (0.05f * PI)      /* table angular step  */
#define SINCOS_INVSTEP (1.0f / (0.05f * PI))

float fabsf_local(float val)
{
    return (val < 0.0f) ? -val : val;
}

float o_sgn(float val)
{
    if (val > 0.0f) {
        return 1.0f;
    } else if (val < 0.0f) {
        return -1.0f;
    }
    return 0.0f;
}

float User_AngleNorm(float theta)
{
    while (theta >= PI2) {
        theta -= PI2;
    }
    while (theta < 0.0f) {
        theta += PI2;
    }
    return theta;
}

/* Interpolate the quarter wave table for an angle in [0, PI/2]. */
static float sine_quarter(float ang)
{
    float pos = ang * SINCOS_INVSTEP;
    int   idx = (int)pos;
    float frac;

    if (idx >= 10) {
        return 1.0f;
    }
    frac = pos - (float)idx;
    return sin_table_0_05PI[idx] +
           (sin_table_0_05PI[idx + 1] - sin_table_0_05PI[idx]) * frac;
}

float usr_sinf(float theta)
{
    float ang = User_AngleNorm(theta);

    if (ang <= PIBY2) {                 /* first quadrant  */
        return sine_quarter(ang);
    } else if (ang <= PI) {             /* second quadrant */
        return sine_quarter(PI - ang);
    } else if (ang <= (PI + PIBY2)) {   /* third quadrant  */
        return -sine_quarter(ang - PI);
    }
    return -sine_quarter(PI2 - ang);    /* fourth quadrant */
}

float usr_cosf(float theta)
{
    return usr_sinf(theta + PIBY2);
}

void User_GetSinCos(float theta, TrigFuncVal *trig)
{
    trig->sin = usr_sinf(theta);
    trig->cos = usr_cosf(theta);
}

float Sqrt_Asm(float val)
{
    float x;
    int   i;

    if (val <= 0.0f) {
        return 0.0f;
    }
    /* Newton-Raphson, seeded with a rough estimate. */
    x = val;
    for (i = 0; i < 6; i++) {
        x = 0.5f * (x + val / x);
    }
    return x;
}

float User_Lpf(float y, float x, float k)
{
    return y + k * (x - y);
}
