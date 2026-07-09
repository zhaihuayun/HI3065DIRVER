/*****************************************************************************
 * file name:   my_typedefs.h
 * description: Basic type definitions used across the motor control library.
 *              Reconstructed for the HiSilicon 3065H (RISC-V) motor driver.
 *****************************************************************************/
#ifndef _MY_TYPEDEFS_H_
#define _MY_TYPEDEFS_H_

typedef enum {
    FALSE = 0,
    TRUE  = 1
} bool_t;

/* Three phase (U, V, W) quantity in the natural reference frame. */
typedef struct {
    float u;
    float v;
    float w;
} AxisUvw;

/* Two phase quantity in the stationary (alpha, beta) reference frame. */
typedef struct {
    float alfa;
    float beta;
} AxisAlBe;

/* Two phase quantity in the rotating (d, q) reference frame. */
typedef struct {
    float d;
    float q;
} AxisDq;

/* Pre-computed sine/cosine pair of the electrical rotor angle. */
typedef struct {
    float sin;
    float cos;
} TrigFuncVal;

#endif /* _MY_TYPEDEFS_H_ */
