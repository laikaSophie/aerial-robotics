/*
 * Control_Masa_variable.c
 * Implementacion C nativa del controlador adaptativo.
 *
 * Mantiene las ecuaciones del modelo MATLAB, pero recibe las referencias
 * p_d, v_d y a_d desde ROS. El estado x contiene VELOCIDAD FISICA.
 * Convencion de cuaternion: [w, x, y, z].
 * Matrices 3x3 almacenadas en orden column-major, como MATLAB/Coder.
 */
#include "Control_Masa_variable.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define GRAVITY 9.81
#define FD_STEP 1.0e-4
#define NOMINAL_MASS 5.0

//control pasividad
static const double Dv[3] = {16.2, 16.2, 20.9}; // ganancia velocidad
static const double Kp[3] = {20.0*1, 20.0*1, 28.8}; // ganancia posicion
static const double J[3]  = {0.068337, 0.089377, 0.063869}; //inercia
static const double KR[3] = {3.17569*1, 4.33160*1, 1.53350*1}; //ganancia actitud
static const double Dw[3] = {0.816606, 1.113840, 0.552060}; //ganancia velocidad angular

static double dot3(const double a[3], const double b[3])
{
  return a[0]*b[0] + a[1]*b[1] + a[2]*b[2];
}

static double norm3(const double a[3])
{
  return sqrt(dot3(a, a));
}

static void cross3(const double a[3], const double b[3], double out[3])
{
  out[0] = a[1]*b[2] - a[2]*b[1];
  out[1] = a[2]*b[0] - a[0]*b[2];
  out[2] = a[0]*b[1] - a[1]*b[0];
}

static void mat3_vec(const double A[9], const double x[3], double y[3])
{
  /* A[row + 3*col] */
  int r;
  for (r = 0; r < 3; ++r)
    y[r] = A[r]*x[0] + A[r+3]*x[1] + A[r+6]*x[2];
}

static void mat3_mul(const double A[9], const double B[9], double C[9])
{
  int r, c, k;
  for (c = 0; c < 3; ++c) {
    for (r = 0; r < 3; ++r) {
      double s = 0.0;
      for (k = 0; k < 3; ++k)
        s += A[r + 3*k] * B[k + 3*c];
      C[r + 3*c] = s;
    }
  }
}

static void mat3_transpose(const double A[9], double AT[9])
{
  int r, c;
  for (c = 0; c < 3; ++c)
    for (r = 0; r < 3; ++r)
      AT[r + 3*c] = A[c + 3*r];
}

static void skew_part(double A[9])
{
  int r, c;
  for (c = 0; c < 3; ++c) {
    for (r = 0; r < 3; ++r) {
      if (r < c) {
        const double s = 0.5 * (A[r + 3*c] - A[c + 3*r]);
        A[r + 3*c] = s;
        A[c + 3*r] = -s;
      }
    }
  }
  A[0] = A[4] = A[8] = 0.0;
}

static void vee_skew(const double S[9], double w[3])
{
  w[0] = S[2 + 3*1]; /* S(3,2) */
  w[1] = S[0 + 3*2]; /* S(1,3) */
  w[2] = S[1 + 3*0]; /* S(2,1) */
}

static void quat_normalize(double q[4])
{
  const double n = sqrt(q[0]*q[0] + q[1]*q[1] + q[2]*q[2] + q[3]*q[3]);
  if (!isfinite(n) || n < 1.0e-12) {
    q[0] = 1.0; q[1] = q[2] = q[3] = 0.0;
  } else {
    int i;
    for (i = 0; i < 4; ++i) q[i] /= n;
  }
}

static void quat_to_rot(const double q_in[4], double R[9])
{
  double q[4] = {q_in[0], q_in[1], q_in[2], q_in[3]};
  double w, x, y, z;
  quat_normalize(q);
  w = q[0]; x = q[1]; y = q[2]; z = q[3];
  R[0] = 1.0 - 2.0*(y*y + z*z);
  R[1] = 2.0*(x*y + w*z);
  R[2] = 2.0*(x*z - w*y);
  R[3] = 2.0*(x*y - w*z);
  R[4] = 1.0 - 2.0*(x*x + z*z);
  R[5] = 2.0*(y*z + w*x);
  R[6] = 2.0*(x*z + w*y);
  R[7] = 2.0*(y*z - w*x);
  R[8] = 1.0 - 2.0*(x*x + y*y);
}

