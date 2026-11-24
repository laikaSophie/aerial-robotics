//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
// File: simular_dron.h
//
// MATLAB Coder version            : 26.2
// C/C++ source code generated on  : 13-Nov-2026 11:31:47
//

#ifndef SIMULAR_DRON_H
#define SIMULAR_DRON_H

// Include Files
#include "rtwtypes.h"
#include "simular_dron_types.h"
#include "coder_array.h"
#include <cstddef>
#include <cstdlib>

// Function Declarations
extern void simular_dron(struct0_T *MA, struct0_T *MB, double tA_data[],
                         int tA_size[1], coder::array<double, 2U> &XA,
                         double tB_data[], int tB_size[1],
                         coder::array<double, 2U> &XB);

void simular_dron_anonFcn1(double t, const double x[13],
                           double varargout_1[13]);

void simular_dron_anonFcn2(double t, const double x[13],
                           double varargout_1[13]);

#endif
//
// File trailer for simular_dron.h
//
// [EOF]
//
