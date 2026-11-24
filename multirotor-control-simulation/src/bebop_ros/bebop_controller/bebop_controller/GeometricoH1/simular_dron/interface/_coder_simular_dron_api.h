//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
// File: _coder_simular_dron_api.h
//
// MATLAB Coder version            : 26.2
// C/C++ source code generated on  : 13-Nov-2026 11:31:47
//

#ifndef _CODER_SIMULAR_DRON_API_H
#define _CODER_SIMULAR_DRON_API_H

// Include Files
#include "coder_array_mex.h"
#include "emlrt.h"
#include "mex.h"
#include "tmwtypes.h"
#include <algorithm>
#include <cstring>

// Type Definitions
struct struct0_T {
  real_T rms[3];
  real_T max_abs[3];
  real_T iae[3];
  real_T att_rms;
  real_T thrust_rms;
};

// Variable Declarations
extern emlrtCTX emlrtRootTLSGlobal;
extern emlrtContext emlrtContextGlobal;

// Function Declarations
void simular_dron(struct0_T *MA, struct0_T *MB, real_T tA_data[],
                  int32_T tA_size[1], coder::array<real_T, 2U> *XA,
                  real_T tB_data[], int32_T tB_size[1],
                  coder::array<real_T, 2U> *XB);

void simular_dron_api(int32_T nlhs, const mxArray *plhs[6]);

void simular_dron_atexit();

void simular_dron_initialize();

void simular_dron_terminate();

void simular_dron_xil_shutdown();

void simular_dron_xil_terminate();

#endif
//
// File trailer for _coder_simular_dron_api.h
//
// [EOF]
//
