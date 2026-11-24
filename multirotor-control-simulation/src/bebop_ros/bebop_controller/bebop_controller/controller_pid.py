#!/usr/bin/env python3

import rclpy
from rclpy.node import Node
from rclpy.qos import QoSProfile
from geometry_msgs.msg import Pose
from std_msgs.msg import Bool, Int32
from actuator_msgs.msg import Actuators
import numpy as np
from tf_transformations import euler_from_quaternion

class QuadrotorQuaternionPD(Node):
    class State:
        IDLE = 0
        AUTOMATIC = 1
        TAKING_OFF = 2
        LANDING = 3
        EMERGENCY_STOP = 4

    def __init__(self):
        super().__init__('controller_pd_quaternion')

        # 1. Definir QoS primero para que esté disponible en todos los publicadores
        self.qos = QoSProfile(depth=10)

        # 2. Publicadores y suscriptores
        self.motor_pub = self.create_publisher(Actuators, '/bebop1/command/motor_speed', self.qos)
        self.cmd_enable = self.create_publisher(Bool, '/bebop1/enable', self.qos)

        self.pos_sub = self.create_subscription(Pose, '/bebop1/pose', self.pos_cb, self.qos)
        self.goal_sub = self.create_subscription(Pose, '/goal', self.goal_cb, self.qos)
        self.state_sub = self.create_subscription(Int32, '/state', self.state_cb, self.qos)

        # 3. Parámetros del dron físico
        self.m = 1.610
        self.g = 9.81
        self.J = np.diag([0.068337, 0.089377, 0.063869])

        # Parámetros sintonizados (MATLAB PD)
        Ts_pos = 2.0
        Ts_att = 0.5
        zeta_pos = 0.9
        zeta_att = 0.8

        wn_pos = 4.0 / (zeta_pos * Ts_pos)
        wn_att = 4.0 / (zeta_att * Ts_att)

        kp_pos_val = wn_pos**2
        kd_pos_val = 2.0 * zeta_pos * wn_pos
        self.Kp_pos = np.diag([kp_pos_val, kp_pos_val, kp_pos_val])
        self.Kd_pos = np.diag([kd_pos_val, kd_pos_val, kd_pos_val])

        self.Kp_att = np.diag([
            self.J[0, 0] * wn_att**2,
            self.J[1, 1] * wn_att**2,
            self.J[2, 2] * wn_att**2
        ])
        self.Kd_att = np.diag([
            2.0 * zeta_att * wn_att * self.J[0, 0],
            2.0 * zeta_att * wn_att * self.J[1, 1],
            2.0 * zeta_att * wn_att * self.J[2, 2]
        ])

        # Geometría y constantes de motor
        self.km = 7.791e-05
        self.k_tau = 0.025
        self.dx = 0.22
        self.dy = 0.22
        self.max_omega = 660.0

        # Matriz mezcladora M (F, tau_x, tau_y, tau_z -> omega^2)
        M = np.array([
            [self.km,              self.km,             self.km,            self.km],
            [-self.dy * self.km,   self.dy * self.km,  -self.dy * self.km,  self.dy * self.km],
            [-self.dx * self.km,  -self.dx * self.km,   self.dx * self.km,  self.dx * self.km],
            [self.k_tau * self.km, -self.k_tau * self.km, -self.k_tau * self.km, self.k_tau * self.km]
        ])
        self.inv_M = np.linalg.inv(M)

        # Frecuencia
        self.frequency = 100.0  # 100 Hz
        self.dt = 1.0 / self.frequency

        # Estados iniciales
        self.state = self.State.IDLE
        self.enable = False
        self.current_pose = None
        self.prev_pose = None
        self.prev_q = None
        self.goal = None
        self.takeoff_height = 1.0

        # Timer
        self.timer = self.create_timer(self.dt, self.control_loop)
        self.get_logger().info('Controlador PD de Cuaterniones (MATLAB port) inicializado sin errores.')

    def pos_cb(self, msg):
        self.current_pose = msg

    def goal_cb(self, msg):
        self.goal = msg

    def state_cb(self, msg):
        new_state = msg.data
        if new_state == self.State.IDLE:
            self.state = self.State.IDLE
            self.enable = False
        elif new_state in [self.State.AUTOMATIC, self.State.TAKING_OFF, self.State.LANDING]:
            self.state = new_state
            self.enable = True
        elif new_state == self.State.EMERGENCY_STOP:
            self.state = self.State.EMERGENCY_STOP
            self.enable = False
        self.cmd_enable.publish(Bool(data=self.enable))
        self.get_logger().info(f'Estado cambiado a: {self.state}, Enable: {self.enable}')

    def euler2quat(self, phi, theta, psi):
        c1, s1 = np.cos(phi / 2.0), np.sin(phi / 2.0)
        c2, s2 = np.cos(theta / 2.0), np.sin(theta / 2.0)
        c3, s3 = np.cos(psi / 2.0), np.sin(psi / 2.0)
        q0 = c1 * c2 * c3 + s1 * s2 * s3
        q1 = s1 * c2 * c3 - c1 * s2 * s3
        q2 = c1 * s2 * c3 + s1 * c2 * s3
        q3 = c1 * c2 * s3 - s1 * s2 * c3
        return np.array([q0, q1, q2, q3])

    def quat_multiply(self, q1, q2):
        a, b, c, d = q1
        e, f, g, h = q2
        return np.array([
            a*e - b*f - c*g - d*h,
            a*f + b*e + c*h - d*g,
            a*g - b*h + c*e + d*f,
            a*h + b*g - c*f + d*e
        ])

    def quat_inverse(self, q):
        return np.array([q[0], -q[1], -q[2], -q[3]])

    def send_motor_speeds(self, w0, w1, w2, w3):
        msg = Actuators()
        msg.velocity = [float(w0), float(w1), float(w2), float(w3)]
        self.motor_pub.publish(msg)

    def control_loop(self):
        if not self.enable or self.current_pose is None:
            self.send_motor_speeds(0.0, 0.0, 0.0, 0.0)
            return

        # 1. Estado actual: p, q, v, w
        p = np.array([
            self.current_pose.position.x,
            self.current_pose.position.y,
            self.current_pose.position.z
        ])
        q = np.array([
            self.current_pose.orientation.w,
            self.current_pose.orientation.x,
            self.current_pose.orientation.y,
            self.current_pose.orientation.z
        ])

        # Derivación de velocidad
        if self.prev_pose is None:
            self.prev_pose = p
            self.prev_q = q
            v = np.zeros(3)
            w = np.zeros(3)
        else:
            v = (p - self.prev_pose) / self.dt
            self.prev_pose = p
            dq = self.quat_multiply(q, self.quat_inverse(self.prev_q))
            w = 2.0 * dq[1:4] / self.dt
            self.prev_q = q

        # 2. Referencias
        p_d = np.copy(p)
        v_d = np.zeros(3)
        psi_d = 0.0

        if self.state == self.State.TAKING_OFF:
            p_d[2] = self.takeoff_height
        elif self.state == self.State.LANDING:
            p_d[2] = 0.05
        elif self.state == self.State.AUTOMATIC and self.goal is not None:
            p_d = np.array([self.goal.position.x, self.goal.position.y, self.goal.position.z])
            _, _, psi_d = euler_from_quaternion([
                self.goal.orientation.x, self.goal.orientation.y,
                self.goal.orientation.z, self.goal.orientation.w
            ])

        # 3. Control PD Posición
        e_p = p_d - p
        e_v = v_d - v
        a_des = self.Kp_pos @ e_p + self.Kd_pos @ e_v

        # 4. Empuje Total
        F = self.m * (self.g + a_des[2])
        F = max(0.0, F)

        # 5. Ángulos deseados
        phi_d = (1.0 / self.g) * (a_des[0] * np.sin(psi_d) - a_des[1] * np.cos(psi_d))
        theta_d = (1.0 / self.g) * (a_des[0] * np.cos(psi_d) + a_des[1] * np.sin(psi_d))
        phi_d = np.clip(phi_d, -0.35, 0.35)
        theta_d = np.clip(theta_d, -0.35, 0.35)

        # 6. Cuaternión deseado y Error
        q_d = self.euler2quat(phi_d, theta_d, psi_d)
        q_inv = self.quat_inverse(q)
        q_e = self.quat_multiply(q_d, q_inv)
        e_q = q_e[1:4]

        # 7. Momentos de actitud tau
        tau = self.Kp_att @ e_q - self.Kd_att @ w

        # 8. Asignación de motores (Mixer)
        wrench = np.array([F, tau[0], tau[1], tau[2]])
        omega_sq = self.inv_M @ wrench

        omega = np.sqrt(np.maximum(0.0, omega_sq))
        omega = np.clip(omega, 0.0, self.max_omega)

        self.send_motor_speeds(omega[0], omega[1], omega[2], omega[3])

def main(args=None):
    rclpy.init(args=args)
    node = QuadrotorQuaternionPD()
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        if rclpy.ok():
            rclpy.shutdown()

if __name__ == '__main__':
    main()