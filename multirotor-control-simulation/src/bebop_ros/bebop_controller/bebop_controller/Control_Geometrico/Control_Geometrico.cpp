//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
// File: Control_Geometrico.cpp
//
// MATLAB Coder version            : 26.2
// C/C++ source code generated on  : 09-Nov-2026 12:28:48
//

// Include Files
#include "Control_Geometrico.h"
#include "eye.h"
#include "norm.h"
#include "rt_nonfinite.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <emmintrin.h>
//ESTE ES EL OFICIAL
// Function Definitions
//
// ========================================================================
//  PARAMETROS FISICOS
//  ========================================================================
//  PARAMETROS FISICOS Y GANANCIAS
//
// Arguments    : const double x[14]
//                const double pd[3]
//                const double vd[3]
//                const double ad[3]
//                double u[4]
//                double *dm
//                double info[17]
// Return Type  : void
//
void Control_Geometrico(const double x[14], const double pd[3],
                        const double vd[3], const double ad[3], double u[4],
                        double *dm, double info[17])
{
  static const double a[9]{ // Ganancia traslacional Dv -> amortiguamiento de posicion
      12.96*1.5, 0.0, 0.0,
      0.0, 12.96*1.5, 0.0,
      0.0, 0.0, 16.72*1.8
  };

  static const double b_a[9]{// Ganancia traslacional Kp -> correccion de posicion
      12.96*2, 0.0, 0.0,
      0.0, 12.96*2, 0.0,
      0.0, 0.0, 19.36*4
  };
  static const double c_a[9]{0.068337, 0.0, 0.0, 0.0,    0.089377,
                             0.0,     0.0, 0.0, 0.063869}; //Matriz de inercia J
                             
  static const double d_a[9]{ //Ganancias Rotacionales Kr -> correccion de actitud
      3.348513, 0.0, 0.0,
      0.0, 4.379473, 0.0,
      0.0, 0.0, 1.596725
  };

  static const double e_a[9]{ //Ganancias Rotacionales Dw -> amortiguamiento de actitud
      0.8610462*3, 0.0, 0.0,
      0.0, 1.1261502*3, 0.0,
      0.0, 0.0, 0.574821*3
  };
  static const signed char b[3]{0, 0, 1};
  __m128d r;
  double C[9];
  double Omega_hat[9];
  double Omega_hat_m[9];
  double Omega_hat_p[9];
  double Omega_hat_tmp[9];
  double R[9];
  double Rd[9];
  double Rdm[9];
  double Rdp[9];
  double Fd[3];
  double Fd_tmp[3];
  double b1d[3];
  double b2d[3];
  double b3[3];
  double b3d[3];
  double b_x[3];
  double eomega[3];
  double ev[3];
  double pdp_tmp[3];
  double tau[3];
  double R_tmp;
  double Ttemp;
  double b_R_tmp;
  double c_R_tmp;
  double d;
  double d1;
  double d2;
  double d3;
  double d_R_tmp;
  double e_R_tmp;
  double ep_idx_0;
  double ep_idx_1;
  double ep_idx_2;
  double f_R_tmp;
  double mhat_dot;
  int b3_tmp;
  int b_Omega_hat_tmp;
  constexpr double m_model = 4.0;
  constexpr double g = 9.81;
  mhat_dot = coder::b_norm(&x[6]);
  u[0] = x[6] / mhat_dot;
  u[1] = x[7] / mhat_dot;
  u[2] = x[8] / mhat_dot;
  u[3] = x[9] / mhat_dot;
  mhat_dot = coder::b_norm(u);
  u[0] /= mhat_dot;
  u[1] /= mhat_dot;
  u[2] /= mhat_dot;
  u[3] /= mhat_dot;
  R_tmp = u[3] * u[3];
  b_R_tmp = u[2] * u[2];
  R[0] = 1.0 - 2.0 * (b_R_tmp + R_tmp);
  mhat_dot = u[1] * u[2];
  c_R_tmp = u[0] * u[3];
  R[3] = 2.0 * (mhat_dot - c_R_tmp);
  d_R_tmp = u[1] * u[3];
  e_R_tmp = u[0] * u[2];
  R[6] = 2.0 * (d_R_tmp + e_R_tmp);
  R[1] = 2.0 * (mhat_dot + c_R_tmp);
  f_R_tmp = u[1] * u[1];
  R[4] = 1.0 - 2.0 * (f_R_tmp + R_tmp);
  mhat_dot = u[2] * u[3];
  c_R_tmp = u[0] * u[1];
  R[7] = 2.0 * (mhat_dot - c_R_tmp);
  R[2] = 2.0 * (d_R_tmp - e_R_tmp);
  R[5] = 2.0 * (mhat_dot + c_R_tmp);
  R[8] = 1.0 - 2.0 * (f_R_tmp + b_R_tmp);
  //  Errores
  //  Fuerza virtual
  ep_idx_0 = x[0] - pd[0];
  ev[0] = x[3] - vd[0];
  Fd_tmp[0] = ad[0] * x[13];
  ep_idx_1 = x[1] - pd[1];
  ev[1] = x[4] - vd[1];
  Fd_tmp[1] = ad[1] * x[13];
  ep_idx_2 = x[2] - pd[2];
  ev[2] = x[5] - vd[2];
  Fd_tmp[2] = x[13] * (ad[2] + 9.81);
  std::memset(&b3d[0], 0, 3U * sizeof(double));
  mhat_dot = b3d[0];
  c_R_tmp = b3d[1];
  R_tmp = b3d[2];
  for (int i{0}; i < 3; i++) {
    f_R_tmp = ev[i];
    mhat_dot += a[3 * i] * f_R_tmp;
    c_R_tmp += a[3 * i + 1] * f_R_tmp;
    R_tmp += a[3 * i + 2] * f_R_tmp;
    Fd[i] = Fd_tmp[i] - ((b_a[i] * ep_idx_0 + b_a[i + 3] * ep_idx_1) +
                         b_a[i + 6] * ep_idx_2);
  }
  Fd[0] -= mhat_dot;
  Fd[1] -= c_R_tmp;
  Fd[2] -= R_tmp;
  mhat_dot = std::fmax(coder::c_norm(Fd), 1.0E-10);
  b3d[0] = Fd[0] / mhat_dot;
  b3d[1] = Fd[1] / mhat_dot;
  b3d[2] = Fd[2] / mhat_dot;
  mhat_dot = b3d[1] * 0.0;
  c_R_tmp = 0.0 * b3d[2];
  b2d[0] = mhat_dot - c_R_tmp;
  R_tmp = b3d[0] * 0.0;
  b2d[1] = b3d[2] - R_tmp;
  b2d[2] = R_tmp - b3d[1];
  if (coder::c_norm(b2d) < 1.0E-8) {
    b2d[0] = mhat_dot - b3d[2];
    b2d[1] = c_R_tmp - R_tmp;
    b2d[2] = b3d[0] - mhat_dot;
  }
  mhat_dot = coder::c_norm(b2d);
  b2d[0] /= mhat_dot;
  b2d[1] /= mhat_dot;
  b2d[2] /= mhat_dot;
  b1d[0] = b2d[1] * b3d[2] - b3d[1] * b2d[2];
  b1d[1] = b3d[0] * b2d[2] - b2d[0] * b3d[2];
  b1d[2] = b2d[0] * b3d[1] - b3d[0] * b2d[1];
  mhat_dot = coder::c_norm(b1d);
  //  ------------------------------------------------------------------------
  //  VELOCIDAD ANGULAR DESEADA
  //  Se calcula Rd_dot mediante una derivada numerica sobre la trayectoria
  //  instantanea del sistema, no manteniendo p y v congelados.
  //  ------------------------------------------------------------------------
  //  Estimacion local de la aceleracion actual
  std::memset(&b3[0], 0, 3U * sizeof(double));
  R_tmp = b3[0];
  f_R_tmp = b3[1];
  b_R_tmp = b3[2];
  for (int i{0}; i < 3; i++) {
    c_R_tmp = b1d[i] / mhat_dot;
    b1d[i] = c_R_tmp;
    Rd[i] = c_R_tmp;
    Rd[i + 3] = b2d[i];
    Rd[i + 6] = b3d[i];
    b3_tmp = b[i];
    R_tmp += R[3 * i] * static_cast<double>(b3_tmp);
    f_R_tmp += R[3 * i + 1] * static_cast<double>(b3_tmp);
    b_R_tmp += R[3 * i + 2] * static_cast<double>(b3_tmp);
  }
  //  Estados adelantados y atrasados
  eomega[0] = 0.0001 * x[3];
  eomega[1] = 0.0001 * x[4];
  eomega[2] = 0.0001 * x[5];
  Ttemp = std::fmax((Fd[0] * R_tmp + Fd[1] * f_R_tmp) + Fd[2] * b_R_tmp, 0.0);
  //  Rd(t+h)
  d = 0.0001 * (Ttemp * R_tmp / 4.0);
  b3[0] = d;
  d1 = 0.0001 * vd[0];
  pdp_tmp[0] = d1;
  d2 = 5.0E-9 * ad[0];
  tau[0] = d2;
  d3 = 0.0001 * ad[0];
  Fd[0] = d3;
  b_x[0] = (x[0] + eomega[0]) - ((pd[0] + d1) + d2);
  b1d[0] = (x[3] + d) - (vd[0] + d3);
  d = 0.0001 * (Ttemp * f_R_tmp / m_model);
  b3[1] = d;
  d1 = 0.0001 * vd[1];
  pdp_tmp[1] = d1;
  d2 = 5.0E-9 * ad[1];
  tau[1] = d2;
  d3 = 0.0001 * ad[1];
  Fd[1] = d3;
  b_x[1] = (x[1] + eomega[1]) - ((pd[1] + d1) + d2);
  b1d[1] = (x[4] + d) - (vd[1] + d3);

  d = 0.0001 * ((Ttemp * b_R_tmp - m_model * g) / m_model);
  d1 = 0.0001 * vd[2];
  d2 = 5.0E-9 * ad[2];
  d3 = 0.0001 * ad[2];
  b1d[2] = (x[5] + d) - (vd[2] + d3);
  std::memset(&b3d[0], 0, 3U * sizeof(double));
  mhat_dot = b3d[0];
  c_R_tmp = b3d[1];
  R_tmp = b3d[2];
  f_R_tmp = b_x[0];
  b_R_tmp = b_x[1];
  d_R_tmp = (x[2] + eomega[2]) - ((pd[2] + d1) + d2);
  for (int i{0}; i < 3; i++) {
    e_R_tmp = b1d[i];
    mhat_dot += a[3 * i] * e_R_tmp;
    c_R_tmp += a[3 * i + 1] * e_R_tmp;
    R_tmp += a[3 * i + 2] * e_R_tmp;
    b3d[i] = Fd_tmp[i] -
             ((b_a[i] * f_R_tmp + b_a[i + 3] * b_R_tmp) + b_a[i + 6] * d_R_tmp);
  }
  b3d[0] -= mhat_dot;
  b3d[1] -= c_R_tmp;
  b3d[2] -= R_tmp;
  mhat_dot = std::fmax(coder::c_norm(b3d), 1.0E-10);
  b3d[0] /= mhat_dot;
  b3d[1] /= mhat_dot;
  b3d[2] /= mhat_dot;
  mhat_dot = b3d[1] * 0.0;
  c_R_tmp = 0.0 * b3d[2];
  b2d[0] = mhat_dot - c_R_tmp;
  R_tmp = b3d[0] * 0.0;
  b2d[1] = b3d[2] - R_tmp;
  b2d[2] = R_tmp - b3d[1];
  if (coder::c_norm(b2d) < 1.0E-8) {
    b2d[0] = mhat_dot - b3d[2];
    b2d[1] = c_R_tmp - R_tmp;
    b2d[2] = b3d[0] - mhat_dot;
  }
  mhat_dot = coder::c_norm(b2d);
  b2d[0] /= mhat_dot;
  b2d[1] /= mhat_dot;
  b2d[2] /= mhat_dot;
  b1d[0] = b2d[1] * b3d[2] - b3d[1] * b2d[2];
  b1d[1] = b3d[0] * b2d[2] - b2d[0] * b3d[2];
  b1d[2] = b2d[0] * b3d[1] - b3d[0] * b2d[1];
  mhat_dot = coder::c_norm(b1d);
  //  Rd(t-h)
  Rdp[0] = b1d[0] / mhat_dot;
  Rdp[3] = b2d[0];
  Rdp[6] = b3d[0];
  pdp_tmp[0] = (x[0] - eomega[0]) - ((pd[0] - pdp_tmp[0]) + tau[0]);
  b3[0] = (x[3] - b3[0]) - (vd[0] - Fd[0]);
  Rdp[1] = b1d[1] / mhat_dot;
  Rdp[4] = b2d[1];
  Rdp[7] = b3d[1];
  pdp_tmp[1] = (x[1] - eomega[1]) - ((pd[1] - pdp_tmp[1]) + tau[1]);
  b3[1] = (x[4] - b3[1]) - (vd[1] - Fd[1]);
  Rdp[2] = b1d[2] / mhat_dot;
  Rdp[5] = b2d[2];
  Rdp[8] = b3d[2];
  b3[2] = (x[5] - d) - (vd[2] - d3);
  std::memset(&b3d[0], 0, 3U * sizeof(double));
  R_tmp = b3d[0];
  f_R_tmp = b3d[1];
  b_R_tmp = b3d[2];
  d_R_tmp = pdp_tmp[0];
  e_R_tmp = pdp_tmp[1];
  mhat_dot = (x[2] - eomega[2]) - ((pd[2] - d1) + d2);
  for (int i{0}; i < 3; i++) {
    c_R_tmp = b3[i];
    R_tmp += a[3 * i] * c_R_tmp;
    f_R_tmp += a[3 * i + 1] * c_R_tmp;
    b_R_tmp += a[3 * i + 2] * c_R_tmp;
    b3d[i] = Fd_tmp[i] - ((b_a[i] * d_R_tmp + b_a[i + 3] * e_R_tmp) +
                          b_a[i + 6] * mhat_dot);
  }
  b3d[0] -= R_tmp;
  b3d[1] -= f_R_tmp;
  b3d[2] -= b_R_tmp;
  mhat_dot = std::fmax(coder::c_norm(b3d), 1.0E-10);
  b3d[0] /= mhat_dot;
  b3d[1] /= mhat_dot;
  b3d[2] /= mhat_dot;
  mhat_dot = b3d[1] * 0.0;
  c_R_tmp = 0.0 * b3d[2];
  b2d[0] = mhat_dot - c_R_tmp;
  R_tmp = b3d[0] * 0.0;
  b2d[1] = b3d[2] - R_tmp;
  b2d[2] = R_tmp - b3d[1];
  if (coder::c_norm(b2d) < 1.0E-8) {
    b2d[0] = mhat_dot - b3d[2];
    b2d[1] = c_R_tmp - R_tmp;
    b2d[2] = b3d[0] - mhat_dot;
  }
  mhat_dot = coder::c_norm(b2d);
  b2d[0] /= mhat_dot;
  b2d[1] /= mhat_dot;
  b2d[2] /= mhat_dot;
  b1d[0] = b2d[1] * b3d[2] - b3d[1] * b2d[2];
  b1d[1] = b3d[0] * b2d[2] - b2d[0] * b3d[2];
  b1d[2] = b2d[0] * b3d[1] - b3d[0] * b2d[1];
  mhat_dot = coder::c_norm(b1d);
  //  Rd_dot
  //  Omega_d en el marco deseado
  for (int i{0}; i < 3; i++) {
    c_R_tmp = b1d[i] / mhat_dot;
    b1d[i] = c_R_tmp;
    Rdm[i] = c_R_tmp;
    Rdm[i + 3] = b2d[i];
    Rdm[i + 6] = b3d[i];
    Omega_hat_tmp[3 * i] = Rd[i];
    Omega_hat_tmp[3 * i + 1] = Rd[i + 3];
    Omega_hat_tmp[3 * i + 2] = Rd[i + 6];
  }
  r = _mm_set1_pd(0.0002);
  _mm_storeu_pd(
      &C[0],
      _mm_div_pd(_mm_sub_pd(_mm_loadu_pd(&Rdp[0]), _mm_loadu_pd(&Rdm[0])), r));
  _mm_storeu_pd(
      &C[2],
      _mm_div_pd(_mm_sub_pd(_mm_loadu_pd(&Rdp[2]), _mm_loadu_pd(&Rdm[2])), r));
  _mm_storeu_pd(
      &C[4],
      _mm_div_pd(_mm_sub_pd(_mm_loadu_pd(&Rdp[4]), _mm_loadu_pd(&Rdm[4])), r));
  _mm_storeu_pd(
      &C[6],
      _mm_div_pd(_mm_sub_pd(_mm_loadu_pd(&Rdp[6]), _mm_loadu_pd(&Rdm[6])), r));
  C[8] = (Rdp[8] - Rdm[8]) / 0.0002;
  std::memset(&Omega_hat[0], 0, 9U * sizeof(double));
  for (int b_i{0}; b_i < 3; b_i++) {
    mhat_dot = Omega_hat[3 * b_i];
    b3_tmp = 3 * b_i + 1;
    b_Omega_hat_tmp = 3 * b_i + 2;
    for (int i{0}; i < 3; i++) {
      c_R_tmp = C[i + 3 * b_i];
      mhat_dot += Omega_hat_tmp[3 * i] * c_R_tmp;
      Omega_hat[b3_tmp] += Omega_hat_tmp[3 * i + 1] * c_R_tmp;
      Omega_hat[b_Omega_hat_tmp] += Omega_hat_tmp[3 * i + 2] * c_R_tmp;
    }
    Omega_hat[3 * b_i] = mhat_dot;
  }
  for (int i{0}; i < 3; i++) {
    C[3 * i] = 0.5 * (Omega_hat[3 * i] - Omega_hat[i]);
    b3_tmp = 3 * i + 1;
    C[b3_tmp] = 0.5 * (Omega_hat[b3_tmp] - Omega_hat[i + 3]);
    b3_tmp = 3 * i + 2;
    C[b3_tmp] = 0.5 * (Omega_hat[b3_tmp] - Omega_hat[i + 6]);
  }
  _mm_storeu_pd(&Omega_hat[0], _mm_loadu_pd(&C[0]));
  r = _mm_set1_pd(0.0001);
  _mm_storeu_pd(
      &C[0],
      _mm_div_pd(_mm_sub_pd(_mm_loadu_pd(&Rdp[0]), _mm_loadu_pd(&Rd[0])), r));
  _mm_storeu_pd(&Omega_hat[2], _mm_loadu_pd(&C[2]));
  _mm_storeu_pd(
      &C[2],
      _mm_div_pd(_mm_sub_pd(_mm_loadu_pd(&Rdp[2]), _mm_loadu_pd(&Rd[2])), r));
  _mm_storeu_pd(&Omega_hat[4], _mm_loadu_pd(&C[4]));
  _mm_storeu_pd(
      &C[4],
      _mm_div_pd(_mm_sub_pd(_mm_loadu_pd(&Rdp[4]), _mm_loadu_pd(&Rd[4])), r));
  _mm_storeu_pd(&Omega_hat[6], _mm_loadu_pd(&C[6]));
  _mm_storeu_pd(
      &C[6],
      _mm_div_pd(_mm_sub_pd(_mm_loadu_pd(&Rdp[6]), _mm_loadu_pd(&Rd[6])), r));
  C[8] = (Rdp[8] - Rd[8]) / 0.0001;
  for (int i{0}; i < 3; i++) {
    mhat_dot = C[3 * i];
    c_R_tmp = C[3 * i + 1];
    R_tmp = C[3 * i + 2];
    for (int b_i{0}; b_i < 3; b_i++) {
      Omega_hat_p[b_i + 3 * i] =
          (Rdp[3 * b_i] * mhat_dot + Rdp[3 * b_i + 1] * c_R_tmp) +
          Rdp[3 * b_i + 2] * R_tmp;
    }
  }
  for (int i{0}; i < 3; i++) {
    C[3 * i] = 0.5 * (Omega_hat_p[3 * i] - Omega_hat_p[i]);
    b3_tmp = 3 * i + 1;
    C[b3_tmp] = 0.5 * (Omega_hat_p[b3_tmp] - Omega_hat_p[i + 3]);
    b3_tmp = 3 * i + 2;
    C[b3_tmp] = 0.5 * (Omega_hat_p[b3_tmp] - Omega_hat_p[i + 6]);
  }
  _mm_storeu_pd(&Omega_hat_p[0], _mm_loadu_pd(&C[0]));
  _mm_storeu_pd(
      &C[0],
      _mm_div_pd(_mm_sub_pd(_mm_loadu_pd(&Rd[0]), _mm_loadu_pd(&Rdm[0])), r));
  _mm_storeu_pd(&Omega_hat_p[2], _mm_loadu_pd(&C[2]));
  _mm_storeu_pd(
      &C[2],
      _mm_div_pd(_mm_sub_pd(_mm_loadu_pd(&Rd[2]), _mm_loadu_pd(&Rdm[2])), r));
  _mm_storeu_pd(&Omega_hat_p[4], _mm_loadu_pd(&C[4]));
  _mm_storeu_pd(
      &C[4],
      _mm_div_pd(_mm_sub_pd(_mm_loadu_pd(&Rd[4]), _mm_loadu_pd(&Rdm[4])), r));
  _mm_storeu_pd(&Omega_hat_p[6], _mm_loadu_pd(&C[6]));
  _mm_storeu_pd(
      &C[6],
      _mm_div_pd(_mm_sub_pd(_mm_loadu_pd(&Rd[6]), _mm_loadu_pd(&Rdm[6])), r));
  C[8] = (Rd[8] - Rdm[8]) / 0.0001;
  for (int i{0}; i < 3; i++) {
    mhat_dot = C[3 * i];
    c_R_tmp = C[3 * i + 1];
    R_tmp = C[3 * i + 2];
    for (int b_i{0}; b_i < 3; b_i++) {
      Omega_hat_m[b_i + 3 * i] =
          (Rdm[3 * b_i] * mhat_dot + Rdm[3 * b_i + 1] * c_R_tmp) +
          Rdm[3 * b_i + 2] * R_tmp;
    }
  }
  for (int i{0}; i < 3; i++) {
    C[3 * i] = 0.5 * (Omega_hat_m[3 * i] - Omega_hat_m[i]);
    b3_tmp = 3 * i + 1;
    C[b3_tmp] = 0.5 * (Omega_hat_m[b3_tmp] - Omega_hat_m[i + 3]);
    b3_tmp = 3 * i + 2;
    C[b3_tmp] = 0.5 * (Omega_hat_m[b3_tmp] - Omega_hat_m[i + 6]);
  }
  std::copy(&C[0], &C[9], &Omega_hat_m[0]);
  b_x[0] = Omega_hat[5];
  b_x[1] = Omega_hat[6];
  b_x[2] = Omega_hat[1];
  std::memset(&b3d[0], 0, 3U * sizeof(double));
  //  ERROR GEOMETRICO DE ACTITUD
  //  Rotacion relativa entre actitud deseada y real
  std::memset(&Rdm[0], 0, 9U * sizeof(double));
  for (int i{0}; i < 3; i++) {
    mhat_dot = Rdm[3 * i];
    c_R_tmp = Rd[3 * i];
    R_tmp = b_x[i];
    b3_tmp = 3 * i + 1;
    b_Omega_hat_tmp = 3 * i + 2;
    for (int b_i{0}; b_i < 3; b_i++) {
      int i1;
      int i2;
      int i3;
      i1 = b_i + 3 * i;
      f_R_tmp = R[i1];
      mhat_dot += Omega_hat_tmp[3 * b_i] * f_R_tmp;
      i2 = 3 * b_i + 1;
      Rdm[b3_tmp] += Omega_hat_tmp[i2] * f_R_tmp;
      i3 = 3 * b_i + 2;
      b_R_tmp = (R[3 * b_i] * c_R_tmp + R[i2] * Rd[b3_tmp]) +
                R[i3] * Rd[b_Omega_hat_tmp];
      Rdm[b_Omega_hat_tmp] += Omega_hat_tmp[i3] * f_R_tmp;
      C[i1] = b_R_tmp;
      b3d[b_i] += b_R_tmp * R_tmp;
    }
    Rdm[3 * i] = mhat_dot;
  }
  std::memset(&pdp_tmp[0], 0, 3U * sizeof(double));
  b_R_tmp = pdp_tmp[0];
  d_R_tmp = pdp_tmp[1];
  e_R_tmp = pdp_tmp[2];
  for (int i{0}; i < 3; i++) {
    mhat_dot = x[i + 10];
    eomega[i] = mhat_dot - b3d[i];
    Rdp[3 * i] = 0.5 * (Rdm[3 * i] - Rdm[i]);
    b_R_tmp += c_a[3 * i] * mhat_dot;
    b3_tmp = 3 * i + 1;
    Rdp[b3_tmp] = 0.5 * (Rdm[b3_tmp] - Rdm[i + 3]);
    d_R_tmp += c_a[b3_tmp] * mhat_dot;
    b3_tmp = 3 * i + 2;
    Rdp[b3_tmp] = 0.5 * (Rdm[b3_tmp] - Rdm[i + 6]);
    e_R_tmp += c_a[b3_tmp] * mhat_dot;
  }
  Fd[0] = Rdp[5];
  Fd[1] = Rdp[6];
  Fd[2] = Rdp[1];
  Fd_tmp[0] = (Omega_hat_p[5] - Omega_hat_m[5]) / 0.0002;
  Fd_tmp[1] = (Omega_hat_p[6] - Omega_hat_m[6]) / 0.0002;
  Fd_tmp[2] = (Omega_hat_p[1] - Omega_hat_m[1]) / 0.0002;
  b2d[0] = -(b3d[2] * x[11] - b3d[1] * x[12]);
  b2d[1] = -(b3d[0] * x[12] - b3d[2] * x[10]);
  b2d[2] = -(b3d[1] * x[10] - b3d[0] * x[11]);
  std::memset(&b_x[0], 0, 3U * sizeof(double));
  mhat_dot = b_x[0];
  c_R_tmp = b_x[1];
  R_tmp = b_x[2];
  for (int i{0}; i < 3; i++) {
    f_R_tmp = Fd_tmp[i];
    mhat_dot += C[3 * i] * f_R_tmp;
    c_R_tmp += C[3 * i + 1] * f_R_tmp;
    R_tmp += C[3 * i + 2] * f_R_tmp;
  }
  b2d[0] += mhat_dot;
  b2d[1] += c_R_tmp;
  b2d[2] += R_tmp;
  b_x[0] = e_R_tmp * x[11] - d_R_tmp * x[12];
  b_x[1] = b_R_tmp * x[12] - e_R_tmp * x[10];
  b_x[2] = d_R_tmp * x[10] - b_R_tmp * x[11];
  std::memset(&b3d[0], 0, 3U * sizeof(double));
  mhat_dot = b3d[0];
  c_R_tmp = b3d[1];
  R_tmp = b3d[2];
  for (int i{0}; i < 3; i++) {
    f_R_tmp = b2d[i];
    mhat_dot += c_a[3 * i] * f_R_tmp;
    c_R_tmp += c_a[3 * i + 1] * f_R_tmp;
    R_tmp += c_a[3 * i + 2] * f_R_tmp;
  }
  b3d[2] = R_tmp;
  b3d[1] = c_R_tmp;
  b3d[0] = mhat_dot;
  mhat_dot = Rdp[5];
  c_R_tmp = Rdp[6];
  R_tmp = Rdp[1];
  for (int i{0}; i < 3; i++) {
    tau[i] = (b_x[i] + b3d[i]) -
             ((d_a[i] * mhat_dot + d_a[i + 3] * c_R_tmp) + d_a[i + 6] * R_tmp);
  }
  std::memset(&b3d[0], 0, 3U * sizeof(double));
  mhat_dot = b3d[0];
  c_R_tmp = b3d[1];
  R_tmp = b3d[2];
  for (int i{0}; i < 3; i++) {
    f_R_tmp = eomega[i];
    mhat_dot += e_a[3 * i] * f_R_tmp;
    c_R_tmp += e_a[3 * i + 1] * f_R_tmp;
    R_tmp += e_a[3 * i + 2] * f_R_tmp;
  }
  //  ADAPTACION DE MASA
  tau[0] -= mhat_dot;
  tau[1] -= c_R_tmp;
  tau[2] -= R_tmp;
  mhat_dot = -0.05 * ((ev[0] * ad[0] + ev[1] * ad[1]) + ev[2] * (ad[2] + 9.81));
  //  Proyeccion en los limites
  if (((x[13] <= 1.0) && (mhat_dot < 0.0)) ||
      ((x[13] >= 10.0) && (mhat_dot > 0.0))) {
    mhat_dot = 0.0;
  }
  //  SALIDAS DEL CONTROLADOR
  u[0] = Ttemp;
  u[1] = tau[0];
  u[2] = tau[1];
  u[3] = tau[2];
  *dm = mhat_dot;
  coder::eye(Rdp);
  _mm_storeu_pd(&Rdp[0],
                _mm_sub_pd(_mm_loadu_pd(&Rdp[0]), _mm_loadu_pd(&Rdm[0])));
  _mm_storeu_pd(&Rdp[2],
                _mm_sub_pd(_mm_loadu_pd(&Rdp[2]), _mm_loadu_pd(&Rdm[2])));
  _mm_storeu_pd(&Rdp[4],
                _mm_sub_pd(_mm_loadu_pd(&Rdp[4]), _mm_loadu_pd(&Rdm[4])));
  _mm_storeu_pd(&Rdp[6],
                _mm_sub_pd(_mm_loadu_pd(&Rdp[6]), _mm_loadu_pd(&Rdm[6])));
  Rdp[8] -= Rdm[8];
  info[13] = Ttemp;
  info[0] = ep_idx_0;
  info[3] = ev[0];
  info[6] = Fd[0];
  info[9] = eomega[0];
  info[14] = tau[0];
  info[1] = ep_idx_1;
  info[4] = ev[1];
  info[7] = Fd[1];
  info[10] = eomega[1];
  info[15] = tau[1];
  info[2] = ep_idx_2;
  info[5] = ev[2];
  info[8] = Fd[2];
  info[11] = eomega[2];
  info[16] = tau[2];
  info[12] = 0.5 * ((Rdp[0] + Rdp[4]) + Rdp[8]);
}

//
// File trailer for Control_Geometrico.cpp
//
// [EOF]
//
