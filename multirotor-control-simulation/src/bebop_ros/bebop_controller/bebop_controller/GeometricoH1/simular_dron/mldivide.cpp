//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
// File: mldivide.cpp
//
// MATLAB Coder version            : 26.2
// C/C++ source code generated on  : 13-Nov-2026 11:31:47
//

// Include Files
#include "mldivide.h"
#include "rt_nonfinite.h"

// Function Definitions
//
// Arguments    : const double A[9]
//                const double B[3]
//                double Y[3]
// Return Type  : void
//
namespace coder {
void mldivide(const double A[9], const double B[3], double Y[3])
{
  double A_idx_1;
  double A_idx_2;
  double A_idx_4;
  double A_idx_5;
  double A_idx_7;
  A_idx_1 = A[1] / A[0];
  A_idx_2 = A[2] / A[0];
  A_idx_4 = A[4] - A_idx_1 * A[3];
  A_idx_7 = A[7] - A_idx_1 * A[6];
  A_idx_5 = (A[5] - A_idx_2 * A[3]) / A_idx_4;
  Y[1] = B[1] - B[0] * A_idx_1;
  Y[2] = (B[2] - B[0] * A_idx_2) - Y[1] * A_idx_5;
  Y[2] /= (A[8] - A_idx_2 * A[6]) - A_idx_5 * A_idx_7;
  Y[0] = B[0] - Y[2] * A[6];
  Y[1] -= Y[2] * A_idx_7;
  Y[1] /= A_idx_4;
  Y[0] -= Y[1] * A[3];
  Y[0] /= A[0];
}

} // namespace coder

//
// File trailer for mldivide.cpp
//
// [EOF]
//