static void rot_to_quat(const double R[9], double q[4])
{
  const double r00 = R[0], r11 = R[4], r22 = R[8];
  const double tr = r00 + r11 + r22;
  if (tr > 0.0) {
    const double s = 2.0*sqrt(fmax(tr + 1.0, 1.0e-15));
    q[0] = 0.25*s;
    q[1] = (R[5] - R[7])/s;
    q[2] = (R[6] - R[2])/s;
    q[3] = (R[1] - R[3])/s;
  } else if (r00 > r11 && r00 > r22) {
    const double s = 2.0*sqrt(fmax(1.0 + r00 - r11 - r22, 1.0e-15));
    q[0] = (R[5] - R[7])/s;
    q[1] = 0.25*s;
    q[2] = (R[3] + R[1])/s;
    q[3] = (R[6] + R[2])/s;
  } else if (r11 > r22) {
    const double s = 2.0*sqrt(fmax(1.0 - r00 + r11 - r22, 1.0e-15));
    q[0] = (R[6] - R[2])/s;
    q[1] = (R[3] + R[1])/s;
    q[2] = 0.25*s;
    q[3] = (R[7] + R[5])/s;
  } else {
    const double s = 2.0*sqrt(fmax(1.0 - r00 - r11 + r22, 1.0e-15));
    q[0] = (R[1] - R[3])/s;
    q[1] = (R[6] + R[2])/s;
    q[2] = (R[7] + R[5])/s;
    q[3] = 0.25*s;
  }
  quat_normalize(q);
}

static void desired_rotation(const double force[3], double Rd[9])
{
  double b3[3], b1c[3] = {1.0, 0.0, 0.0};
  double b2[3], b1[3];
  double fn = norm3(force);
  double n;
  int r;

  if (!isfinite(fn) || fn < 1.0e-10) {
    b3[0] = 0.0; b3[1] = 0.0; b3[2] = 1.0;
  } else {
    b3[0] = force[0]/fn;
    b3[1] = force[1]/fn;
    b3[2] = force[2]/fn;
  }

  /* Igual que desired_rotation_from_force() del MATLAB: psi_d = 0. */
  cross3(b3, b1c, b2);
  n = norm3(b2);
  if (n < 1.0e-8) {
    b1c[0] = 0.0; b1c[1] = 1.0; b1c[2] = 0.0;
    cross3(b3, b1c, b2);
    n = norm3(b2);
  }
  if (!isfinite(n) || n < 1.0e-10) {
    /* Respaldo adicional para evitar una base degenerada. */
    b1c[0] = 0.0; b1c[1] = 0.0; b1c[2] = 1.0;
    cross3(b3, b1c, b2);
    n = norm3(b2);
  }
  for (r = 0; r < 3; ++r) b2[r] /= n;

  cross3(b2, b3, b1);
  n = norm3(b1);
  if (!isfinite(n) || n < 1.0e-10) {
    b1[0] = 1.0; b1[1] = 0.0; b1[2] = 0.0;
  } else {
    for (r = 0; r < 3; ++r) b1[r] /= n;
  }

  /* Columnas de Rd = [b1 b2 b3], en almacenamiento column-major. */
  for (r = 0; r < 3; ++r) {
    Rd[r]     = b1[r];
    Rd[r + 3] = b2[r];
    Rd[r + 6] = b3[r];
  }
}

static void force_from_state(const double p[3], const double v[3],
                             const double p_ref[3], const double v_ref[3],
                             const double a_ref[3], double mhat,
                             double force[3])
{
  int i;
  for (i = 0; i < 3; ++i) {
    const double ep = p[i] - p_ref[i];
    const double ev = v[i] - v_ref[i];
    force[i] = mhat*a_ref[i] - Kp[i]*ep - Dv[i]*ev;
  }
}

static void omega_from_Rdot(const double Rdes[9], const double Rdot[9],
                            double omega[3])
{
  double Rt[9], M[9];
  mat3_transpose(Rdes, Rt);
  mat3_mul(Rt, Rdot, M);
  skew_part(M);
  vee_skew(M, omega);
}

static void omega_at_offset(const double R_at_offset[9],
                            const double R_center[9], double h,
                            int forward, double omega[3])
{
  double R_at_T[9], delta[9], M[9];
  int i;
  mat3_transpose(R_at_offset, R_at_T);
  for (i = 0; i < 9; ++i) {
    delta[i] = forward
      ? (R_at_offset[i] - R_center[i])/h
      : (R_center[i] - R_at_offset[i])/h;
  }
  mat3_mul(R_at_T, delta, M);
  skew_part(M);
  vee_skew(M, omega);
}

