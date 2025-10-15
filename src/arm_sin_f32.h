#ifndef ARM_SIN_32_H
#define ARM_SIN_32_H

#define PI 3.1415927f

#define FAST_MATH_TABLE_SIZE  512
#define float32_t float

extern const float32_t sinTable_f32[FAST_MATH_TABLE_SIZE + 1];

float32_t arm_sin_f32(float32_t x);

#endif
