//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
// File: abs.cpp
//
// MATLAB Coder version            : 26.2
// C/C++ source code generated on  : 13-Nov-2026 11:31:47
//

// Include Files
#include "abs.h"
#include "rt_nonfinite.h"
#include "coder_array.h"
#include "omp.h"
#include <cmath>

// Function Definitions
//
// Arguments    : const array<double, 2U> &x
//                array<double, 2U> &y
// Return Type  : void
//
namespace coder {
void b_abs(const array<double, 2U> &x, array<double, 2U> &y)
{
  int nx;
  nx = x.size(0) * 3;
  y.set_size(x.size(0), 3);
  if (nx < 800) {
    for (int k{0}; k < nx; k++) {
      y[k] = std::abs(x[k]);
    }
  } else {
#pragma omp parallel for num_threads(omp_get_max_threads())

    for (int k = 0; k < nx; k++) {
      y[k] = std::abs(x[k]);
    }
  }
}

} // namespace coder

//
// File trailer for abs.cpp
//
// [EOF]
//