static void quat_error(const double q[4], const double qd[4], double qe[4])
{
  /* qe = conj(q) (*) qd, Hamilton product, [w,x,y,z]. */
  const double aw = q[0], ax = -q[1], ay = -q[2], az = -q[3];
  const double bw = qd[0], bx = qd[1], by = qd[2], bz = qd[3];
  qe[0] = aw*bw - ax*bx - ay*by - az*bz;
  qe[1] = aw*bx + ax*bw + ay*bz - az*by;
  qe[2] = aw*by - ax*bz + ay*bw + az*bx;
  qe[3] = aw*bz + ax*by - ay*bx + az*bw;
  quat_normalize(qe);
  if (qe[0] < 0.0) {
    int i;
    for (i = 0; i < 4; ++i) qe[i] = -qe[i];
  }
}

void Control_Masa_variable(double t, const double x[14],
                           const double p_d[3], const double v_d[3],
                           const double a_d[3], double dx[14],
                           struct0_T *ctrl)
{
  double p[3], v[3], q[4], omega[3], mhat;
  double ep[3], ev[3], a_ref[3], Fd[3];
  double R[9], b3[3], Rd[9], qd[4], qe[4];
  double T, v_dot_now[3];
  double pp[3], vp[3], pm[3], vm[3];
  double pdp[3], vdp[3], pdm[3], vdm[3];
  double Fdp[3], Fdm[3], Rdp[9], Rdm[9];
  double Rd_dot[9], Omega_d[3], Omega_p[3], Omega_m[3], Omega_d_dot[3];
  double Rt[9], C[9], omega_d[3], omega_d_dot[3], eomega[3];
  double Jomega[3], gyro[3], tau[3], dm;
  double tmp[3], tmp2[3];
  double h = FD_STEP;
  int i;

  if (dx) memset(dx, 0, 14U*sizeof(double));
  if (!x || !p_d || !v_d || !a_d || !dx || !ctrl) return;

  for (i = 0; i < 3; ++i) {
    p[i] = x[i];
    v[i] = x[i+3];              /* x guarda velocidad fisica, no error. */
    omega[i] = x[i+10];
    ep[i] = p[i] - p_d[i];
    ev[i] = v[i] - v_d[i];
    a_ref[i] = a_d[i] + ((i == 2) ? GRAVITY : 0.0);
    ctrl->ep[i] = ep[i];
    ctrl->ev[i] = ev[i];
  }

  mhat = x[13];
  if (!isfinite(mhat) || mhat < 0.1) mhat = 0.1;

  for (i = 0; i < 4; ++i) q[i] = x[i+6];
  quat_normalize(q);
  quat_to_rot(q, R);

  /* Fuerza virtual de la ecuacion MATLAB: mhat*(ad+g*e3)-Kp*ep-Dv*ev. */
  force_from_state(p, v, p_d, v_d, a_ref, mhat, Fd);
  desired_rotation(Fd, Rd);
  rot_to_quat(Rd, qd);

  /* b3 = R*e3: tercer eje del cuerpo expresado en el marco global. */
  b3[0] = R[6]; b3[1] = R[7]; b3[2] = R[8];
  T = fmax(dot3(Fd, b3), 0.0);

  /*
   * Prediccion local para Rd(t +/- h), equivalente a MATLAB.
   * La masa usada en v_dot_now es la masa nominal de diseno par.m=5 kg,
   * no mhat: asi estaba definido el predictor en dynamics() de MATLAB.
   */
  for (i = 0; i < 3; ++i)
    v_dot_now[i] = (T*b3[i] - NOMINAL_MASS*GRAVITY*((i == 2) ? 1.0 : 0.0))
                   / NOMINAL_MASS;

  for (i = 0; i < 3; ++i) {
    pp[i] = p[i] + h*v[i];
    vp[i] = v[i] + h*v_dot_now[i];
    pm[i] = p[i] - h*v[i];
    vm[i] = v[i] - h*v_dot_now[i];

    /* Aproximacion local de las referencias en t +/- h. */
    pdp[i] = p_d[i] + h*v_d[i] + 0.5*h*h*a_d[i];
    vdp[i] = v_d[i] + h*a_d[i];
    pdm[i] = p_d[i] - h*v_d[i] + 0.5*h*h*a_d[i];
    vdm[i] = v_d[i] - h*a_d[i];
  }

  force_from_state(pp, vp, pdp, vdp, a_ref, mhat, Fdp);
  force_from_state(pm, vm, pdm, vdm, a_ref, mhat, Fdm);
  desired_rotation(Fdp, Rdp);
  desired_rotation(Fdm, Rdm);

  /* Rd_dot, Omega_d y Omega_d_dot por diferencias centrales. */
  for (i = 0; i < 9; ++i) Rd_dot[i] = (Rdp[i] - Rdm[i])/(2.0*h);
  omega_from_Rdot(Rd, Rd_dot, Omega_d);
  omega_at_offset(Rdp, Rd, h, 1, Omega_p);
  omega_at_offset(Rdm, Rd, h, 0, Omega_m);
  for (i = 0; i < 3; ++i)
    Omega_d_dot[i] = (Omega_p[i] - Omega_m[i])/(2.0*h);

  /* C = R' Rd; omega_d y su derivada en el marco del cuerpo actual. */
  mat3_transpose(R, Rt);
  mat3_mul(Rt, Rd, C);
  mat3_vec(C, Omega_d, omega_d);
  cross3(omega, omega_d, tmp);
  mat3_vec(C, Omega_d_dot, tmp2);
  for (i = 0; i < 3; ++i) {
    omega_d_dot[i] = -tmp[i] + tmp2[i];
    eomega[i] = omega[i] - omega_d[i];
  }

  quat_error(q, qd, qe);
  for (i = 0; i < 3; ++i) {
    ctrl->qev[i] = qe[i+1];
    ctrl->eomega[i] = eomega[i];
  }

  /* Torque: omega x (J omega) + J omega_d_dot + KR*qev - Dw*eomega. */
  for (i = 0; i < 3; ++i) Jomega[i] = J[i]*omega[i];
  cross3(omega, Jomega, gyro);
  for (i = 0; i < 3; ++i) {
    tau[i] = gyro[i] + J[i]*omega_d_dot[i]
             + KR[i]*qe[i+1] - Dw[i]*eomega[i];
    ctrl->tau[i] = tau[i];
  }

  /* Ley adaptativa original: no se cambia gamma_m ni c. */
  dm = 0.0;
  for (i = 0; i < 3; ++i)
    dm += -0.05*(0.5*ev[i] + 0.5*ep[i])*a_ref[i]; //original 0.05*(ev + 0.1ep)*a_ref

  ctrl->T = T;
  for (i = 0; i < 9; ++i) ctrl->Rd[i] = Rd[i];

  /* Derivadas del estado (dx[13] es la unica que usa el nodo). */
  for (i = 0; i < 3; ++i) {
    dx[i] = v[i];
    dx[i+3] = (T*b3[i] - mhat*GRAVITY*((i == 2) ? 1.0 : 0.0))/mhat;
  }
  dx[6] = -0.5*(q[1]*omega[0] + q[2]*omega[1] + q[3]*omega[2]);
  dx[7] =  0.5*(q[0]*omega[0] + q[2]*omega[2] - q[3]*omega[1]);
  dx[8] =  0.5*(q[0]*omega[1] + q[3]*omega[0] - q[1]*omega[2]);
  dx[9] =  0.5*(q[0]*omega[2] + q[1]*omega[1] - q[2]*omega[0]);
  cross3(omega, Jomega, gyro);
  for (i = 0; i < 3; ++i) dx[i+10] = (tau[i] - gyro[i])/J[i];
  dx[13] = dm;

  /* Diagnostico cada 100 llamadas (aprox. 1 s a 100 Hz). */
  {
    static unsigned int diag_count = 0;
    if (++diag_count % 100U == 0U) {
      printf("[MASS_CTRL] t=%.3f mhat=%.4f | epz=%.4f evz=%.4f adz=%.4f "
             "dm=%.5f | F=[%.3f %.3f %.3f] T=%.3f | "
             "Od=[%.3f %.3f %.3f] Odd=[%.3f %.3f %.3f] | "
             "qe=[%.4f %.4f %.4f] ew=[%.3f %.3f %.3f] "
             "tau=[%.3f %.3f %.3f]\n",
             t, mhat, ep[2], ev[2], a_d[2], dm,
             Fd[0], Fd[1], Fd[2], T,
             Omega_d[0], Omega_d[1], Omega_d[2],
             Omega_d_dot[0], Omega_d_dot[1], Omega_d_dot[2],
             qe[1], qe[2], qe[3],
             eomega[0], eomega[1], eomega[2],
             tau[0], tau[1], tau[2]);
      fflush(stdout);
    }
  }
}
