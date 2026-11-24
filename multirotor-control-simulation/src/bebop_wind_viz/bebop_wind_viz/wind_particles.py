import random

import rclpy
from rclpy.node import Node
import time
import math
from nav_msgs.msg import Odometry
from visualization_msgs.msg import Marker, MarkerArray
from geometry_msgs.msg import Point, Vector3


class WindParticles(Node):

    def __init__(self):
        super().__init__('wind_particles')

        # Parametros del viento
        self.declare_parameter('wind_x', 0.0)
        self.declare_parameter('wind_y', 1.0)
        self.declare_parameter('wind_z', 0.0)

        # Parametros de visualizacion
        self.declare_parameter('particle_count', 100)
        self.declare_parameter('update_rate', 20.0)

        # Viento suavizado que utilizarán las partículas
        self.wind_x = 0.0
        self.wind_y = 0.0
        self.wind_z = 0.0

        # Último vector recibido directamente de Gazebo
        self.wind_raw_x = 0.0
        self.wind_raw_y = 0.0
        self.wind_raw_z = 0.0

        # Filtro temporal
        self.wind_filter_tau = 0.20
        self.wind_last_time = None
        self.wind_received = False

        self.wind_received = False

        self.wind_sub = self.create_subscription(
            Vector3,
            '/world/bebop/wind_velocity',
            self.wind_callback,
            10
        )

        self.particle_count = self.get_parameter(
            'particle_count').value

        self.update_rate = self.get_parameter(
            'update_rate').value

        self.dt = 1.0 / self.update_rate

        # Posicion del dron
        self.drone_position = [0.0, 0.0, 0.0]
        self.frame_id = 'odom'
        self.odom_received = False

        # Dominio de particulas alrededor del dron
        self.limits = [2.0, 3.0, 1.5]

        # Inicializacion de particulas
        self.particles = []

        for _ in range(self.particle_count):
            self.particles.append([
                random.uniform(-self.limits[0], self.limits[0]),
                random.uniform(-self.limits[1], self.limits[1]),
                random.uniform(-self.limits[2], self.limits[2])
            ])

        # Suscripcion a la odometria
        self.odom_sub = self.create_subscription(
            Odometry,
            '/bebop1/odometry',
            self.odom_callback,
            10
        )

        # Publicador de particulas
        self.marker_pub = self.create_publisher(
            MarkerArray,
            '/wind_particles',
            10
        )

        # Actualizacion periodica
        self.timer = self.create_timer(
            self.dt,
            self.update_particles
        )

        self.get_logger().info(
            'Visualizacion de particulas de viento iniciada.'
        )

    def odom_callback(self, msg):

        p = msg.pose.pose.position

        self.drone_position = [
            p.x,
            p.y,
            p.z
        ]

        if msg.header.frame_id:
            self.frame_id = msg.header.frame_id

        self.odom_received = True

    def update_particles(self):

        if not self.odom_received:
            return

        markers = MarkerArray()

        for i, particle in enumerate(self.particles):

            # Movimiento de las particulas por el viento
            particle[0] += self.wind_x * self.dt
            particle[1] += self.wind_y * self.dt
            particle[2] += self.wind_z * self.dt

            # Reciclaje al salir del dominio
            for axis in range(3):

                limit = self.limits[axis]

                if particle[axis] > limit:
                    particle[axis] = -limit

                elif particle[axis] < -limit:
                    particle[axis] = limit

            marker = Marker()

            marker.header.frame_id = self.frame_id
            marker.header.stamp = self.get_clock().now().to_msg()

            marker.ns = 'wind_particles'
            marker.id = i

            marker.type = Marker.SPHERE
            marker.action = Marker.ADD

            # Posicion respecto al dron
            marker.pose.position.x = (
                self.drone_position[0] + particle[0]
            )

            marker.pose.position.y = (
                self.drone_position[1] + particle[1]
            )

            marker.pose.position.z = (
                self.drone_position[2] + particle[2]
            )

            marker.pose.orientation.w = 1.0

            # Tamano de las particulas
            marker.scale.x = 0.045
            marker.scale.y = 0.045
            marker.scale.z = 0.045

            # Apariencia
            marker.color.r = 0.2
            marker.color.g = 0.8
            marker.color.b = 1.0
            marker.color.a = 0.9

            markers.markers.append(marker)

        self.marker_pub.publish(markers)

    def wind_callback(self, msg):

        now = time.monotonic()

        self.wind_raw_x = msg.x
        self.wind_raw_y = msg.y
        self.wind_raw_z = msg.z

        if not self.wind_received:
            self.wind_x = msg.x
            self.wind_y = msg.y
            self.wind_z = msg.z

            self.wind_last_time = now
            self.wind_received = True
            return

        dt = now - self.wind_last_time
        self.wind_last_time = now

        if dt <= 0.0:
            return

        tau = self.wind_filter_tau

        alpha = 1.0 - math.exp(-dt / tau)

        self.wind_x += alpha * (msg.x - self.wind_x)
        self.wind_y += alpha * (msg.y - self.wind_y)
        self.wind_z += alpha * (msg.z - self.wind_z)


def main(args=None):

    rclpy.init(args=args)

    node = WindParticles()

    try:
        rclpy.spin(node)

    except KeyboardInterrupt:
        pass

    node.destroy_node()
    rclpy.shutdown()


if __name__ == '__main__':
    main()
