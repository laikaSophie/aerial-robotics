//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
// File: simular_dron.cpp
//
// MATLAB Coder version            : 26.2
// C/C++ source code generated on  : 13-Nov-2026 11:31:47
//

// Include Files
#include "simular_dron.h"
#include "abs.h"
#include "atan2.h"
#include "dot.h"
#include "mean.h"
#include "minOrMax.h"
#include "mldivide.h"
#include "norm.h"
#include "ode45.h"
#include "rt_nonfinite.h"
#include "simular_dron_data.h"
#include "simular_dron_initialize.h"
#include "simular_dron_types.h"
#include "trapz.h"
#include "coder_array.h"
#include "omp.h"
#include <cmath>
#include <cstring>
#include <emmintrin.h>

// Variable Definitions
static const signed char iv1[9]{4, 0, 0, 0, 4, 0, 0, 0, 7};

static const double dv8[9]{3.2, 0.0, 0.0, 0.0, 3.2, 0.0, 0.0, 0.0, 4.5};

static const double dv9[9]{0.06481, 0.0, 0.0, 0.0,    0.0884,
                           0.0,     0.0, 0.0, 0.06134};

static const double dv10[9]{-5.0, -0.0, -0.0, -0.0, -5.0,
                            -0.0, -0.0, -0.0, -2.5};

static const double dv11[9]{0.8, 0.0, 0.0, 0.0, 0.8, 0.0, 0.0, 0.0, 0.6};

static const double dv12[3]{0.0, 0.0, -9.81};

// Function Declarations
static int b_evaluate_history(
    const double t_data[], int t_size, const coder::array<double, 2U> &X,
    coder::array<double, 2U> &S_pd, coder::array<double, 2U> &S_ep,
    double S_T_data[], double S_mass_data[], coder::array<double, 2U> &S_tau,
    coder::array<double, 2U> &S_euler, double S_eRnorm_data[], int &S_mass_size,
    int &S_eRnorm_size);

static int evaluate_history(
    const double t_data[], int t_size, const coder::array<double, 2U> &X,
    coder::array<double, 2U> &S_pd, coder::array<double, 2U> &S_ep,
    double S_T_data[], double S_mass_data[], coder::array<double, 2U> &S_tau,
    coder::array<double, 2U> &S_euler, double S_eRnorm_data[], int &S_mass_size,
    int &S_eRnorm_size);

static void normalize_quat_rows(const coder::array<double, 2U> &Q,
                                coder::array<double, 2U> &Qn);

