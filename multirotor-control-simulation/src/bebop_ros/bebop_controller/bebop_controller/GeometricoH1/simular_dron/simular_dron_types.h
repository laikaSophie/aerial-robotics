//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
// File: simular_dron_types.h
//
// MATLAB Coder version            : 26.2
// C/C++ source code generated on  : 13-Nov-2026 11:31:47
//

#ifndef SIMULAR_DRON_TYPES_H
#define SIMULAR_DRON_TYPES_H

// Include Files
#include "rtwtypes.h"
#define MAX_THREADS omp_get_max_threads()

// Type Definitions
struct struct0_T {
  double rms[3];
  double max_abs[3];
  double iae[3];
  double att_rms;
  double thrust_rms;
};

#endif
//
// File trailer for simular_dron_types.h
//
// [EOF]
//
