//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
// File: dot.cpp
//
// MATLAB Coder version            : 26.2
// C/C++ source code generated on  : 13-Nov-2026 12:05:26
//

// Include Files
#include "dot.h"
#include "rt_nonfinite.h"

// Function Definitions
//
// Arguments    : const double a[3]
//                const double b[3]
// Return Type  : double
//
namespace coder {
double dot(const double a[3], const double b[3])
{
  return (a[0] * b[0] + a[1] * b[1]) + a[2] * b[2];
}

} // namespace coder

//
// File trailer for dot.cpp
//
// [EOF]
//
