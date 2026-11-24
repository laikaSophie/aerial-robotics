//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
// File: trapz.cpp
//
// MATLAB Coder version            : 26.2
// C/C++ source code generated on  : 13-Nov-2026 11:31:47
//

// Include Files
#include "trapz.h"
#include "rt_nonfinite.h"
#include "coder_array.h"
#include <emmintrin.h>

// Function Definitions
//
// Arguments    : const double x_data[]
//                int x_size
//                const array<double, 2U> &y
//                double z[3]
// Return Type  : void
//
namespace coder {
void trapz(const double x_data[], int x_size, const array<double, 2U> &y,
           double z[3])
{
  double c_data[4001];
  z[0] = 0.0;
  z[1] = 0.0;
  z[2] = 0.0;
  if (y.size(0) > 1) {
    double c1;
    int iy;
    int vectorUB;
    int vlen;
    if (x_size == 1) {
      vlen = y.size(0);
      for (int iac{0}; iac < vlen; iac++) {
        c_data[iac] = x_data[0];
      }
      c1 = 0.5 * x_data[0];
      c_data[0] = c1;
      c_data[y.size(0) - 1] = c1;
    } else {
      vlen = y.size(0);
      c_data[0] = 0.5 * (x_data[1] - x_data[0]);
      iy = (((y.size(0) - 2) / 2) << 1) + 2;
      vectorUB = iy - 2;
      for (int iac{2}; iac <= vectorUB; iac += 2) {
        _mm_storeu_pd(&c_data[iac - 1],
                      _mm_mul_pd(_mm_set1_pd(0.5),
                                 _mm_sub_pd(_mm_loadu_pd(&x_data[iac]),
                                            _mm_loadu_pd(&x_data[iac - 2]))));
      }
      for (int iac{iy}; iac < vlen; iac++) {
        c_data[iac - 1] = 0.5 * (x_data[iac] - x_data[iac - 2]);
      }
      c_data[y.size(0) - 1] =
          0.5 * (x_data[y.size(0) - 1] - x_data[y.size(0) - 2]);
    }
    z[0] = 0.0;
    z[1] = 0.0;
    z[2] = 0.0;
    iy = 0;
    vectorUB = (y.size(0) << 1) + 1;
    for (int iac{1}; vlen < 0 ? iac >= vectorUB : iac <= vectorUB;
         iac += vlen) {
      int i;
      c1 = 0.0;
      i = iac + y.size(0);
      for (int ia{iac}; ia < i; ia++) {
        c1 += y[ia - 1] * c_data[ia - iac];
      }
      z[iy] += c1;
      iy++;
    }
  }
}

} // namespace coder

//
// File trailer for trapz.cpp
//
// [EOF]
//
