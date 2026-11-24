//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
// File: _coder_Control_Geometrico_api.h
//
// MATLAB Coder version            : 26.2
// C/C++ source code generated on  : 09-Nov-2026 12:28:48
//

#ifndef _CODER_CONTROL_GEOMETRICO_API_H
#define _CODER_CONTROL_GEOMETRICO_API_H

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
void Control_Geometrico(const real_T x[14], const real_T pd[3],
                        const real_T vd[3], const real_T ad[3], real_T u[4],
                        real_T *dm, real_T info[17]);

void Control_Geometrico_api(const mxArray *const prhs[4], int32_T nlhs,
                            const mxArray *plhs[3]);

void Control_Geometrico_atexit();

void Control_Geometrico_initialize();

void Control_Geometrico_terminate();

void Control_Geometrico_xil_shutdown();

void Control_Geometrico_xil_terminate();

#endif
//
// File trailer for _coder_Control_Geometrico_api.h
//
// [EOF]
//
