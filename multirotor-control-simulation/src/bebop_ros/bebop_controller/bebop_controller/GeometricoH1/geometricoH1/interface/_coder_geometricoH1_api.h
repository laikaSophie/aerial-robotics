//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
// File: _coder_geometricoH1_api.h
//
// MATLAB Coder version            : 26.2
// C/C++ source code generated on  : 13-Nov-2026 12:05:26
//

#ifndef _CODER_GEOMETRICOH1_API_H
#define _CODER_GEOMETRICOH1_API_H

// Include Files
#include "emlrt.h"
#include "mex.h"
#include "tmwtypes.h"
#include <algorithm>
#include <cstring>

// Variable Declarations
extern emlrtCTX emlrtRootTLSGlobal;
extern emlrtContext emlrtContextGlobal;

// Function Declarations
void geometricoH1(real_T t, const real_T p[3], const real_T v[3], real_T q[4],
                  const real_T w[3], boolean_T use_case_B, real_T *T,
                  real_T tau[3]);

void geometricoH1_api(const mxArray *const prhs[6], int32_T nlhs,
                      const mxArray *plhs[2]);

void geometricoH1_atexit();

void geometricoH1_initialize();

void geometricoH1_terminate();

void geometricoH1_xil_shutdown();

void geometricoH1_xil_terminate();

#endif
//
// File trailer for _coder_geometricoH1_api.h
//
// [EOF]
//
