//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
// File: geometricoH1.h
//
// MATLAB Coder version            : 26.2
// C/C++ source code generated on  : 13-Nov-2026 12:05:26
//

#ifndef GEOMETRICOH1_H
#define GEOMETRICOH1_H

// Include Files
#include "rtwtypes.h"
#include <cstddef>
#include <cstdlib>

// Function Declarations
extern void geometricoH1(
    const double p[3], const double v[3], double q[4],
    const double w[3], const double pd_ref[3],
    const double vd_ref[3], const double ad_ref[3],
    boolean_T use_case_B, double *T, double tau[3]);

#endif
//
// File trailer for geometricoH1.h
//
// [EOF]
//