// Function Definitions
//
// Arguments    : const double t_data[]
//                int t_size
//                const coder::array<double, 2U> &X
//                coder::array<double, 2U> &S_pd
//                coder::array<double, 2U> &S_ep
//                double S_T_data[]
//                double S_mass_data[]
//                coder::array<double, 2U> &S_tau
//                coder::array<double, 2U> &S_euler
//                double S_eRnorm_data[]
//                int &S_mass_size
//                int &S_eRnorm_size
// Return Type  : int
//
static int b_evaluate_history(
    const double t_data[], int t_size, const coder::array<double, 2U> &X,
    coder::array<double, 2U> &S_pd, coder::array<double, 2U> &S_ep,
    double S_T_data[], double S_mass_data[], coder::array<double, 2U> &S_tau,
    coder::array<double, 2U> &S_euler, double S_eRnorm_data[], int &S_mass_size,
    int &S_eRnorm_size)
{
  static const signed char b_b[3]{0, 0, 1};
  static const signed char b_varargin_2[3]{-2, -2, -1};
  static const signed char varargin_2[3]{2, 2, 1};
  double b_R[9];
  double b_Rd[9];
  double a[3];
  double b2d_raw[3];
  double b3d[3];
  double tau[3];
  int S_T_size;
  int loop_ub;
  S_pd.set_size(t_size, 3);
  loop_ub = t_size * 3;
  for (int k{0}; k < loop_ub; k++) {
    S_pd[k] = 0.0;
  }
  S_ep.set_size(t_size, 3);
  for (int k{0}; k < loop_ub; k++) {
    S_ep[k] = 0.0;
  }
  S_T_size = t_size;
  S_mass_size = t_size;
  if (t_size - 1 >= 0) {
    std::memset(&S_T_data[0], 0,
                static_cast<unsigned int>(t_size) * sizeof(double));
    std::memset(&S_mass_data[0], 0,
                static_cast<unsigned int>(t_size) * sizeof(double));
  }
  S_tau.set_size(t_size, 3);
  for (int k{0}; k < loop_ub; k++) {
    S_tau[k] = 0.0;
  }
  S_euler.set_size(t_size, 3);
  for (int k{0}; k < loop_ub; k++) {
    S_euler[k] = 0.0;
  }
  S_eRnorm_size = t_size;
  for (int i{0}; i < t_size; i++) {
    double R[9];
    double Rd[9];
    double b_X[4];
    double Fd[3];
    double Fd_tmp[3];
    double c_X[3];
    double pd[3];
    double R_tmp;
    double b;
    double b_R_tmp;
    double c_R_tmp;
    double d_R_tmp;
    double e_R_tmp;
    double m;
    double n;
    double q_idx_0;
    double q_idx_1;
    double q_idx_2;
    double q_idx_3;
    double yaw;
    int X_tmp;
    int b_X_tmp;
    int c_X_tmp;
    loop_ub = i + X.size(0) * 6;
    b_X[0] = X[loop_ub];
    X_tmp = i + X.size(0) * 7;
    b_X[1] = X[X_tmp];
    b_X_tmp = i + X.size(0) * 8;
    b_X[2] = X[b_X_tmp];
    c_X_tmp = i + X.size(0) * 9;
    b_X[3] = X[c_X_tmp];
    n = coder::b_norm(b_X);
    if (n < 1.0E-9) {
      q_idx_0 = 1.0;
      q_idx_1 = 0.0;
      q_idx_2 = 0.0;
      q_idx_3 = 0.0;
    } else {
      q_idx_0 = X[loop_ub] / n;
      q_idx_1 = X[X_tmp] / n;
      q_idx_2 = X[b_X_tmp] / n;
      q_idx_3 = X[c_X_tmp] / n;
    }
    R_tmp = q_idx_3 * q_idx_3;
    b_R_tmp = q_idx_2 * q_idx_2;
    R[0] = 1.0 - 2.0 * (b_R_tmp + R_tmp);
    yaw = q_idx_1 * q_idx_2;
    n = q_idx_0 * q_idx_3;
    R[3] = 2.0 * (yaw - n);
    c_R_tmp = q_idx_1 * q_idx_3;
    d_R_tmp = q_idx_0 * q_idx_2;
    R[6] = 2.0 * (c_R_tmp + d_R_tmp);
    R[1] = 2.0 * (yaw + n);
    e_R_tmp = q_idx_1 * q_idx_1;
    R[4] = 1.0 - 2.0 * (e_R_tmp + R_tmp);
    n = q_idx_2 * q_idx_3;
    yaw = q_idx_0 * q_idx_1;
    R[7] = 2.0 * (n - yaw);
    R[2] = 2.0 * (c_R_tmp - d_R_tmp);
    R[5] = 2.0 * (n + yaw);
    R[8] = 1.0 - 2.0 * (e_R_tmp + b_R_tmp);
    //  Trayectoria circular/helicoidal suave de prueba
    yaw = t_data[i];
    n = 0.5 * yaw;
    q_idx_3 = std::cos(n);
    n = std::sin(n);
    pd[0] = 1.5 * n;
    pd[1] = 1.5 * (1.0 - q_idx_3);
    pd[2] = 0.1 * yaw + 1.0;
    //  Transicion suave tipo sigmoide/tangente hiperbolica
    m = 0.5 * (std::tanh((yaw - 8.0) / 0.25) + 1.0) + 5.0;
    b = m / 5.0;
    b3d[0] = -0.375 * n;
    b3d[1] = 0.375 * q_idx_3;
    b3d[2] = 9.81;
    std::memset(&a[0], 0, 3U * sizeof(double));
    c_X[0] = 0.75 * q_idx_3;
    c_X[1] = 0.75 * n;
    c_X[2] = 0.1;
    yaw = a[0];
    n = a[1];
    q_idx_3 = a[2];
    for (int k{0}; k < 3; k++) {
      R_tmp = X[i + X.size(0) * k] - pd[k];
      Fd_tmp[k] = R_tmp;
      yaw += static_cast<double>(iv1[3 * k]) * R_tmp;
      n += static_cast<double>(iv1[3 * k + 1]) * R_tmp;
      q_idx_3 += static_cast<double>(iv1[3 * k + 2]) * R_tmp;
      c_X[k] = X[i + X.size(0) * (k + 3)] - c_X[k];
    }
    a[2] = q_idx_3;
    a[1] = n;
    a[0] = yaw;
    yaw = c_X[0];
    n = c_X[1];
    R_tmp = c_X[2];
    for (int k{0}; k < 3; k++) {
      Fd[k] = m * ((b3d[k] - a[k]) -
                   ((dv8[k] * yaw + dv8[k + 3] * n) + dv8[k + 6] * R_tmp));
    }
    n = coder::c_norm(Fd);
    if (n < 1.0E-6) {
      b3d[0] = 0.0;
      b3d[1] = 0.0;
      b3d[2] = 1.0;
    } else {
      b3d[0] = Fd[0] / n;
      b3d[1] = Fd[1] / n;
      b3d[2] = Fd[2] / n;
    }
    b2d_raw[0] = b3d[1] * 0.0 - 0.0 * b3d[2];
    n = b3d[0] * 0.0;
    b2d_raw[1] = b3d[2] - n;
    b2d_raw[2] = n - b3d[1];
    n = coder::c_norm(b2d_raw);
    if (n < 1.0E-6) {
      b2d_raw[0] = 0.0;
      b2d_raw[1] = 1.0;
      b2d_raw[2] = 0.0;
    } else {
      b2d_raw[0] /= n;
      b2d_raw[1] /= n;
      b2d_raw[2] /= n;
    }
    Rd[0] = b2d_raw[1] * b3d[2] - b3d[1] * b2d_raw[2];
    Rd[1] = b3d[0] * b2d_raw[2] - b2d_raw[0] * b3d[2];
    Rd[2] = b2d_raw[0] * b3d[1] - b3d[0] * b2d_raw[1];
    Rd[3] = b2d_raw[0];
    Rd[6] = b3d[0];
    Rd[4] = b2d_raw[1];
    Rd[7] = b3d[1];
    Rd[5] = b2d_raw[2];
    Rd[8] = b3d[2];
    for (int k{0}; k < 3; k++) {
      loop_ub = 3 * k + 1;
      X_tmp = 3 * k + 2;
      for (int b_i{0}; b_i < 3; b_i++) {
        int Rd_tmp;
        b_X_tmp = 3 * b_i + 1;
        c_X_tmp = 3 * b_i + 2;
        Rd_tmp = b_i + 3 * k;
        b_Rd[Rd_tmp] = (Rd[3 * b_i] * R[3 * k] + Rd[b_X_tmp] * R[loop_ub]) +
                       Rd[c_X_tmp] * R[X_tmp];
        b_R[Rd_tmp] = (R[3 * b_i] * Rd[3 * k] + R[b_X_tmp] * Rd[loop_ub]) +
                      R[c_X_tmp] * Rd[X_tmp];
      }
    }
    _mm_storeu_pd(&b_Rd[0],
                  _mm_sub_pd(_mm_loadu_pd(&b_Rd[0]), _mm_loadu_pd(&b_R[0])));
    _mm_storeu_pd(&b_Rd[2],
                  _mm_sub_pd(_mm_loadu_pd(&b_Rd[2]), _mm_loadu_pd(&b_R[2])));
    _mm_storeu_pd(&b_Rd[4],
                  _mm_sub_pd(_mm_loadu_pd(&b_Rd[4]), _mm_loadu_pd(&b_R[4])));
    _mm_storeu_pd(&b_Rd[6],
                  _mm_sub_pd(_mm_loadu_pd(&b_Rd[6]), _mm_loadu_pd(&b_R[6])));
    b2d_raw[0] = 0.5 * b_Rd[5];
    b2d_raw[1] = 0.5 * b_Rd[6];
    b2d_raw[2] = 0.5 * b_Rd[1];
    std::memset(&b3d[0], 0, 3U * sizeof(double));
    std::memset(&tau[0], 0, 3U * sizeof(double));
    std::memset(&a[0], 0, 3U * sizeof(double));
    b_R_tmp = b3d[0];
    c_R_tmp = b3d[1];
    d_R_tmp = b3d[2];
    yaw = tau[0];
    n = tau[1];
    q_idx_3 = tau[2];
    R_tmp = a[0];
    e_R_tmp = a[1];
    q_idx_2 = a[2];
    for (int k{0}; k < 3; k++) {
      q_idx_0 = X[i + X.size(0) * (k + 10)];
      b_R_tmp += dv9[3 * k] * b * q_idx_0;
      q_idx_1 = b2d_raw[k];
      yaw += dv10[3 * k] * q_idx_1;
      R_tmp += dv11[3 * k] * q_idx_0;
      loop_ub = 3 * k + 1;
      c_R_tmp += dv9[loop_ub] * b * q_idx_0;
      n += dv10[loop_ub] * q_idx_1;
      e_R_tmp += dv11[loop_ub] * q_idx_0;
      loop_ub = 3 * k + 2;
      d_R_tmp += dv9[loop_ub] * b * q_idx_0;
      q_idx_3 += dv10[loop_ub] * q_idx_1;
      q_idx_2 += dv11[loop_ub] * q_idx_0;
    }
    a[2] = q_idx_2;
    a[1] = e_R_tmp;
    a[0] = R_tmp;
    tau[2] = q_idx_3;
    tau[1] = n;
    tau[0] = yaw;
    yaw = X[i + X.size(0) * 11];
    n = X[i + X.size(0) * 12];
    c_X[0] = yaw * d_R_tmp - c_R_tmp * n;
    q_idx_3 = X[i + X.size(0) * 10];
    c_X[1] = b_R_tmp * n - q_idx_3 * d_R_tmp;
    c_X[2] = q_idx_3 * c_R_tmp - b_R_tmp * yaw;
    std::memset(&b3d[0], 0, 3U * sizeof(double));
    S_mass_data[i] = m;
    yaw = b3d[0];
    n = b3d[1];
    q_idx_3 = b3d[2];
    for (int k{0}; k < 3; k++) {
      R_tmp = std::fmax(std::fmin((tau[k] - a[k]) + c_X[k],
                                  static_cast<double>(varargin_2[k])),
                        static_cast<double>(b_varargin_2[k]));
      tau[k] = R_tmp;
      S_pd[i + S_pd.size(0) * k] = pd[k];
      S_ep[i + S_ep.size(0) * k] = Fd_tmp[k];
      loop_ub = b_b[k];
      yaw += R[3 * k] * static_cast<double>(loop_ub);
      n += R[3 * k + 1] * static_cast<double>(loop_ub);
      q_idx_3 += R[3 * k + 2] * static_cast<double>(loop_ub);
      S_tau[i + S_tau.size(0) * k] = R_tmp;
    }
    b3d[2] = q_idx_3;
    b3d[1] = n;
    b3d[0] = yaw;
    S_T_data[i] = std::fmin(std::fmax(coder::dot(Fd, b3d), 0.0), 164.808);
    //  Convencion ZYX (roll, pitch, yaw)
    n = std::sqrt(R[0] * R[0] + R[1] * R[1]);
    if (!(n < 1.0E-6)) {
      q_idx_3 = coder::b_atan2(R[5], R[8]);
      n = coder::b_atan2(-R[2], n);
      yaw = coder::b_atan2(R[1], R[0]);
    } else {
      q_idx_3 = coder::b_atan2(-R[7], R[4]);
      n = coder::b_atan2(-R[2], n);
      yaw = 0.0;
    }
    S_euler[i] = q_idx_3;
    S_euler[i + S_euler.size(0)] = n;
    S_euler[i + S_euler.size(0) * 2] = yaw;
    S_eRnorm_data[i] = coder::c_norm(b2d_raw);
  }
  return S_T_size;
}

