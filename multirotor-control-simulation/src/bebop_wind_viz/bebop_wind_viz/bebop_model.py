import math
import os

import rclpy

from rclpy.node import Node
from nav_msgs.msg import Odometry
from visualization_msgs.msg import Marker, MarkerArray
from builtin_interfaces.msg import Duration


MESH_DIR = (
    "/home/chris/ws_bebop/src/bebop_ros/bebop_gz/"
    "models/parrot_bebop_2/meshes/"
)


# Velocidad visual de giro de las hélices
PROPELLER_SPEED = 120.0  # rad/s


def quat_mult(a, b):

    return (
        a[3]*b[0] + a[0]*b[3] + a[1]*b[2] - a[2]*b[1],
        a[3]*b[1] - a[0]*b[2] + a[1]*b[3] + a[2]*b[0],
        a[3]*b[2] + a[0]*b[1] - a[1]*b[0] + a[2]*b[3],
        a[3]*b[3] - a[0]*b[0] - a[1]*b[1] - a[2]*b[2]
    )


def euler_quat(r, p, y):

    cr, sr = math.cos(r/2), math.sin(r/2)
    cp, sp = math.cos(p/2), math.sin(p/2)
    cy, sy = math.cos(y/2), math.sin(y/2)

    return (
        sr*cp*cy - cr*sp*sy,
        cr*sp*cy + sr*cp*sy,
        cr*cp*sy - sr*sp*cy,
        cr*cp*cy + sr*sp*sy
    )


def rotate(q, v):

    u = q[:3]
    s = q[3]

    dot = sum(u[i]*v[i] for i in range(3))

    cross = (
        u[1]*v[2] - u[2]*v[1],
        u[2]*v[0] - u[0]*v[2],
        u[0]*v[1] - u[1]*v[0]
    )

    norm = sum(x*x for x in u)

    return tuple(
        2*dot*u[i] + (s*s-norm)*v[i] + 2*s*cross[i]
        for i in range(3)
    )


class BebopModel(Node):

    def __init__(self):

        super().__init__('bebop_model_visualizer')

        self.pub = self.create_publisher(
            MarkerArray,
            '/bebop_model',
            10
        )

        self.sub = self.create_subscription(
            Odometry,
            '/bebop1/odometry',
            self.callback,
            10
        )

        self.last_odom = None
        self.elapsed = 0.0

        self.parts = [

            # Cuerpo
            (
                "Dron_Simplificado_sin_helices_garras.glb",
                (0.08, -0.08, 0.42),
                (math.pi, 0, 0),
                (1, 1, 1),
                None,
                True,
                False
            ),

            # Garra izquierda
            (
                "garra_izq.glb",
                (-0.005, 0.005, 0.335),
                (math.pi, 0, 1.59),
                (1, 1, 1),
                None,
                True,
                False
            ),

            # Garra derecha
            (
                "garra_der.glb",
                (-0.005, 0.005, 0.335),
                (math.pi, 0, 1.59),
                (1, 1, 1),
                None,
                True,
                False
            ),

            # Hélice trasera derecha
            (
                "Helices_simpl.obj",
                (-0.25, -0.25, 0.47),
                (1.56, 0, 0),
                (0.001, 0.001, 0.001),
                (1, 0, 0),
                False,
                True
            ),

            # Hélice trasera izquierda
            (
                "Helices_simpl.obj",
                (-0.25, 0.25, 0.47),
                (1.56, 0, 0),
                (0.001, 0.001, 0.001),
                (0, 0, 1),
                False,
                True
            ),

            # Hélice delantera derecha
            (
                "Helices_simpl.obj",
                (0.25, -0.25, 0.47),
                (1.56, 0, 0),
                (0.001, 0.001, 0.001),
                (0, 1, 0),
                False,
                True
            ),

            # Hélice delantera izquierda
            (
                "Helices_simpl.obj",
                (0.25, 0.25, 0.47),
                (1.56, 0, 0),
                (0.001, 0.001, 0.001),
                (1, 1, 0),
                False,
                True
            ),
        ]

        self.timer = self.create_timer(
            1.0 / 30.0,
            self.publish_model
        )

        self.get_logger().info(
            "Visualizador del Bebop iniciado."
        )

    def callback(self, msg):

        self.last_odom = msg

    def publish_model(self):

        if self.last_odom is None:
            return

        self.elapsed += 1.0 / 30.0

        msg = self.last_odom

        p = msg.pose.pose.position
        o = msg.pose.pose.orientation

        q = (o.x, o.y, o.z, o.w)

        array = MarkerArray()

        for i, part in enumerate(self.parts):

            (
                filename,
                offset,
                rpy,
                scale,
                color,
                embedded,
                rotating
            ) = part

            path = os.path.join(MESH_DIR, filename)

            marker = Marker()

            marker.header = msg.header

            marker.ns = "bebop_model"
            marker.id = i

            marker.type = Marker.MESH_RESOURCE
            marker.action = Marker.ADD

            marker.mesh_resource = "file://" + path

            marker.mesh_use_embedded_materials = embedded

            rel_q = euler_quat(*rpy)

            if rotating:

                angle = PROPELLER_SPEED * self.elapsed

                spin_q = euler_quat(0, 0, angle)

                local_q = quat_mult(spin_q, rel_q)

            else:

                local_q = rel_q

            world_q = quat_mult(q, local_q)

            world_offset = rotate(q, offset)

            marker.pose.position.x = float(p.x + world_offset[0])
            marker.pose.position.y = float(p.y + world_offset[1])
            marker.pose.position.z = float(p.z + world_offset[2])

            marker.pose.orientation.x = float(world_q[0])
            marker.pose.orientation.y = float(world_q[1])
            marker.pose.orientation.z = float(world_q[2])
            marker.pose.orientation.w = float(world_q[3])

            marker.scale.x = float(scale[0])
            marker.scale.y = float(scale[1])
            marker.scale.z = float(scale[2])

            marker.color.r = 1.0
            marker.color.g = 1.0
            marker.color.b = 1.0
            marker.color.a = 1.0

            if color is not None:

                marker.color.r = float(color[0])
                marker.color.g = float(color[1])
                marker.color.b = float(color[2])

                marker.mesh_use_embedded_materials = False

            marker.lifetime = Duration(
                sec=0,
                nanosec=0
            )

            array.markers.append(marker)

        self.pub.publish(array)


def main(args=None):

    rclpy.init(args=args)

    node = BebopModel()

    try:
        rclpy.spin(node)

    except KeyboardInterrupt:
        pass

    node.destroy_node()
    rclpy.shutdown()


if __name__ == '__main__':
    main()
