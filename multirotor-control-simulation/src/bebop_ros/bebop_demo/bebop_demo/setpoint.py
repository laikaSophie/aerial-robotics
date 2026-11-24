#!/usr/bin/env python3

import numpy as np
import rclpy
from rclpy.node import Node
from geometry_msgs.msg import Pose, Twist
from std_msgs.msg import Int32
from rclpy.qos import QoSProfile
from tf_transformations import quaternion_from_euler, euler_from_quaternion


class TrajectoryCircle(Node):
    def __init__(self):
        super().__init__('trajectory_circle')

        # Inicialización de variables
        self.r = 0.0
        self.h = 0.0
        self.t = 0.0
        self.rt = 100.0 

        self.button_pressed = False
        self.start_time = self.get_clock().now()

        self.initial_values_stored = False

        self.state_msg = -1  

        self.declare_parameter('lider_name', 'bebop1')
        self.lider_name = self.get_parameter('lider_name').value.strip()

        qos = QoSProfile(depth=10)
        self.pub = self.create_publisher(Pose, '/goal', qos)
        self.vel_pub = self.create_publisher(Twist, '/goal_vel', qos)
        self.acc_pub = self.create_publisher(Twist, '/goal_acc', qos)

        self.ini_pos_sub = self.create_subscription(Pose, f"/{self.lider_name}/pose", self.pos_changed, qos)
        self.state_sub = self.create_subscription(Int32, "/state", self.state, qos)

        self.declare_parameter('xi', 0.0)
        self.declare_parameter('yi', 0.0)
        self.declare_parameter('zi', 0.0)
        self.declare_parameter('h', 0.0)
        self.declare_parameter('r', 0.0)
        self.declare_parameter('yawi', 0.0)
        self.declare_parameter('angular_frequency', np.pi / 48)
        self.declare_parameter('smoothing_parameter', 30.0)
        self.declare_parameter('k_xy_ref', 0.0)
        self.declare_parameter('v_xy_correction_max', 0.5)

        self.xi = self.get_parameter('xi').value
        self.yi = self.get_parameter('yi').value
        self.zi = self.get_parameter('zi').value
        self.altura = self.get_parameter('h').value
        self.radio = self.get_parameter('r').value
        self.yawi = self.get_parameter('yawi').value
        self.w = self.get_parameter('angular_frequency').value
        self.p = self.get_parameter('smoothing_parameter').value

        if self.radio < 0 or self.altura < 0:
            self.get_logger().error("El radio y la altura deben ser valores positivos.")
            raise ValueError("Parámetros inválidos.")

        self.xii = 0.0
        self.yii = 0.0
        self.zii = 0.0
        self.yawii = 0.0

        # Historial para calcular la velocidad deseada.
        self.prev_goal_t = None
        self.prev_goal_pos = None

        # Posición real y última referencia publicada.
        self.actual_pos = None
        self.last_goal_pos = None

        # Tiempo utilizado para avanzar la trayectoria.
        self.prev_progress_elapsed = None

        self.trajectory_timer = self.create_timer(1.0 / self.rt, self.trajectory_circle)

    def state(self, msg):
        self.state_msg = msg.data

        if msg.data == 1:
            self.get_logger().info("Iniciando trayectoria")

            # No iniciar sin una medida de posición real.
            if self.actual_pos is None or not hasattr(self, "initial_pose"):
                self.get_logger().error(
                    "No hay posición disponible. "
                    "No se inicia la trayectoria."
                )
                self.button_pressed = False
                return

            self.button_pressed = True
            self.r = self.radio
            self.h = self.altura
            self.t = 0.0
            self.start_time = self.get_clock().now()

            # Tomar la posición actual al comenzar cada trayectoria.
            self.xii = float(self.initial_pose.position.x)
            self.yii = float(self.initial_pose.position.y)
            self.zii = float(self.initial_pose.position.z)

            euler_angles = euler_from_quaternion([
                self.initial_pose.orientation.x,
                self.initial_pose.orientation.y,
                self.initial_pose.orientation.z,
                self.initial_pose.orientation.w
            ])
            self.yawii = float(euler_angles[2])
            self.initial_values_stored = True

            self.get_logger().info(
                f"Posición inicial: x={self.xii:.3f}, "
                f"y={self.yii:.3f}, z={self.zii:.3f}"
            )

            # La referencia inicial coincide con la curva en t = 0.
            target_z0 = self.h if self.h > 0.5 else 2.5
            z0 = self.zii + (target_z0 - self.zii) * 0.5 * (
                1.0 + np.tanh(-2.0)
            )

            initial_goal = np.array(
                [self.xii, self.yii, z0], dtype=float
            )

            self.prev_progress_elapsed = 0.0
            self.prev_goal_t = 0.0
            self.prev_goal_pos = initial_goal.copy()
            self.last_goal_pos = initial_goal.copy()

        elif msg.data == 6:
            self.get_logger().info("Reiniciando trayectoria")

            self.r = 0.0
            self.h = 0.0
            self.t = 0.0
            self.button_pressed = False
            self.start_time = self.get_clock().now()

            self.prev_progress_elapsed = None
            self.prev_goal_t = None
            self.prev_goal_pos = None
            self.last_goal_pos = None
            self.vel_pub.publish(Twist())
            self.acc_pub.publish(Twist())

        elif msg.data == 3:
            self.get_logger().info("Iniciando aterrizaje")

            self.land_start_time = self.get_clock().now()

            self.land_x = (
                self.x_current if hasattr(self, "x_current") else self.xii
            )
            self.land_y = (
                self.y_current if hasattr(self, "y_current") else self.yii
            )
            self.land_z = (
                self.z_current if hasattr(self, "z_current") else self.h
            )

            self.button_pressed = True
    def pos_changed(self, msg):
        # Conservar el mensaje para obtener la pose al iniciar.
        self.initial_pose = msg

        # Posición real actualizada por el tópico de pose.
        self.actual_pos = np.array(
            [msg.position.x, msg.position.y, msg.position.z],
            dtype=float
        )
    def trajectory_circle(self):
        if not self.button_pressed:
            return

        current_time = self.get_clock().now()
        pose_msg = Pose()

        # Aterrizaje: mantener X e Y y descender a 0.3 m/s.
        if self.state_msg == 3:
            elapsed_land = (
                current_time - self.land_start_time
            ).nanoseconds / 1e9

            z = float(max(0.0, self.land_z - 0.3 * elapsed_land))

            pose_msg.position.x = float(self.land_x)
            pose_msg.position.y = float(self.land_y)
            pose_msg.position.z = z

            q = quaternion_from_euler(0.0, 0.0, 0.0)
            pose_msg.orientation.x = float(q[0])
            pose_msg.orientation.y = float(q[1])
            pose_msg.orientation.z = float(q[2])
            pose_msg.orientation.w = float(q[3])

            self.pub.publish(pose_msg)

            vel = Twist()
            vel.linear.z = (
                -0.3
                if self.land_z - 0.3 * elapsed_land > 0.0
                else 0.0
            )
            self.vel_pub.publish(vel)
            # En aterrizaje la velocidad vertical es constante.
            self.acc_pub.publish(Twist())
            return

        elapsed_time = (
            current_time - self.start_time
        ).nanoseconds / 1e9

        # La trayectoria tarda 1.5 veces más que el tiempo paramétrico.
        factor_lentitud = 1.5
        tau = elapsed_time / factor_lentitud
        self.t = tau

        if elapsed_time >= 96.0 * factor_lentitud:
            self.get_logger().info("Trayectoria terminada")
            self.vel_pub.publish(Twist())
            self.acc_pub.publish(Twist())
            self.button_pressed = False
            return

        # Geometría de la espiral y derivadas analíticas de la escala.
        radio_efectivo = max(self.r, 1.5) * 1.5
        den = 1.0 + (tau - self.p) ** 2

        escala = radio_efectivo * (
            np.arctan(tau - self.p) + np.arctan(self.p)
        ) / np.pi
        d_escala_dtau = radio_efectivo / (np.pi * den)
        d2_escala_dtau2 = (
            -2.0 * radio_efectivo * (tau - self.p)
            / (np.pi * den ** 2)
        )

        fase = self.w * tau
        x = escala * np.cos(fase)
        y = escala * np.sin(fase)

        target_z = self.h if self.h > 0.5 else 2.5
        argumento_z = (tau - 12.0) / 6.0
        tanh_z = np.tanh(argumento_z)
        z = self.zii + (target_z - self.zii) * 0.5 * (1.0 + tanh_z)

        # Derivadas de x e y respecto a tau.
        dx_dtau = (
            d_escala_dtau * np.cos(fase)
            - escala * self.w * np.sin(fase)
        )

        dy_dtau = (
            d_escala_dtau * np.sin(fase)
            + escala * self.w * np.cos(fase)
        )

        # Segundas derivadas de x e y respecto a tau.
        d2x_dtau2 = (
            d2_escala_dtau2 * np.cos(fase)
            - 2.0 * d_escala_dtau * self.w * np.sin(fase)
            - escala * self.w ** 2 * np.cos(fase)
        )
        d2y_dtau2 = (
            d2_escala_dtau2 * np.sin(fase)
            + 2.0 * d_escala_dtau * self.w * np.cos(fase)
            - escala * self.w ** 2 * np.sin(fase)
        )

        # Derivadas de z respecto a tau.
        dz_dtau = (
            (target_z - self.zii)
            / 12.0
            * (1.0 - tanh_z ** 2)
        )
        d2z_dtau2 = (
            -(target_z - self.zii)
            * tanh_z * (1.0 - tanh_z ** 2)
            / 36.0
        )

        # Convertir a velocidad/aceleracion respecto al tiempo real:
        # tau = elapsed_time / factor_lentitud.
        # Velocidades nominales de la trayectoria.
        vx = dx_dtau / factor_lentitud
        vy = dy_dtau / factor_lentitud
        vz = dz_dtau / factor_lentitud

        # Aceleracion analitica nominal; no incluye la derivada de la
        # correccion horizontal por realimentacion usada en vx y vy.
        ax = d2x_dtau2 / (factor_lentitud ** 2)
        ay = d2y_dtau2 / (factor_lentitud ** 2)
        az = d2z_dtau2 / (factor_lentitud ** 2)

        # Corrección horizontal basada en la posición real.
        # El signo hace que la velocidad apunte hacia el objetivo.
        if self.actual_pos is not None:
            goal_x = x + self.xii
            goal_y = y + self.yii

            error_xy = np.array([
                goal_x - self.actual_pos[0],
                goal_y - self.actual_pos[1]
            ], dtype=float)

            k_xy = float(self.get_parameter('k_xy_ref').value)
            correction_limit = float(
                self.get_parameter('v_xy_correction_max').value
            )

            if k_xy < 0.0 or correction_limit < 0.0:
                raise ValueError(
                    "k_xy_ref y v_xy_correction_max deben ser no negativos."
                )

            correction_xy = k_xy * error_xy

            # Limitar la magnitud de la corrección, no la velocidad nominal.
            correction_norm = float(np.linalg.norm(correction_xy))
            if correction_norm > correction_limit and correction_norm > 0.0:
                correction_xy *= correction_limit / correction_norm

            vx += correction_xy[0]
            vy += correction_xy[1]

        # Publicar posición deseada en coordenadas globales.
        pose_msg.position.x = float(x + self.xii)
        pose_msg.position.y = float(y + self.yii)
        pose_msg.position.z = float(z)

        q = quaternion_from_euler(0.0, 0.0, 0.0)
        pose_msg.orientation.x = float(q[0])
        pose_msg.orientation.y = float(q[1])
        pose_msg.orientation.z = float(q[2])
        pose_msg.orientation.w = float(q[3])

        # Publicar velocidad deseada calculada analíticamente.
        vel = Twist()
        vel.linear.x = float(vx)
        vel.linear.y = float(vy)
        vel.linear.z = float(vz)

        self.pub.publish(pose_msg)
        self.vel_pub.publish(vel)

        acc = Twist()
        acc.linear.x = float(ax)
        acc.linear.y = float(ay)
        acc.linear.z = float(az)
        self.acc_pub.publish(acc)

        self.x_current = float(x + self.xii)
        self.y_current = float(y + self.yii)
        self.z_current = float(z)


def main(args=None):
    rclpy.init(args=args)
    traj_circle = TrajectoryCircle()
    try:
        rclpy.spin(traj_circle)
    except KeyboardInterrupt:
        pass
    finally:
        traj_circle.destroy_node()
        # rclpy installs its own SIGINT handler that shuts the context
        # down before KeyboardInterrupt reaches here on Ctrl-C, so
        # calling shutdown() unconditionally raises "rcl_shutdown
        # already called on the given context".
        if rclpy.ok():
            rclpy.shutdown()


if __name__ == '__main__':
    main()