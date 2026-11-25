//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
// File: control_geometrico.cpp
//
// MATLAB Coder version            : 26.2
// C/C++ source code generated on  : 13-Nov-2026 12:00:35
//

// Include Files
#include "control_geometrico.h"
#include "dot.h"
#include "norm.h"
#include "rt_nonfinite.h"
#include <cmath>
#include <cstring>
#include <emmintrin.h>
//ESTA ES UNA VERSION CON MASA CONSTANTE QUE NO SE UTILIZA
// Function Definitions
//
// Parametros ajustados al Bebop de Gazebo (1.0 kg)
//
// Arguments    : double t
//                const double p[3]
//                const double v[3]
//                double q[4]
//                const double w[3]
//                boolean_T use_case_B
//                double *T
//                double tau[3]
// Return Type  : void
//
void control_geometrico(double t, const double p[3], const double v[3],
                        double q[4], const double w[3], boolean_T use_case_B,
                        double *T, double tau[3])
{
  static const double c_a[9]{0.06481, 0.0, 0.0, 0.0,    0.0884,
                             0.0,     0.0, 0.0, 0.06134};
  static const double d_a[9]{-3.1757, -0.0, -0.0, -0.0,   -4.3316,
                             -0.0,    -0.0, -0.0, -1.5335};
  static const double e_a[9]{0.8166, 0.0, 0.0, 0.0,   1.1138,
                             0.0,    0.0, 0.0, 0.5521};
  static const double dv[3]{0.0, 0.0, 9.81};
  static const signed char a[9]{5, 0, 0, 0, 5, 0, 0, 0, 15};
  static const signed char b_a[9]{4, 0, 0, 0, 4, 0, 0, 0, 8};
  static const signed char b[3]{0, 0, 1};
  double R[9];
  double Rd[9];
  double S_err[9];
  double b_R[9];
  double Fd[3];
  double ad[3];
  double b_p[3];
  double pd[3];
  double R_tmp;
  double b_R_tmp;
  double c_R_tmp;
  double d;
  double d1;
  double d_R_tmp;
  double e_R_tmp;
  double f_R_tmp;
  double m;
  double norm_Fd;
  int ad_tmp;
  int pd_tmp;
  //  Normalizacion y matriz de rotacion
  norm_Fd = std::fmax(coder::b_norm(q), 1.0E-9);
  q[0] /= norm_Fd;
  q[1] /= norm_Fd;
  q[2] /= norm_Fd;
  q[3] /= norm_Fd;
  R_tmp = q[3] * q[3];
  b_R_tmp = q[2] * q[2];
  R[0] = 1.0 - 2.0 * (b_R_tmp + R_tmp);
  norm_Fd = q[1] * q[2];
  c_R_tmp = q[0] * q[3];
  R[3] = 2.0 * (norm_Fd - c_R_tmp);
  d_R_tmp = q[1] * q[3];
  e_R_tmp = q[0] * q[2];
  R[6] = 2.0 * (d_R_tmp + e_R_tmp);
  R[1] = 2.0 * (norm_Fd + c_R_tmp);
  c_R_tmp = q[1] * q[1];
  R[4] = 1.0 - 2.0 * (c_R_tmp + R_tmp);
  norm_Fd = q[2] * q[3];
  f_R_tmp = q[0] * q[1];
  R[7] = 2.0 * (norm_Fd - f_R_tmp);
  R[2] = 2.0 * (d_R_tmp - e_R_tmp);
  R[5] = 2.0 * (norm_Fd + f_R_tmp);
  R[8] = 1.0 - 2.0 * (c_R_tmp + b_R_tmp);
  //  Trayectoria suave: despegue a 1.0 m y luego circulo
  if (t < 3.0) {
    pd[0] = 0.0;
    pd[1] = 0.0;
    pd[2] = std::fmin(1.0, 0.4 * t);
    tau[0] = 0.0;
    ad[0] = 0.0;
    tau[1] = 0.0;
    ad[1] = 0.0;
    tau[2] = 0.4;
    ad[2] = 0.0;
  } else {
    norm_Fd = 0.35 * (t - 3.0);
    c_R_tmp = std::cos(norm_Fd);
    norm_Fd = std::sin(norm_Fd);
    pd[0] = 1.2 * norm_Fd;
    pd[1] = 1.2 * (1.0 - c_R_tmp);
    pd[2] = 1.0;
    tau[0] = 0.42 * c_R_tmp;
    tau[1] = 0.42 * norm_Fd;
    tau[2] = 0.0;
    ad[0] = -0.14699999999999996 * norm_Fd;
    ad[1] = 0.14699999999999996 * c_R_tmp;
    ad[2] = 0.0;
  }
  //  Masa e inercia variables
  m = 0.19999999999999996 * (0.5 * (std::tanh((t - 8.0) / 0.25) + 1.0)) + 1.0;
  //  Fuerza deseada
  tau[0] = v[0] - tau[0];
  tau[1] = v[1] - tau[1];
  tau[2] = v[2] - tau[2];
  norm_Fd = p[0] - pd[0];
  c_R_tmp = p[1] - pd[1];
  f_R_tmp = p[2] - pd[2];
  for (int i{0}; i < 3; i++) {
    Fd[i] = (ad[i] + dv[i]) - ((static_cast<double>(a[i]) * norm_Fd +
                                static_cast<double>(a[i + 3]) * c_R_tmp) +
                               static_cast<double>(a[i + 6]) * f_R_tmp);
  }
  std::memset(&b_p[0], 0, 3U * sizeof(double));
  norm_Fd = b_p[0];
  c_R_tmp = b_p[1];
  f_R_tmp = b_p[2];
  for (int i{0}; i < 3; i++) {
    R_tmp = tau[i];
    norm_Fd += static_cast<double>(b_a[3 * i]) * R_tmp;
    c_R_tmp += static_cast<double>(b_a[3 * i + 1]) * R_tmp;
    f_R_tmp += static_cast<double>(b_a[3 * i + 2]) * R_tmp;
  }
  Fd[0] = m * (Fd[0] - norm_Fd);
  Fd[1] = m * (Fd[1] - c_R_tmp);
  Fd[2] = m * (Fd[2] - f_R_tmp);
  //  Actitud deseada Rd
  norm_Fd = coder::c_norm(Fd);
  if (norm_Fd < 1.0E-6) {
    pd[0] = 0.0;
    pd[1] = 0.0;
    pd[2] = 1.0;
  } else {
    pd[0] = Fd[0] / norm_Fd;
    pd[1] = Fd[1] / norm_Fd;
    pd[2] = Fd[2] / norm_Fd;
  }
  tau[0] = pd[1] * 0.0 - 0.0 * pd[2];
  norm_Fd = pd[0] * 0.0;
  tau[1] = pd[2] - norm_Fd;
  tau[2] = norm_Fd - pd[1];
  norm_Fd = coder::c_norm(tau);
  if (norm_Fd < 1.0E-6) {
    tau[0] = 0.0;
    tau[1] = 1.0;
    tau[2] = 0.0;
  } else {
    tau[0] /= norm_Fd;
    tau[1] /= norm_Fd;
    tau[2] /= norm_Fd;
  }
  Rd[0] = tau[1] * pd[2] - pd[1] * tau[2];
  Rd[1] = pd[0] * tau[2] - tau[0] * pd[2];
  Rd[2] = tau[0] * pd[1] - pd[0] * tau[1];
  Rd[3] = tau[0];
  Rd[6] = pd[0];
  Rd[4] = tau[1];
  Rd[7] = pd[1];
  Rd[5] = tau[2];
  Rd[8] = pd[2];
  //  Empuje colectivo T (Caso B vs Caso A)
  if (use_case_B) {
    std::memset(&ad[0], 0, 3U * sizeof(double));
    norm_Fd = ad[0];
    c_R_tmp = ad[1];
    f_R_tmp = ad[2];
    for (int i{0}; i < 3; i++) {
      ad_tmp = b[i];
      norm_Fd += R[3 * i] * static_cast<double>(ad_tmp);
      c_R_tmp += R[3 * i + 1] * static_cast<double>(ad_tmp);
      f_R_tmp += R[3 * i + 2] * static_cast<double>(ad_tmp);
    }
    ad[2] = f_R_tmp;
    ad[1] = c_R_tmp;
    ad[0] = norm_Fd;
    norm_Fd = coder::dot(Fd, ad);
  } else {
    norm_Fd = Fd[2];
  }
  *T = std::fmin(std::fmax(norm_Fd, 0.0), 32.9616);
  //  Error geometrico SO(3) y momentos tau
  for (int i{0}; i < 3; i++) {
    ad_tmp = 3 * i + 1;
    pd_tmp = 3 * i + 2;
    for (int i1{0}; i1 < 3; i1++) {
      int S_err_tmp;
      int i2;
      int i3;
      i2 = 3 * i1 + 1;
      i3 = 3 * i1 + 2;
      S_err_tmp = i1 + 3 * i;
      S_err[S_err_tmp] =
          (Rd[3 * i1] * R[3 * i] + Rd[i2] * R[ad_tmp]) + Rd[i3] * R[pd_tmp];
      b_R[S_err_tmp] =
          (R[3 * i1] * Rd[3 * i] + R[i2] * Rd[ad_tmp]) + R[i3] * Rd[pd_tmp];
    }
  }
  _mm_storeu_pd(&S_err[0],
                _mm_sub_pd(_mm_loadu_pd(&S_err[0]), _mm_loadu_pd(&b_R[0])));
  _mm_storeu_pd(&S_err[2],
                _mm_sub_pd(_mm_loadu_pd(&S_err[2]), _mm_loadu_pd(&b_R[2])));
  _mm_storeu_pd(&S_err[4],
                _mm_sub_pd(_mm_loadu_pd(&S_err[4]), _mm_loadu_pd(&b_R[4])));
  _mm_storeu_pd(&S_err[6],
                _mm_sub_pd(_mm_loadu_pd(&S_err[6]), _mm_loadu_pd(&b_R[6])));
  std::memset(&pd[0], 0, 3U * sizeof(double));
  ad[0] = 0.5 * S_err[5];
  ad[1] = 0.5 * S_err[6];
  ad[2] = 0.5 * S_err[1];
  std::memset(&tau[0], 0, 3U * sizeof(double));
  std::memset(&b_p[0], 0, 3U * sizeof(double));
  norm_Fd = pd[0];
  c_R_tmp = pd[1];
  f_R_tmp = pd[2];
  R_tmp = tau[0];
  b_R_tmp = tau[1];
  d_R_tmp = tau[2];
  e_R_tmp = b_p[0];
  d = b_p[1];
  d1 = b_p[2];
  for (int i{0}; i < 3; i++) {
    double d2;
    double d3;
    d2 = w[i];
    norm_Fd += c_a[3 * i] * m * d2;
    d3 = ad[i];
    R_tmp += d_a[3 * i] * d3;
    ad_tmp = 3 * i + 1;
    c_R_tmp += c_a[ad_tmp] * m * d2;
    b_R_tmp += d_a[ad_tmp] * d3;
    pd_tmp = 3 * i + 2;
    f_R_tmp += c_a[pd_tmp] * m * d2;
    d_R_tmp += d_a[pd_tmp] * d3;
    e_R_tmp += e_a[3 * i] * d2;
    d += e_a[ad_tmp] * d2;
    d1 += e_a[pd_tmp] * d2;
  }
  tau[0] = std::fmax(
      std::fmin((R_tmp - e_R_tmp) + (w[1] * f_R_tmp - c_R_tmp * w[2]), 1.5),
      -1.5);
  tau[1] = std::fmax(
      std::fmin((b_R_tmp - d) + (norm_Fd * w[2] - w[0] * f_R_tmp), 1.5), -1.5);
  tau[2] = std::fmax(
      std::fmin((d_R_tmp - d1) + (w[0] * c_R_tmp - norm_Fd * w[1]), 0.8), -0.8);
}

//
// File trailer for control_geometrico.cpp
//
// [EOF]
//