//
// Arguments    : const double t_data[]
//                int t_size
//                const coder::array<double, 2U> &X
//                coder::array<double, 2U> &S_pd
//                coder::array<double, 2U> &S_ep
//                double S_T_data[]
//                double S_mass_data[]
//                coder::array<double, 2U> &S_tau
//                coder::array<double, 2U> &S_euler
//                double S_eRnorm_data[]
//                int &S_mass_size
//                int &S_eRnorm_size
// Return Type  : int
//
static int evaluate_history(
    const double t_data[], int t_size, const coder::array<double, 2U> &X,
    coder::array<double, 2U> &S_pd, coder::array<double, 2U> &S_ep,
    double S_T_data[], double S_mass_data[], coder::array<double, 2U> &S_tau,
    coder::array<double, 2U> &S_euler, double S_eRnorm_data[], int &S_mass_size,
    int &S_eRnorm_size)
{
  double b_R[9];
  double b_Rd[9];
  double a[3];
  double b2d_raw[3];
  double b3d[3];
  double tau[3];
  int S_T_size;
  int loop_ub;
  S_pd.set_size(t_size, 3);
  loop_ub = t_size * 3;
  for (int i{0}; i < loop_ub; i++) {
    S_pd[i] = 0.0;
  }
  S_ep.set_size(t_size, 3);
  for (int i{0}; i < loop_ub; i++) {
    S_ep[i] = 0.0;
  }
  S_T_size = t_size;
  S_mass_size = t_size;
  if (t_size - 1 >= 0) {
    std::memset(&S_T_data[0], 0,
                static_cast<unsigned int>(t_size) * sizeof(double));
    std::memset(&S_mass_data[0], 0,
                static_cast<unsigned int>(t_size) * sizeof(double));
  }
  S_tau.set_size(t_size, 3);
  for (int i{0}; i < loop_ub; i++) {
    S_tau[i] = 0.0;
  }
  S_euler.set_size(t_size, 3);
  for (int i{0}; i < loop_ub; i++) {
    S_euler[i] = 0.0;
  }
  S_eRnorm_size = t_size;
  for (int b_i{0}; b_i < t_size; b_i++) {
    double R[9];
    double Rd[9];
    double b_X[4];
    double Fd[3];
    double Fd_tmp[3];
    double pd[3];
    double R_tmp;
    double b;
    double b_R_tmp;
    double c_R_tmp;
    double d;
    double d_R_tmp;
    double e_R_tmp;
    double m;
    double n;
    double q_idx_0;
    double q_idx_1;
    double q_idx_2;
    double q_idx_3;
    double yaw;
    int X_tmp;
    int b_X_tmp;
    int c_X_tmp;
    loop_ub = b_i + X.size(0) * 6;
    b_X[0] = X[loop_ub];
    X_tmp = b_i + X.size(0) * 7;
    b_X[1] = X[X_tmp];
    b_X_tmp = b_i + X.size(0) * 8;
    b_X[2] = X[b_X_tmp];
    c_X_tmp = b_i + X.size(0) * 9;
    b_X[3] = X[c_X_tmp];
    n = coder::b_norm(b_X);
    if (n < 1.0E-9) {
      q_idx_0 = 1.0;
      q_idx_1 = 0.0;
      q_idx_2 = 0.0;
      q_idx_3 = 0.0;
    } else {
      q_idx_0 = X[loop_ub] / n;
      q_idx_1 = X[X_tmp] / n;
      q_idx_2 = X[b_X_tmp] / n;
      q_idx_3 = X[c_X_tmp] / n;
    }
    R_tmp = q_idx_3 * q_idx_3;
    b_R_tmp = q_idx_2 * q_idx_2;
    R[0] = 1.0 - 2.0 * (b_R_tmp + R_tmp);
    yaw = q_idx_1 * q_idx_2;
    n = q_idx_0 * q_idx_3;
    R[3] = 2.0 * (yaw - n);
    c_R_tmp = q_idx_1 * q_idx_3;
    d_R_tmp = q_idx_0 * q_idx_2;
    R[6] = 2.0 * (c_R_tmp + d_R_tmp);
    R[1] = 2.0 * (yaw + n);
    e_R_tmp = q_idx_1 * q_idx_1;
    R[4] = 1.0 - 2.0 * (e_R_tmp + R_tmp);
    n = q_idx_2 * q_idx_3;
    yaw = q_idx_0 * q_idx_1;
    R[7] = 2.0 * (n - yaw);
    R[2] = 2.0 * (c_R_tmp - d_R_tmp);
    R[5] = 2.0 * (n + yaw);
    R[8] = 1.0 - 2.0 * (e_R_tmp + b_R_tmp);
    //  Trayectoria circular/helicoidal suave de prueba
    yaw = t_data[b_i];
    n = 0.5 * yaw;
    q_idx_3 = std::cos(n);
    n = std::sin(n);
    pd[0] = 1.5 * n;
    pd[1] = 1.5 * (1.0 - q_idx_3);
    pd[2] = 0.1 * yaw + 1.0;
    //  Transicion suave tipo sigmoide/tangente hiperbolica
    m = 0.5 * (std::tanh((yaw - 8.0) / 0.25) + 1.0) + 5.0;
    b = m / 5.0;
    tau[0] = -0.375 * n;
    tau[1] = 0.375 * q_idx_3;
    tau[2] = 9.81;
    std::memset(&a[0], 0, 3U * sizeof(double));
    Fd[0] = 0.75 * q_idx_3;
    Fd[1] = 0.75 * n;
    Fd[2] = 0.1;
    yaw = a[0];
    n = a[1];
    q_idx_3 = a[2];
    for (int i{0}; i < 3; i++) {
      R_tmp = X[b_i + X.size(0) * i] - pd[i];
      Fd_tmp[i] = R_tmp;
      yaw += static_cast<double>(iv1[3 * i]) * R_tmp;
      n += static_cast<double>(iv1[3 * i + 1]) * R_tmp;
      q_idx_3 += static_cast<double>(iv1[3 * i + 2]) * R_tmp;
      Fd[i] = X[b_i + X.size(0) * (i + 3)] - Fd[i];
    }
    a[2] = q_idx_3;
    a[1] = n;
    a[0] = yaw;
    yaw = Fd[0];
    n = Fd[1];
    q_idx_3 = Fd[2];
    for (int i{0}; i < 3; i++) {
      Fd[i] = m * ((tau[i] - a[i]) -
                   ((dv8[i] * yaw + dv8[i + 3] * n) + dv8[i + 6] * q_idx_3));
    }
    n = coder::c_norm(Fd);
    if (n < 1.0E-6) {
      b3d[0] = 0.0;
      b3d[1] = 0.0;
      b3d[2] = 1.0;
    } else {
      b3d[0] = Fd[0] / n;
      b3d[1] = Fd[1] / n;
      b3d[2] = Fd[2] / n;
    }
    b2d_raw[0] = b3d[1] * 0.0 - 0.0 * b3d[2];
    n = b3d[0] * 0.0;
    b2d_raw[1] = b3d[2] - n;
    b2d_raw[2] = n - b3d[1];
    n = coder::c_norm(b2d_raw);
    if (n < 1.0E-6) {
      b2d_raw[0] = 0.0;
      b2d_raw[1] = 1.0;
      b2d_raw[2] = 0.0;
    } else {
      b2d_raw[0] /= n;
      b2d_raw[1] /= n;
      b2d_raw[2] /= n;
    }
    Rd[0] = b2d_raw[1] * b3d[2] - b3d[1] * b2d_raw[2];
    Rd[1] = b3d[0] * b2d_raw[2] - b2d_raw[0] * b3d[2];
    Rd[2] = b2d_raw[0] * b3d[1] - b3d[0] * b2d_raw[1];
    Rd[3] = b2d_raw[0];
    Rd[6] = b3d[0];
    Rd[4] = b2d_raw[1];
    Rd[7] = b3d[1];
    Rd[5] = b2d_raw[2];
    Rd[8] = b3d[2];
    for (int i{0}; i < 3; i++) {
      loop_ub = 3 * i + 1;
      X_tmp = 3 * i + 2;
      for (int i1{0}; i1 < 3; i1++) {
        int Rd_tmp;
        b_X_tmp = 3 * i1 + 1;
        c_X_tmp = 3 * i1 + 2;
        Rd_tmp = i1 + 3 * i;
        b_Rd[Rd_tmp] = (Rd[3 * i1] * R[3 * i] + Rd[b_X_tmp] * R[loop_ub]) +
                       Rd[c_X_tmp] * R[X_tmp];
        b_R[Rd_tmp] = (R[3 * i1] * Rd[3 * i] + R[b_X_tmp] * Rd[loop_ub]) +
                      R[c_X_tmp] * Rd[X_tmp];
      }
    }
    _mm_storeu_pd(&b_Rd[0],
                  _mm_sub_pd(_mm_loadu_pd(&b_Rd[0]), _mm_loadu_pd(&b_R[0])));
    _mm_storeu_pd(&b_Rd[2],
                  _mm_sub_pd(_mm_loadu_pd(&b_Rd[2]), _mm_loadu_pd(&b_R[2])));
    _mm_storeu_pd(&b_Rd[4],
                  _mm_sub_pd(_mm_loadu_pd(&b_Rd[4]), _mm_loadu_pd(&b_R[4])));
    _mm_storeu_pd(&b_Rd[6],
                  _mm_sub_pd(_mm_loadu_pd(&b_Rd[6]), _mm_loadu_pd(&b_R[6])));
    b2d_raw[0] = 0.5 * b_Rd[5];
    b2d_raw[1] = 0.5 * b_Rd[6];
    b2d_raw[2] = 0.5 * b_Rd[1];
    std::memset(&b3d[0], 0, 3U * sizeof(double));
    std::memset(&tau[0], 0, 3U * sizeof(double));
    std::memset(&a[0], 0, 3U * sizeof(double));
    R_tmp = b3d[0];
    e_R_tmp = b3d[1];
    q_idx_2 = b3d[2];
    q_idx_0 = tau[0];
    q_idx_1 = tau[1];
    b_R_tmp = tau[2];
    c_R_tmp = a[0];
    d_R_tmp = a[1];
    d = a[2];
    for (int i{0}; i < 3; i++) {
      yaw = X[b_i + X.size(0) * (i + 10)];
      R_tmp += dv9[3 * i] * b * yaw;
      n = b2d_raw[i];
      q_idx_0 += dv10[3 * i] * n;
      c_R_tmp += dv11[3 * i] * yaw;
      loop_ub = 3 * i + 1;
      e_R_tmp += dv9[loop_ub] * b * yaw;
      q_idx_1 += dv10[loop_ub] * n;
      d_R_tmp += dv11[loop_ub] * yaw;
      loop_ub = 3 * i + 2;
      q_idx_2 += dv9[loop_ub] * b * yaw;
      b_R_tmp += dv10[loop_ub] * n;
      d += dv11[loop_ub] * yaw;
    }
    yaw = X[b_i + X.size(0) * 11];
    n = X[b_i + X.size(0) * 12];
    q_idx_3 = X[b_i + X.size(0) * 10];
    S_T_data[b_i] = std::fmin(std::fmax(Fd[2], 0.0), 164.808);
    S_mass_data[b_i] = m;
    S_pd[b_i] = pd[0];
    S_ep[b_i] = Fd_tmp[0];
    S_tau[b_i] = std::fmax(
        std::fmin((q_idx_0 - c_R_tmp) + (yaw * q_idx_2 - e_R_tmp * n), 2.0),
        -2.0);
    S_pd[b_i + S_pd.size(0)] = pd[1];
    S_ep[b_i + S_ep.size(0)] = Fd_tmp[1];
    S_tau[b_i + S_tau.size(0)] = std::fmax(
        std::fmin((q_idx_1 - d_R_tmp) + (R_tmp * n - q_idx_3 * q_idx_2), 2.0),
        -2.0);
    S_pd[b_i + S_pd.size(0) * 2] = pd[2];
    S_ep[b_i + S_ep.size(0) * 2] = Fd_tmp[2];
    S_tau[b_i + S_tau.size(0) * 2] = std::fmax(
        std::fmin((b_R_tmp - d) + (q_idx_3 * e_R_tmp - R_tmp * yaw), 1.0),
        -1.0);
    //  Convencion ZYX (roll, pitch, yaw)
    n = std::sqrt(R[0] * R[0] + R[1] * R[1]);
    if (!(n < 1.0E-6)) {
      q_idx_3 = coder::b_atan2(R[5], R[8]);
      n = coder::b_atan2(-R[2], n);
      yaw = coder::b_atan2(R[1], R[0]);
    } else {
      q_idx_3 = coder::b_atan2(-R[7], R[4]);
      n = coder::b_atan2(-R[2], n);
      yaw = 0.0;
    }
    S_euler[b_i] = q_idx_3;
    S_euler[b_i + S_euler.size(0)] = n;
    S_euler[b_i + S_euler.size(0) * 2] = yaw;
    S_eRnorm_data[b_i] = coder::c_norm(b2d_raw);
  }
  return S_T_size;
}

