#ifndef BEBOP_CPP_CONTROLLER__CONTROLLER_STEP_HPP_
#define BEBOP_CPP_CONTROLLER__CONTROLLER_STEP_HPP_

#include <array>
#include <cmath>

struct ControllerOutput {
    double F;
    std::array<double, 3> tau;
};

inline std::array<double, 4> euler2quat(double phi, double theta, double psi) {
    double c1 = std::cos(phi * 0.5);
    double s1 = std::sin(phi * 0.5);
    double c2 = std::cos(theta * 0.5);
    double s2 = std::sin(theta * 0.5);
    double c3 = std::cos(psi * 0.5);
    double s3 = std::sin(psi * 0.5);
    return {
        c1 * c2 * c3 + s1 * s2 * s3,
        s1 * c2 * c3 - c1 * s2 * s3,
        c1 * s2 * c3 + s1 * c2 * s3,
        c1 * c2 * s3 - s1 * s2 * c3
    };
}

inline std::array<double, 4> quat_inverse(const std::array<double, 4>& q) {
    return {q[0], -q[1], -q[2], -q[3]};
}

inline std::array<double, 4> quat_multiply(const std::array<double, 4>& q1, const std::array<double, 4>& q2) {
    double a = q1[0], b = q1[1], c = q1[2], d = q1[3];
    double e = q2[0], f = q2[1], g = q2[2], h = q2[3];
    return {
        a * e - b * f - c * g - d * h,
        a * f + b * e + c * h - d * g,
        a * g - b * h + c * e + d * f,
        a * h + b * g - c * f + d * e
    };
}

inline ControllerOutput controller_step(
    const std::array<double, 3>& p,
    const std::array<double, 3>& v,
    const std::array<double, 4>& q,
    const std::array<double, 3>& w,
    const std::array<double, 3>& p_d,
    const std::array<double, 3>& v_d,
    double psi_d,
    double m,
    double g,
    const std::array<double, 3>& Kp_pos,
    const std::array<double, 3>& Kd_pos,
    const std::array<double, 3>& Kp_att,
    const std::array<double, 3>& Kd_att)
{
    std::array<double, 3> e_p = { p_d[0] - p[0], p_d[1] - p[1], p_d[2] - p[2] };
    std::array<double, 3> e_v = { v_d[0] - v[0], v_d[1] - v[1], v_d[2] - v[2] };

    std::array<double, 3> a_des = {
        Kp_pos[0] * e_p[0] + Kd_pos[0] * e_v[0],
        Kp_pos[1] * e_p[1] + Kd_pos[1] * e_v[1],
        Kp_pos[2] * e_p[2] + Kd_pos[2] * e_v[2]
    };

    double F = m * (g + a_des[2]);

    double inv_g = 1.0 / g;
    double sin_psi = std::sin(psi_d);
    double cos_psi = std::cos(psi_d);

    double phi_d   = inv_g * ( a_des[0] * sin_psi - a_des[1] * cos_psi );
    double theta_d = inv_g * ( a_des[0] * cos_psi + a_des[1] * sin_psi );

    std::array<double, 4> q_d = euler2quat(phi_d, theta_d, psi_d);
    std::array<double, 4> q_inv = quat_inverse(q);
    std::array<double, 4> q_e   = quat_multiply(q_d, q_inv);
    std::array<double, 3> e_q   = { q_e[1], q_e[2], q_e[3] };

    std::array<double, 3> tau = {
        Kp_att[0] * e_q[0] - Kd_att[0] * w[0],
        Kp_att[1] * e_q[1] - Kd_att[1] * w[1],
        Kp_att[2] * e_q[2] - Kd_att[2] * w[2]
    };

    return {F, tau};
}

#endif  // BEBOP_CPP_CONTROLLER__CONTROLLER_STEP_HPP_
