//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// cuadri_quaternion_PD.h
//
// Code generation for function 'cuadri_quaternion_PD'
//

#ifndef CUADRI_QUATERNION_PD_H
#define CUADRI_QUATERNION_PD_H

// Include files
#include "rtwtypes.h"
#include <cstddef>
#include <cstdlib>

// Function Declarations
extern void cuadri_quaternion_PD(const double p[3], const double v[3],
                                 const double q[4], const double w[3],
                                 const double p_d[3], double *F, double tau[3]);

#endif
// End of code generation (cuadri_quaternion_PD.h)