//
// Arguments    : const coder::array<double, 2U> &Q
//                coder::array<double, 2U> &Qn
// Return Type  : void
//
static void normalize_quat_rows(const coder::array<double, 2U> &Q,
                                coder::array<double, 2U> &Qn)
{
  double b_Q[4];
  double n;
  int d_Q_tmp;
  int e_Q_tmp;
  int f_Q_tmp;
  int i;
  i = Q.size(0);
  Qn.set_size(Q.size(0), 4);
  if ((Q.size(0) << 2) < 800) {
    for (int b_i{0}; b_i < i; b_i++) {
      int Q_tmp;
      int b_Q_tmp;
      int c_Q_tmp;
      b_Q[0] = Q[b_i];
      Q_tmp = b_i + Q.size(0);
      b_Q[1] = Q[Q_tmp];
      b_Q_tmp = b_i + Q.size(0) * 2;
      b_Q[2] = Q[b_Q_tmp];
      c_Q_tmp = b_i + Q.size(0) * 3;
      b_Q[3] = Q[c_Q_tmp];
      n = coder::b_norm(b_Q);
      if (n < 1.0E-9) {
        b_Q[0] = 1.0;
        b_Q[1] = 0.0;
        b_Q[2] = 0.0;
        b_Q[3] = 0.0;
      } else {
        b_Q[0] = Q[b_i] / n;
        b_Q[1] = Q[Q_tmp] / n;
        b_Q[2] = Q[b_Q_tmp] / n;
        b_Q[3] = Q[c_Q_tmp] / n;
      }
      Qn[b_i] = b_Q[0];
      Qn[b_i + Qn.size(0)] = b_Q[1];
      Qn[b_i + Qn.size(0) * 2] = b_Q[2];
      Qn[b_i + Qn.size(0) * 3] = b_Q[3];
    }
  } else {
#pragma omp parallel for num_threads(omp_get_max_threads()) private(           \
        b_Q, n, d_Q_tmp, e_Q_tmp, f_Q_tmp)

    for (int b_i = 0; b_i < i; b_i++) {
      b_Q[0] = Q[b_i];
      d_Q_tmp = b_i + Q.size(0);
      b_Q[1] = Q[d_Q_tmp];
      e_Q_tmp = b_i + Q.size(0) * 2;
      b_Q[2] = Q[e_Q_tmp];
      f_Q_tmp = b_i + Q.size(0) * 3;
      b_Q[3] = Q[f_Q_tmp];
      n = coder::b_norm(b_Q);
      if (n < 1.0E-9) {
        b_Q[0] = 1.0;
        b_Q[1] = 0.0;
        b_Q[2] = 0.0;
        b_Q[3] = 0.0;
      } else {
        b_Q[0] = Q[b_i] / n;
        b_Q[1] = Q[d_Q_tmp] / n;
        b_Q[2] = Q[e_Q_tmp] / n;
        b_Q[3] = Q[f_Q_tmp] / n;
      }
      Qn[b_i] = b_Q[0];
      Qn[b_i + Qn.size(0)] = b_Q[1];
      Qn[b_i + Qn.size(0) * 2] = b_Q[2];
      Qn[b_i + Qn.size(0) * 3] = b_Q[3];
    }
  }
}

