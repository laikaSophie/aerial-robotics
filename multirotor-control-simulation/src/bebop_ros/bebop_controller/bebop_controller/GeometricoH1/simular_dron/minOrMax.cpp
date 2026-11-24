//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
// File: minOrMax.cpp
//
// MATLAB Coder version            : 26.2
// C/C++ source code generated on  : 13-Nov-2026 11:31:47
//

// Include Files
#include "minOrMax.h"
#include "rt_nonfinite.h"
#include "coder_array.h"
#include "omp.h"
#include <cmath>

// Function Definitions
//
// Arguments    : const array<double, 2U> &x
//                double ex[3]
// Return Type  : void
//
namespace coder {
namespace internal {
void maximum(const array<double, 2U> &x, double ex[3])
{
  double b;
  double d1;
  int b_ex_tmp;
  int i;
  int m;
  boolean_T p;
  m = x.size(0);
  if (3 * (x.size(0) - 1) < 800) {
    for (int j{0}; j < 3; j++) {
      int ex_tmp;
      ex_tmp = x.size(0) * j;
      ex[j] = x[ex_tmp];
      for (i = 2; i <= m; i++) {
        b = x[(i + ex_tmp) - 1];
        if (std::isnan(b)) {
          p = false;
        } else {
          double d;
          d = ex[j];
          if (std::isnan(d)) {
            p = true;
          } else {
            p = (d < b);
          }
        }
        if (p) {
          ex[j] = b;
        }
      }
    }
  } else {
#pragma omp parallel for num_threads(omp_get_max_threads()) private(           \
        p, b, i, b_ex_tmp, d1)

    for (int j = 0; j < 3; j++) {
      b_ex_tmp = x.size(0) * j;
      ex[j] = x[b_ex_tmp];
      for (i = 2; i <= m; i++) {
        b = x[(i + b_ex_tmp) - 1];
        if (std::isnan(b)) {
          p = false;
        } else {
          d1 = ex[j];
          if (std::isnan(d1)) {
            p = true;
          } else {
            p = (d1 < b);
          }
        }
        if (p) {
          ex[j] = b;
        }
      }
    }
  }
}

} // namespace internal
} // namespace coder

//
// File trailer for minOrMax.cpp
//
// [EOF]
//
