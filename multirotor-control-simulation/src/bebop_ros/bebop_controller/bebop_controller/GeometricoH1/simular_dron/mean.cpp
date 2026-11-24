//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
// File: mean.cpp
//
// MATLAB Coder version            : 26.2
// C/C++ source code generated on  : 13-Nov-2026 11:31:47
//

// Include Files
#include "mean.h"
#include "rt_nonfinite.h"
#include "coder_array.h"

// Function Definitions
//
// Arguments    : const array<double, 2U> &x
//                double y[3]
// Return Type  : void
//
namespace coder {
void mean(const array<double, 2U> &x, double y[3])
{
  int firstBlockLength;
  int lastBlockLength;
  int nblocks;
  if (x.size(0) <= 1024) {
    firstBlockLength = x.size(0);
    lastBlockLength = 0;
    nblocks = 1;
  } else {
    firstBlockLength = 1024;
    nblocks = static_cast<unsigned short>(x.size(0)) >> 10;
    lastBlockLength = x.size(0) - (nblocks << 10);
    if (lastBlockLength > 0) {
      nblocks++;
    } else {
      lastBlockLength = 1024;
    }
  }
  for (int xi{0}; xi < 3; xi++) {
    int xpageoffset;
    xpageoffset = xi * x.size(0);
    y[xi] = x[xpageoffset];
    for (int k{2}; k <= firstBlockLength; k++) {
      y[xi] += x[(xpageoffset + k) - 1];
    }
    for (int k{2}; k <= nblocks; k++) {
      double bsum;
      int hi;
      int xblockoffset;
      xblockoffset = xpageoffset + ((k - 1) << 10);
      bsum = x[xblockoffset];
      if (k == nblocks) {
        hi = lastBlockLength;
      } else {
        hi = 1024;
      }
      for (int b_k{2}; b_k <= hi; b_k++) {
        bsum += x[(xblockoffset + b_k) - 1];
      }
      y[xi] += bsum;
    }
    y[xi] /= static_cast<double>(x.size(0));
  }
}

//
// Arguments    : const double x_data[]
//                int x_size
// Return Type  : double
//
double mean(const double x_data[], int x_size)
{
  double y;
  int firstBlockLength;
  int lastBlockLength;
  int nblocks;
  if (x_size <= 1024) {
    firstBlockLength = x_size;
    lastBlockLength = 0;
    nblocks = 1;
  } else {
    firstBlockLength = 1024;
    nblocks = static_cast<unsigned short>(x_size) >> 10;
    lastBlockLength = x_size - (nblocks << 10);
    if (lastBlockLength > 0) {
      nblocks++;
    } else {
      lastBlockLength = 1024;
    }
  }
  y = x_data[0];
  for (int k{2}; k <= firstBlockLength; k++) {
    y += x_data[k - 1];
  }
  for (int k{2}; k <= nblocks; k++) {
    double bsum;
    int hi;
    firstBlockLength = (k - 1) << 10;
    bsum = x_data[firstBlockLength];
    if (k == nblocks) {
      hi = lastBlockLength;
    } else {
      hi = 1024;
    }
    for (int b_k{2}; b_k <= hi; b_k++) {
      bsum += x_data[(firstBlockLength + b_k) - 1];
    }
    y += bsum;
  }
  y /= static_cast<double>(x_size);
  return y;
}

} // namespace coder

//
// File trailer for mean.cpp
//
// [EOF]
//