//
// 1. PARAMETROS
//
// Arguments    : struct0_T *MA
//                struct0_T *MB
//                double tA_data[]
//                int tA_size[1]
//                coder::array<double, 2U> &XA
//                double tB_data[]
//                int tB_size[1]
//                coder::array<double, 2U> &XB
// Return Type  : void
//
void simular_dron(struct0_T *MA, struct0_T *MB, double tA_data[],
                  int tA_size[1], coder::array<double, 2U> &XA,
                  double tB_data[], int tB_size[1],
                  coder::array<double, 2U> &XB)
{
  __m128d r1;
  coder::array<double, 2U> SA_ep;
  coder::array<double, 2U> SB_ep;
  coder::array<double, 2U> b_XA;
  coder::array<double, 2U> b_expl_temp;
  coder::array<double, 2U> c_expl_temp;
  coder::array<double, 2U> expl_temp;
  coder::array<double, 2U> r;
  double SA_T_data[4001];
  double SA_eRnorm_data[4001];
  double SB_T_data[4001];
  double SB_eRnorm_data[4001];
  double expl_temp_data[4001];
  double b_varargin_1;
  double c_varargin_1;
  double d_varargin_1;
  double e_varargin_1;
  double f_varargin_1;
  double g_varargin_1;
  double varargin_1;
  int SA_T_size;
  int SA_eRnorm_size;
  int SB_T_size;
  int SB_eRnorm_size;
  int expl_temp_size;
  int loop_ub;
  int vectorUB;
  if (!isInitialized_simular_dron) {
    simular_dron_initialize();
  }
  //  masa inicial total [kg]
  //  masa despues del cambio de carga [kg]
  //  instante del cambio [s]
  //  transicion numerica [s]
  //  Inercia inicial (kg m^2)
  //  Ganancias traslacionales
  //  Ganancias de actitud geometrica
  //  Limites de actuacion agregados (calculados antes de armar P)
  //  empuje total maximo [N]
  //  momentos maximos [N m]
  //  Referencia de yaw y condiciones iniciales
  //  quaternion [w;x;y;z], cuerpo -> mundo
  //  Integracion
  //  Construccion completa de la estructura P de una sola vez
  //  2. SIMULAR A Y B CON EL MISMO MODELO
  //  Opciones compatibles con generacion de codigo C++
  tA_size[0] = coder::ode45(tA_data, XA);
  tB_size[0] = coder::b_ode45(tB_data, XB);
  //  Normalizar cuaterniones por seguridad numerica
  loop_ub = XA.size(0);
  b_XA.set_size(XA.size(0), 4);
  for (int i{0}; i < 4; i++) {
    for (int i1{0}; i1 < loop_ub; i1++) {
      b_XA[i1 + b_XA.size(0) * i] = XA[i1 + XA.size(0) * (i + 6)];
    }
  }
  normalize_quat_rows(b_XA, r);
  for (int i{0}; i < 4; i++) {
    for (int i1{0}; i1 < loop_ub; i1++) {
      XA[i1 + XA.size(0) * (i + 6)] = r[i1 + r.size(0) * i];
    }
  }
  loop_ub = XB.size(0);
  b_XA.set_size(XB.size(0), 4);
  for (int i{0}; i < 4; i++) {
    for (int i1{0}; i1 < loop_ub; i1++) {
      b_XA[i1 + b_XA.size(0) * i] = XB[i1 + XB.size(0) * (i + 6)];
    }
  }
  normalize_quat_rows(b_XA, r);
  for (int i{0}; i < 4; i++) {
    for (int i1{0}; i1 < loop_ub; i1++) {
      XB[i1 + XB.size(0) * (i + 6)] = r[i1 + r.size(0) * i];
    }
  }
  //  3. RECONSTRUIR SALIDAS DEL CONTROLADOR
  SA_T_size = evaluate_history(
      tA_data, tA_size[0], XA, expl_temp, SA_ep, SA_T_data, expl_temp_data,
      b_expl_temp, c_expl_temp, SA_eRnorm_data, expl_temp_size, SA_eRnorm_size);
  SB_T_size = b_evaluate_history(
      tB_data, tB_size[0], XB, expl_temp, SB_ep, SB_T_data, expl_temp_data,
      b_expl_temp, c_expl_temp, SB_eRnorm_data, expl_temp_size, SB_eRnorm_size);
  //  4. METRICAS
  expl_temp.set_size(SA_ep.size(0), 3);
  loop_ub = SA_ep.size(0) * 3;
  if (loop_ub < 800) {
    for (int i2{0}; i2 < loop_ub; i2++) {
      varargin_1 = SA_ep[i2];
      expl_temp[i2] = varargin_1 * varargin_1;
    }
  } else {
#pragma omp parallel for num_threads(omp_get_max_threads()) private(           \
        b_varargin_1)

    for (int i2 = 0; i2 < loop_ub; i2++) {
      b_varargin_1 = SA_ep[i2];
      expl_temp[i2] = b_varargin_1 * b_varargin_1;
    }
  }
  coder::mean(expl_temp, MA->rms);
  MA->rms[0] = std::sqrt(MA->rms[0]);
  MA->rms[1] = std::sqrt(MA->rms[1]);
  MA->rms[2] = std::sqrt(MA->rms[2]);
  coder::b_abs(SA_ep, expl_temp);
  coder::internal::maximum(expl_temp, MA->max_abs);
  coder::trapz(tA_data, tA_size[0], expl_temp, MA->iae);
  expl_temp_size = SA_eRnorm_size;
  if (SA_eRnorm_size < 800) {
    loop_ub = SA_eRnorm_size / 2 * 2;
    vectorUB = loop_ub - 2;
    for (int i3{0}; i3 <= vectorUB; i3 += 2) {
      r1 = _mm_loadu_pd(&SA_eRnorm_data[i3]);
      r1 = _mm_mul_pd(r1, r1);
      _mm_storeu_pd(&expl_temp_data[i3], r1);
    }
    for (int i3{loop_ub}; i3 < SA_eRnorm_size; i3++) {
      varargin_1 = SA_eRnorm_data[i3];
      expl_temp_data[i3] = varargin_1 * varargin_1;
    }
  } else {
#pragma omp parallel for num_threads(omp_get_max_threads()) private(           \
        c_varargin_1)

    for (int i3 = 0; i3 < SA_eRnorm_size; i3++) {
      c_varargin_1 = SA_eRnorm_data[i3];
      expl_temp_data[i3] = c_varargin_1 * c_varargin_1;
    }
  }
  MA->att_rms = std::sqrt(coder::mean(expl_temp_data, expl_temp_size)) *
                57.29577951308232;
  expl_temp_size = SA_T_size;
  if (SA_T_size < 800) {
    loop_ub = SA_T_size / 2 * 2;
    vectorUB = loop_ub - 2;
    for (int i4{0}; i4 <= vectorUB; i4 += 2) {
      r1 = _mm_loadu_pd(&SA_T_data[i4]);
      r1 = _mm_mul_pd(r1, r1);
      _mm_storeu_pd(&expl_temp_data[i4], r1);
    }
    for (int i4{loop_ub}; i4 < SA_T_size; i4++) {
      varargin_1 = SA_T_data[i4];
      expl_temp_data[i4] = varargin_1 * varargin_1;
    }
  } else {
#pragma omp parallel for num_threads(omp_get_max_threads()) private(           \
        d_varargin_1)

    for (int i4 = 0; i4 < SA_T_size; i4++) {
      d_varargin_1 = SA_T_data[i4];
      expl_temp_data[i4] = d_varargin_1 * d_varargin_1;
    }
  }
  MA->thrust_rms = std::sqrt(coder::mean(expl_temp_data, expl_temp_size));
  expl_temp.set_size(SB_ep.size(0), 3);
  loop_ub = SB_ep.size(0) * 3;
  if (loop_ub < 800) {
    for (int i5{0}; i5 < loop_ub; i5++) {
      varargin_1 = SB_ep[i5];
      expl_temp[i5] = varargin_1 * varargin_1;
    }
  } else {
#pragma omp parallel for num_threads(omp_get_max_threads()) private(           \
        e_varargin_1)

    for (int i5 = 0; i5 < loop_ub; i5++) {
      e_varargin_1 = SB_ep[i5];
      expl_temp[i5] = e_varargin_1 * e_varargin_1;
    }
  }
  coder::mean(expl_temp, MB->rms);
  MB->rms[0] = std::sqrt(MB->rms[0]);
  MB->rms[1] = std::sqrt(MB->rms[1]);
  MB->rms[2] = std::sqrt(MB->rms[2]);
  coder::b_abs(SB_ep, expl_temp);
  coder::internal::maximum(expl_temp, MB->max_abs);
  coder::trapz(tB_data, tB_size[0], expl_temp, MB->iae);
  expl_temp_size = SB_eRnorm_size;
  if (SB_eRnorm_size < 800) {
    loop_ub = SB_eRnorm_size / 2 * 2;
    vectorUB = loop_ub - 2;
    for (int i6{0}; i6 <= vectorUB; i6 += 2) {
      r1 = _mm_loadu_pd(&SB_eRnorm_data[i6]);
      r1 = _mm_mul_pd(r1, r1);
      _mm_storeu_pd(&expl_temp_data[i6], r1);
    }
    for (int i6{loop_ub}; i6 < SB_eRnorm_size; i6++) {
      varargin_1 = SB_eRnorm_data[i6];
      expl_temp_data[i6] = varargin_1 * varargin_1;
    }
  } else {
#pragma omp parallel for num_threads(omp_get_max_threads()) private(           \
        f_varargin_1)

    for (int i6 = 0; i6 < SB_eRnorm_size; i6++) {
      f_varargin_1 = SB_eRnorm_data[i6];
      expl_temp_data[i6] = f_varargin_1 * f_varargin_1;
    }
  }
  MB->att_rms = std::sqrt(coder::mean(expl_temp_data, expl_temp_size)) *
                57.29577951308232;
  expl_temp_size = SB_T_size;
  if (SB_T_size < 800) {
    loop_ub = SB_T_size / 2 * 2;
    vectorUB = loop_ub - 2;
    for (int i7{0}; i7 <= vectorUB; i7 += 2) {
      r1 = _mm_loadu_pd(&SB_T_data[i7]);
      r1 = _mm_mul_pd(r1, r1);
      _mm_storeu_pd(&expl_temp_data[i7], r1);
    }
    for (int i7{loop_ub}; i7 < SB_T_size; i7++) {
      varargin_1 = SB_T_data[i7];
      expl_temp_data[i7] = varargin_1 * varargin_1;
    }
  } else {
#pragma omp parallel for num_threads(omp_get_max_threads()) private(           \
        g_varargin_1)

    for (int i7 = 0; i7 < SB_T_size; i7++) {
      g_varargin_1 = SB_T_data[i7];
      expl_temp_data[i7] = g_varargin_1 * g_varargin_1;
    }
  }
  MB->thrust_rms = std::sqrt(coder::mean(expl_temp_data, expl_temp_size));
}

