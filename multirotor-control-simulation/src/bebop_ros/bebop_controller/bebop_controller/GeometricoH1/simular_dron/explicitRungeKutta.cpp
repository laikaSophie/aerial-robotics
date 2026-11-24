//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
// File: explicitRungeKutta.cpp
//
// MATLAB Coder version            : 26.2
// C/C++ source code generated on  : 13-Nov-2026 11:31:47
//

// Include Files
#include "explicitRungeKutta.h"
#include "rt_nonfinite.h"
#include <cmath>

// Function Definitions
//
// Arguments    : const double fE[13]
//                const double y[13]
//                const double ynew[13]
// Return Type  : double
//
namespace coder {
double maxScaledError(const double fE[13], const double y[13],
                      const double ynew[13])
{
  double mxerr;
  mxerr = 0.0;
  for (int k{0}; k < 13; k++) {
    double d1;
    double d2;
    double num;
    num = std::abs(fE[k]);
    d1 = std::abs(y[k]);
    d2 = std::abs(ynew[k]);
    if ((d1 > d2) || std::isnan(d2)) {
      if (d1 > 0.01) {
        num /= d1;
      } else {
        num /= 0.01;
      }
    } else if (d2 > 0.01) {
      num /= d2;
    } else {
      num /= 0.01;
    }
    if ((num > mxerr) || std::isnan(num)) {
      mxerr = num;
    }
  }
  return mxerr;
}

} // namespace coder

//
// File trailer for explicitRungeKutta.cpp
//
// [EOF]
//
