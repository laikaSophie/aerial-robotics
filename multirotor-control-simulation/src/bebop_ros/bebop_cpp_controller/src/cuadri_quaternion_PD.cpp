//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// cuadri_quaternion_PD.cpp
//
// Code generation for function 'cuadri_quaternion_PD'
//

// Include files
#include "cuadri_quaternion_PD.h"
#include <cmath>
#include <cstring>

// Function Definitions
void cuadri_quaternion_PD(const double p[3], const double v[3],
                          const double q[4], const double w[3],
                          const double p_d[3], double *F, double tau[3])
{
  static const double a[9]{3.5*1.2, 0.0, 0.0, 0.0,
                           3.5*1.2, 0.0, 0.0, 0.0,
                           3.5*2}; // proporcional posicion
                           
  static const signed char b_a[9]{4, 0, 0, 0, 4, 0, 0, 0, 4}; // derivativa posicion


  static const double c_a[9]{
      6.481000000000001, 0.0, 0.0, 0.0, 8.84, 0.0, 0.0, 0.0,
      6.1339999999999995}; //proporcional de actitud

  static const double d_a[9]{1.03696, 0.0, 0.0, 0.0,    1.4144,
                             0.0,     0.0, 0.0, 0.98144}; // derivativo de actitud
  double q_d[4];
  double b_p_d[3];
  double b_q_d_idx_0_tmp;
  double c1;
  double c2;
  double q_d_idx_0;
  double q_d_idx_0_tmp;
  double q_d_idx_1;
  double s1;
  double s2;
  double masa = 4.8; //masa del cuadri [kg]
  int tau_tmp;
  //  Masa total [kg]
  //  Gravedad [m/s^2]
  //  segundos
  //  amortiguamiento posición
  //  amortiguamiento actitud
  //  Velocidad deseada
  //  Yaw deseado
  std::memset(&tau[0], 0, 3U * sizeof(double));
  std::memset(&b_p_d[0], 0, 3U * sizeof(double));
  s2 = tau[0];
  c1 = tau[1];
  q_d_idx_1 = tau[2];
  s1 = b_p_d[0];
  c2 = b_p_d[1];
  q_d_idx_0_tmp = b_p_d[2];
  for (int i{0}; i < 3; i++) {
    int i1;
    b_q_d_idx_0_tmp = p_d[i] - p[i];
    q_d_idx_0 = -v[i];
    s2 += a[3 * i] * b_q_d_idx_0_tmp;
    tau_tmp = 3 * i + 1;
    c1 += a[tau_tmp] * b_q_d_idx_0_tmp;
    i1 = 3 * i + 2;
    q_d_idx_1 += a[i1] * b_q_d_idx_0_tmp;
    s1 += static_cast<double>(b_a[3 * i]) * q_d_idx_0;
    c2 += static_cast<double>(b_a[tau_tmp]) * q_d_idx_0;
    q_d_idx_0_tmp += static_cast<double>(b_a[i1]) * q_d_idx_0;
  }
  tau[0] = s2 + s1;
  tau[1] = c1 + c2;
    // Limitar la aceleracion horizontal solicitada
  const double a_xy_max = 3.5;
  const double a_xy_norm = std::hypot(tau[0], tau[1]);

  if (a_xy_norm > a_xy_max) {
    const double scale = a_xy_max / a_xy_norm;
    tau[0] *= scale;
    tau[1] *= scale;
  }
  *F = masa * ((q_d_idx_1 + q_d_idx_0_tmp) + 9.81);
  //  =========================================================
  //  FUNCIONES AUXILIARES
  //  =========================================================
  s2 = 0.1019367991845056 * (tau[0] * 0.0 - tau[1]) / 2.0;
  c1 = std::cos(s2);
  s1 = std::sin(s2);
  s2 = 0.1019367991845056 * (tau[0] + tau[1] * 0.0) / 2.0;
  c2 = std::cos(s2);
  s2 = std::sin(s2);
  q_d_idx_0_tmp = c1 * c2;
  b_q_d_idx_0_tmp = s1 * s2;
  q_d_idx_0 = q_d_idx_0_tmp + b_q_d_idx_0_tmp * 0.0;
  c1 *= s2;
  s2 = s1 * c2;
  q_d_idx_1 = s2 - c1 * 0.0;
  c1 += s2 * 0.0;
  s2 = q_d_idx_0_tmp * 0.0 - b_q_d_idx_0_tmp;
  //  =========================================================
  q_d[0] = q[0] * q_d_idx_0
        + q[1] * q_d_idx_1
        + q[2] * c1
        + q[3] * s2;

  q_d[1] = q[0] * q_d_idx_1
        - q[1] * q_d_idx_0
        - q[2] * s2
        + q[3] * c1;

  q_d[2] = q[0] * c1
        + q[1] * s2
        - q[2] * q_d_idx_0
        - q[3] * q_d_idx_1;

  q_d[3] = q[0] * s2
        - q[1] * c1
        + q[2] * q_d_idx_1
        - q[3] * q_d_idx_0;

// Normalizar el cuaternion de error
double q_err_norm = std::sqrt(
    q_d[0] * q_d[0] +
    q_d[1] * q_d[1] +
    q_d[2] * q_d[2] +
    q_d[3] * q_d[3]
);

if (q_err_norm > 1e-9) {
    q_d[0] /= q_err_norm;
    q_d[1] /= q_err_norm;
    q_d[2] /= q_err_norm;
    q_d[3] /= q_err_norm;
}

// Elegir la representacion equivalente mas corta
if (q_d[0] < 0.0) {
    q_d[0] = -q_d[0];
    q_d[1] = -q_d[1];
    q_d[2] = -q_d[2];
    q_d[3] = -q_d[3];
}
  std::memset(&tau[0], 0, 3U * sizeof(double));
  std::memset(&b_p_d[0], 0, 3U * sizeof(double));
  c1 = tau[0];
  s1 = tau[1];
  c2 = tau[2];
  q_d_idx_0_tmp = b_p_d[0];
  b_q_d_idx_0_tmp = b_p_d[1];
  q_d_idx_0 = b_p_d[2];
  for (int i{0}; i < 3; i++) {
    s2 = q_d[i + 1];
    c1 += c_a[3 * i] * s2;
    q_d_idx_1 = w[i];
    q_d_idx_0_tmp += d_a[3 * i] * q_d_idx_1;
    tau_tmp = 3 * i + 1;
    s1 += c_a[tau_tmp] * s2;
    b_q_d_idx_0_tmp += d_a[tau_tmp] * q_d_idx_1;
    tau_tmp = 3 * i + 2;
    c2 += c_a[tau_tmp] * s2;
    q_d_idx_0 += d_a[tau_tmp] * q_d_idx_1;
  }
  tau[0] = c1 - q_d_idx_0_tmp;
  tau[1] = s1 - b_q_d_idx_0_tmp;
  tau[2] = c2 - q_d_idx_0;
}

// End of code generation (cuadri_quaternion_PD.cpp)