//
// Arguments    : double t
//                const double x[13]
//                double varargout_1[13]
// Return Type  : void
//
void simular_dron_anonFcn1(double t, const double x[13], double varargout_1[13])
{
  static const signed char b_varargin_2[3]{-2, -2, -1};
  static const signed char varargin_2[3]{2, 2, 1};
  __m128d r;
  double J[9];
  double R[9];
  double Rd[9];
  double b_R[9];
  double b_Rd[9];
  double b_r[4];
  double Fd[3];
  double a[3];
  double b2d_raw[3];
  double b3d[3];
  double b_dv[3];
  double R_tmp;
  double b_R_tmp;
  double c_R_tmp;
  double d_R_tmp;
  double e_R_tmp;
  double f_R_tmp;
  double m;
  double n;
  double q_idx_0;
  double q_idx_1;
  double q_idx_2;
  double q_idx_3;
  int i;
  int i1;
  //  ================= FUNCIONES LOCALES =================
  n = coder::b_norm(&x[6]);
  if (n < 1.0E-9) {
    q_idx_0 = 1.0;
    q_idx_1 = 0.0;
    q_idx_2 = 0.0;
    q_idx_3 = 0.0;
  } else {
    q_idx_0 = x[6] / n;
    q_idx_1 = x[7] / n;
    q_idx_2 = x[8] / n;
    q_idx_3 = x[9] / n;
  }
  R_tmp = q_idx_3 * q_idx_3;
  b_R_tmp = q_idx_2 * q_idx_2;
  R[0] = 1.0 - 2.0 * (b_R_tmp + R_tmp);
  n = q_idx_1 * q_idx_2;
  c_R_tmp = q_idx_0 * q_idx_3;
  R[3] = 2.0 * (n - c_R_tmp);
  d_R_tmp = q_idx_1 * q_idx_3;
  e_R_tmp = q_idx_0 * q_idx_2;
  R[6] = 2.0 * (d_R_tmp + e_R_tmp);
  R[1] = 2.0 * (n + c_R_tmp);
  c_R_tmp = q_idx_1 * q_idx_1;
  R[4] = 1.0 - 2.0 * (c_R_tmp + R_tmp);
  n = q_idx_2 * q_idx_3;
  f_R_tmp = q_idx_0 * q_idx_1;
  R[7] = 2.0 * (n - f_R_tmp);
  R[2] = 2.0 * (d_R_tmp - e_R_tmp);
  R[5] = 2.0 * (n + f_R_tmp);
  R[8] = 1.0 - 2.0 * (c_R_tmp + b_R_tmp);
  //  Trayectoria circular/helicoidal suave de prueba
  n = 0.5 * t;
  b_R_tmp = std::cos(n);
  d_R_tmp = std::sin(n);
  //  Transicion suave tipo sigmoide/tangente hiperbolica
  m = 0.5 * (std::tanh((t - 8.0) / 0.25) + 1.0) + 5.0;
  n = m / 5.0;
  r = _mm_set1_pd(n);
  _mm_storeu_pd(&J[0], _mm_mul_pd(_mm_loadu_pd(&dv9[0]), r));
  _mm_storeu_pd(&J[2], _mm_mul_pd(_mm_loadu_pd(&dv9[2]), r));
  _mm_storeu_pd(&J[4], _mm_mul_pd(_mm_loadu_pd(&dv9[4]), r));
  _mm_storeu_pd(&J[6], _mm_mul_pd(_mm_loadu_pd(&dv9[6]), r));
  J[8] = 0.06134 * n;
  b2d_raw[0] = x[0] - 1.5 * d_R_tmp;
  b2d_raw[1] = x[1] - 1.5 * (1.0 - b_R_tmp);
  b2d_raw[2] = x[2] - (0.1 * t + 1.0);
  b_dv[0] = -0.375 * d_R_tmp;
  b_dv[1] = 0.375 * b_R_tmp;
  b_dv[2] = 9.81;
  std::memset(&a[0], 0, 3U * sizeof(double));
  n = a[0];
  c_R_tmp = a[1];
  f_R_tmp = a[2];
  for (int k{0}; k < 3; k++) {
    R_tmp = b2d_raw[k];
    n += static_cast<double>(iv1[3 * k]) * R_tmp;
    c_R_tmp += static_cast<double>(iv1[3 * k + 1]) * R_tmp;
    f_R_tmp += static_cast<double>(iv1[3 * k + 2]) * R_tmp;
  }
  a[2] = f_R_tmp;
  a[1] = c_R_tmp;
  a[0] = n;
  f_R_tmp = x[3] - 0.75 * b_R_tmp;
  n = x[4] - 0.75 * d_R_tmp;
  c_R_tmp = x[5] - 0.1;
  for (int k{0}; k < 3; k++) {
    Fd[k] = m * ((b_dv[k] - a[k]) -
                 ((dv8[k] * f_R_tmp + dv8[k + 3] * n) + dv8[k + 6] * c_R_tmp));
  }
  n = coder::c_norm(Fd);
  if (n < 1.0E-6) {
    b3d[0] = 0.0;
    b3d[1] = 0.0;
    b3d[2] = 1.0;
  } else {
    b3d[0] = Fd[0] / n;
    b3d[1] = Fd[1] / n;
    b3d[2] = Fd[2] / n;
  }
  b2d_raw[0] = b3d[1] * 0.0 - 0.0 * b3d[2];
  n = b3d[0] * 0.0;
  b2d_raw[1] = b3d[2] - n;
  b2d_raw[2] = n - b3d[1];
  n = coder::c_norm(b2d_raw);
  if (n < 1.0E-6) {
    b2d_raw[0] = 0.0;
    b2d_raw[1] = 1.0;
    b2d_raw[2] = 0.0;
  } else {
    b2d_raw[0] /= n;
    b2d_raw[1] /= n;
    b2d_raw[2] /= n;
  }
  Rd[0] = b2d_raw[1] * b3d[2] - b3d[1] * b2d_raw[2];
  Rd[1] = b3d[0] * b2d_raw[2] - b2d_raw[0] * b3d[2];
  Rd[2] = b2d_raw[0] * b3d[1] - b3d[0] * b2d_raw[1];
  Rd[3] = b2d_raw[0];
  Rd[6] = b3d[0];
  Rd[4] = b2d_raw[1];
  Rd[7] = b3d[1];
  Rd[5] = b2d_raw[2];
  Rd[8] = b3d[2];
  //  Error geometrico SO(3), convencion cuerpo -> mundo
  for (int k{0}; k < 3; k++) {
    i = 3 * k + 1;
    i1 = 3 * k + 2;
    for (int i2{0}; i2 < 3; i2++) {
      int Rd_tmp;
      int i3;
      int i4;
      i3 = 3 * i2 + 1;
      i4 = 3 * i2 + 2;
      Rd_tmp = i2 + 3 * k;
      b_Rd[Rd_tmp] = (Rd[3 * i2] * R[3 * k] + Rd[i3] * R[i]) + Rd[i4] * R[i1];
      b_R[Rd_tmp] = (R[3 * i2] * Rd[3 * k] + R[i3] * Rd[i]) + R[i4] * Rd[i1];
    }
  }
  _mm_storeu_pd(&b_Rd[0],
                _mm_sub_pd(_mm_loadu_pd(&b_Rd[0]), _mm_loadu_pd(&b_R[0])));
  _mm_storeu_pd(&b_Rd[2],
                _mm_sub_pd(_mm_loadu_pd(&b_Rd[2]), _mm_loadu_pd(&b_R[2])));
  _mm_storeu_pd(&b_Rd[4],
                _mm_sub_pd(_mm_loadu_pd(&b_Rd[4]), _mm_loadu_pd(&b_R[4])));
  _mm_storeu_pd(&b_Rd[6],
                _mm_sub_pd(_mm_loadu_pd(&b_Rd[6]), _mm_loadu_pd(&b_R[6])));
  std::memset(&b3d[0], 0, 3U * sizeof(double));
  n = b3d[0];
  c_R_tmp = b3d[1];
  f_R_tmp = b3d[2];
  for (int k{0}; k < 3; k++) {
    R_tmp = x[k + 10];
    n += J[3 * k] * R_tmp;
    c_R_tmp += J[3 * k + 1] * R_tmp;
    f_R_tmp += J[3 * k + 2] * R_tmp;
  }
  b2d_raw[0] = f_R_tmp * x[11] - c_R_tmp * x[12];
  b2d_raw[1] = n * x[12] - f_R_tmp * x[10];
  b2d_raw[2] = c_R_tmp * x[10] - n * x[11];
  b_dv[0] = 0.5 * b_Rd[5];
  b_dv[1] = 0.5 * b_Rd[6];
  b_dv[2] = 0.5 * b_Rd[1];
  std::memset(&b3d[0], 0, 3U * sizeof(double));
  std::memset(&a[0], 0, 3U * sizeof(double));
  c_R_tmp = b3d[0];
  f_R_tmp = b3d[1];
  R_tmp = b3d[2];
  b_R_tmp = a[0];
  d_R_tmp = a[1];
  e_R_tmp = a[2];
  for (int k{0}; k < 3; k++) {
    n = b_dv[k];
    c_R_tmp += dv10[3 * k] * n;
    i = 3 * k + 1;
    f_R_tmp += dv10[i] * n;
    i1 = 3 * k + 2;
    R_tmp += dv10[i1] * n;
    n = x[k + 10];
    b_R_tmp += dv11[3 * k] * n;
    d_R_tmp += dv11[i] * n;
    e_R_tmp += dv11[i1] * n;
  }
  a[2] = e_R_tmp;
  a[1] = d_R_tmp;
  a[0] = b_R_tmp;
  b3d[2] = R_tmp;
  b3d[1] = f_R_tmp;
  b3d[0] = c_R_tmp;
  //  Ecuaciones Euler-Lagrange
  f_R_tmp = std::fmin(std::fmax(Fd[2], 0.0), 164.808) / m;
  //  Cinematica quaternion
  for (int k{0}; k < 3; k++) {
    n = b2d_raw[k];
    c_R_tmp = std::fmax(
        std::fmin((b3d[k] - a[k]) + n, static_cast<double>(varargin_2[k])),
        static_cast<double>(b_varargin_2[k]));
    b3d[k] = c_R_tmp;
    b_r[k + 1] = x[k + 10];
    n = c_R_tmp - n;
    b2d_raw[k] = n;
    n = ((f_R_tmp * R[k] * 0.0 + f_R_tmp * R[k + 3] * 0.0) +
         f_R_tmp * R[k + 6]) +
        dv12[k];
    a[k] = n;
    varargout_1[k] = x[k + 3];
    varargout_1[k + 3] = n;
  }
  coder::mldivide(J, b2d_raw, b3d);
  varargout_1[6] =
      0.5 * (((q_idx_0 * 0.0 - q_idx_1 * b_r[1]) - q_idx_2 * b_r[2]) -
             q_idx_3 * b_r[3]);
  varargout_1[7] =
      0.5 * (((q_idx_0 * b_r[1] + q_idx_1 * 0.0) + q_idx_2 * b_r[3]) -
             b_r[2] * q_idx_3);
  varargout_1[8] =
      0.5 * (((q_idx_0 * b_r[2] - q_idx_1 * b_r[3]) + q_idx_2 * 0.0) +
             b_r[1] * q_idx_3);
  varargout_1[9] =
      0.5 * (((q_idx_0 * b_r[3] + q_idx_1 * b_r[2]) - b_r[1] * q_idx_2) +
             q_idx_3 * 0.0);
  varargout_1[10] = b3d[0];
  varargout_1[11] = b3d[1];
  varargout_1[12] = b3d[2];
}

