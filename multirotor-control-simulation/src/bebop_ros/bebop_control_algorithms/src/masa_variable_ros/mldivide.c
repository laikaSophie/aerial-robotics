/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * mldivide.c
 *
 * Code generation for function 'mldivide'
 *
 */

/* Include files */
#include "mldivide.h"
#include "rt_nonfinite.h"

/* Function Definitions */
void mldivide(const double B[3], double Y[3])
{
  double Y_tmp;
  Y_tmp = B[0] * 0.0;
  Y[1] = B[1] - Y_tmp;
  Y[2] = (B[2] - Y_tmp) - Y[1] * 0.0;
  Y[2] /= 0.06134;
  Y_tmp = Y[2] * 0.0;
  Y[0] = B[0] - Y_tmp;
  Y[1] -= Y_tmp;
  Y[1] /= 0.0884;
  Y[0] -= Y[1] * 0.0;
  Y[0] /= 0.06481;
}

/* End of code generation (mldivide.c) */