//
// Arguments    : double t
//                const double x[13]
//                double varargout_1[13]
// Return Type  : void
//
void simular_dron_anonFcn2(double t, const double x[13], double varargout_1[13])
{
  static const signed char b[3]{0, 0, 1};
  static const signed char b_varargin_2[3]{-2, -2, -1};
  static const signed char varargin_2[3]{2, 2, 1};
  __m128d r;
  double J[9];
  double R[9];
  double Rd[9];
  double b_R[9];
  double b_Rd[9];
  double b_r[4];
  double Fd[3];
  double a[3];
  double b2d_raw[3];
  double b3d[3];
  double b_dv[3];
  double tau_tmp[3];
  double R_tmp;
  double b_R_tmp;
  double c_R_tmp;
  double d_R_tmp;
  double e_R_tmp;
  double f_R_tmp;
  double m;
  double n;
  double q_idx_0;
  double q_idx_1;
  double q_idx_2;
  double q_idx_3;
  int i;
  int x_tmp;
  //  ================= FUNCIONES LOCALES =================
  n = coder::b_norm(&x[6]);
  if (n < 1.0E-9) {
    q_idx_0 = 1.0;
    q_idx_1 = 0.0;
    q_idx_2 = 0.0;
    q_idx_3 = 0.0;
  } else {
    q_idx_0 = x[6] / n;
    q_idx_1 = x[7] / n;
    q_idx_2 = x[8] / n;
    q_idx_3 = x[9] / n;
  }
  R_tmp = q_idx_3 * q_idx_3;
  b_R_tmp = q_idx_2 * q_idx_2;
  R[0] = 1.0 - 2.0 * (b_R_tmp + R_tmp);
  n = q_idx_1 * q_idx_2;
  c_R_tmp = q_idx_0 * q_idx_3;
  R[3] = 2.0 * (n - c_R_tmp);
  d_R_tmp = q_idx_1 * q_idx_3;
  e_R_tmp = q_idx_0 * q_idx_2;
  R[6] = 2.0 * (d_R_tmp + e_R_tmp);
  R[1] = 2.0 * (n + c_R_tmp);
  c_R_tmp = q_idx_1 * q_idx_1;
  R[4] = 1.0 - 2.0 * (c_R_tmp + R_tmp);
  n = q_idx_2 * q_idx_3;
  f_R_tmp = q_idx_0 * q_idx_1;
  R[7] = 2.0 * (n - f_R_tmp);
  R[2] = 2.0 * (d_R_tmp - e_R_tmp);
  R[5] = 2.0 * (n + f_R_tmp);
  R[8] = 1.0 - 2.0 * (c_R_tmp + b_R_tmp);
  //  Trayectoria circular/helicoidal suave de prueba
  n = 0.5 * t;
  R_tmp = std::cos(n);
  d_R_tmp = std::sin(n);
  //  Transicion suave tipo sigmoide/tangente hiperbolica
  m = 0.5 * (std::tanh((t - 8.0) / 0.25) + 1.0) + 5.0;
  n = m / 5.0;
  r = _mm_set1_pd(n);
  _mm_storeu_pd(&J[0], _mm_mul_pd(_mm_loadu_pd(&dv9[0]), r));
  _mm_storeu_pd(&J[2], _mm_mul_pd(_mm_loadu_pd(&dv9[2]), r));
  _mm_storeu_pd(&J[4], _mm_mul_pd(_mm_loadu_pd(&dv9[4]), r));
  _mm_storeu_pd(&J[6], _mm_mul_pd(_mm_loadu_pd(&dv9[6]), r));
  J[8] = 0.06134 * n;
  b2d_raw[0] = x[0] - 1.5 * d_R_tmp;
  b2d_raw[1] = x[1] - 1.5 * (1.0 - R_tmp);
  b2d_raw[2] = x[2] - (0.1 * t + 1.0);
  b_dv[0] = -0.375 * d_R_tmp;
  b_dv[1] = 0.375 * R_tmp;
  b_dv[2] = 9.81;
  std::memset(&a[0], 0, 3U * sizeof(double));
  n = a[0];
  c_R_tmp = a[1];
  f_R_tmp = a[2];
  for (int k{0}; k < 3; k++) {
    b_R_tmp = b2d_raw[k];
    n += static_cast<double>(iv1[3 * k]) * b_R_tmp;
    c_R_tmp += static_cast<double>(iv1[3 * k + 1]) * b_R_tmp;
    f_R_tmp += static_cast<double>(iv1[3 * k + 2]) * b_R_tmp;
  }
  a[2] = f_R_tmp;
  a[1] = c_R_tmp;
  a[0] = n;
  f_R_tmp = x[3] - 0.75 * R_tmp;
  n = x[4] - 0.75 * d_R_tmp;
  c_R_tmp = x[5] - 0.1;
  for (int k{0}; k < 3; k++) {
    Fd[k] = m * ((b_dv[k] - a[k]) -
                 ((dv8[k] * f_R_tmp + dv8[k + 3] * n) + dv8[k + 6] * c_R_tmp));
  }
  n = coder::c_norm(Fd);
  if (n < 1.0E-6) {
    b3d[0] = 0.0;
    b3d[1] = 0.0;
    b3d[2] = 1.0;
  } else {
    b3d[0] = Fd[0] / n;
    b3d[1] = Fd[1] / n;
    b3d[2] = Fd[2] / n;
  }
  b2d_raw[0] = b3d[1] * 0.0 - 0.0 * b3d[2];
  n = b3d[0] * 0.0;
  b2d_raw[1] = b3d[2] - n;
  b2d_raw[2] = n - b3d[1];
  n = coder::c_norm(b2d_raw);
  if (n < 1.0E-6) {
    b2d_raw[0] = 0.0;
    b2d_raw[1] = 1.0;
    b2d_raw[2] = 0.0;
  } else {
    b2d_raw[0] /= n;
    b2d_raw[1] /= n;
    b2d_raw[2] /= n;
  }
  Rd[0] = b2d_raw[1] * b3d[2] - b3d[1] * b2d_raw[2];
  Rd[1] = b3d[0] * b2d_raw[2] - b2d_raw[0] * b3d[2];
  Rd[2] = b2d_raw[0] * b3d[1] - b3d[0] * b2d_raw[1];
  Rd[3] = b2d_raw[0];
  Rd[6] = b3d[0];
  Rd[4] = b2d_raw[1];
  Rd[7] = b3d[1];
  Rd[5] = b2d_raw[2];
  Rd[8] = b3d[2];
  //  Error geometrico SO(3), convencion cuerpo -> mundo
  for (int k{0}; k < 3; k++) {
    x_tmp = 3 * k + 1;
    i = 3 * k + 2;
    for (int i1{0}; i1 < 3; i1++) {
      int Rd_tmp;
      int i2;
      int i3;
      i2 = 3 * i1 + 1;
      i3 = 3 * i1 + 2;
      Rd_tmp = i1 + 3 * k;
      b_Rd[Rd_tmp] =
          (Rd[3 * i1] * R[3 * k] + Rd[i2] * R[x_tmp]) + Rd[i3] * R[i];
      b_R[Rd_tmp] = (R[3 * i1] * Rd[3 * k] + R[i2] * Rd[x_tmp]) + R[i3] * Rd[i];
    }
  }
  _mm_storeu_pd(&b_Rd[0],
                _mm_sub_pd(_mm_loadu_pd(&b_Rd[0]), _mm_loadu_pd(&b_R[0])));
  _mm_storeu_pd(&b_Rd[2],
                _mm_sub_pd(_mm_loadu_pd(&b_Rd[2]), _mm_loadu_pd(&b_R[2])));
  _mm_storeu_pd(&b_Rd[4],
                _mm_sub_pd(_mm_loadu_pd(&b_Rd[4]), _mm_loadu_pd(&b_R[4])));
  _mm_storeu_pd(&b_Rd[6],
                _mm_sub_pd(_mm_loadu_pd(&b_Rd[6]), _mm_loadu_pd(&b_R[6])));
  std::memset(&b3d[0], 0, 3U * sizeof(double));
  n = b3d[0];
  c_R_tmp = b3d[1];
  f_R_tmp = b3d[2];
  for (int k{0}; k < 3; k++) {
    R_tmp = x[k + 10];
    n += J[3 * k] * R_tmp;
    c_R_tmp += J[3 * k + 1] * R_tmp;
    f_R_tmp += J[3 * k + 2] * R_tmp;
  }
  tau_tmp[0] = f_R_tmp * x[11] - c_R_tmp * x[12];
  tau_tmp[1] = n * x[12] - f_R_tmp * x[10];
  tau_tmp[2] = c_R_tmp * x[10] - n * x[11];
  b_dv[0] = 0.5 * b_Rd[5];
  b_dv[1] = 0.5 * b_Rd[6];
  b_dv[2] = 0.5 * b_Rd[1];
  std::memset(&b3d[0], 0, 3U * sizeof(double));
  std::memset(&a[0], 0, 3U * sizeof(double));
  c_R_tmp = b3d[0];
  f_R_tmp = b3d[1];
  R_tmp = b3d[2];
  b_R_tmp = a[0];
  d_R_tmp = a[1];
  e_R_tmp = a[2];
  for (int k{0}; k < 3; k++) {
    n = b_dv[k];
    c_R_tmp += dv10[3 * k] * n;
    x_tmp = 3 * k + 1;
    f_R_tmp += dv10[x_tmp] * n;
    i = 3 * k + 2;
    R_tmp += dv10[i] * n;
    n = x[k + 10];
    b_R_tmp += dv11[3 * k] * n;
    d_R_tmp += dv11[x_tmp] * n;
    e_R_tmp += dv11[i] * n;
  }
  a[2] = e_R_tmp;
  a[1] = d_R_tmp;
  a[0] = b_R_tmp;
  b3d[2] = R_tmp;
  b3d[1] = f_R_tmp;
  b3d[0] = c_R_tmp;
  //  Ecuaciones Euler-Lagrange
  std::memset(&b2d_raw[0], 0, 3U * sizeof(double));
  //  Cinematica quaternion
  n = b2d_raw[0];
  R_tmp = b2d_raw[1];
  c_R_tmp = b2d_raw[2];
  for (int k{0}; k < 3; k++) {
    f_R_tmp = tau_tmp[k];
    b_R_tmp = std::fmax(std::fmin((b3d[k] - a[k]) + f_R_tmp,
                                  static_cast<double>(varargin_2[k])),
                        static_cast<double>(b_varargin_2[k]));
    b3d[k] = b_R_tmp;
    x_tmp = b[k];
    n += R[3 * k] * static_cast<double>(x_tmp);
    R_tmp += R[3 * k + 1] * static_cast<double>(x_tmp);
    c_R_tmp += R[3 * k + 2] * static_cast<double>(x_tmp);
    b_r[k + 1] = x[k + 10];
    f_R_tmp = b_R_tmp - f_R_tmp;
    tau_tmp[k] = f_R_tmp;
  }
  b2d_raw[2] = c_R_tmp;
  b2d_raw[1] = R_tmp;
  b2d_raw[0] = n;
  n = std::fmin(std::fmax(coder::dot(Fd, b2d_raw), 0.0), 164.808) / m;
  coder::mldivide(J, tau_tmp, b3d);
  varargout_1[6] =
      0.5 * (((q_idx_0 * 0.0 - q_idx_1 * b_r[1]) - q_idx_2 * b_r[2]) -
             q_idx_3 * b_r[3]);
  varargout_1[7] =
      0.5 * (((q_idx_0 * b_r[1] + q_idx_1 * 0.0) + q_idx_2 * b_r[3]) -
             b_r[2] * q_idx_3);
  varargout_1[8] =
      0.5 * (((q_idx_0 * b_r[2] - q_idx_1 * b_r[3]) + q_idx_2 * 0.0) +
             b_r[1] * q_idx_3);
  varargout_1[9] =
      0.5 * (((q_idx_0 * b_r[3] + q_idx_1 * b_r[2]) - b_r[1] * q_idx_2) +
             q_idx_3 * 0.0);
  for (int k{0}; k < 3; k++) {
    varargout_1[k] = x[k + 3];
    varargout_1[k + 3] =
        ((n * R[k] * 0.0 + n * R[k + 3] * 0.0) + n * R[k + 6]) + dv12[k];
    varargout_1[k + 10] = b3d[k];
  }
}

//
// File trailer for simular_dron.cpp
//
// [EOF]
//
