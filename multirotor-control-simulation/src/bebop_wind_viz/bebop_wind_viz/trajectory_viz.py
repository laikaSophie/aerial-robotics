import rclpy

from rclpy.node import Node
from geometry_msgs.msg import Pose, Point
from nav_msgs.msg import Odometry
from visualization_msgs.msg import Marker


class TrajectoryVisualizer(Node):

    def __init__(self):
        super().__init__('trajectory_visualizer')

        self.frame_id = None
        self.last_sim_time = None

        self.desired_points = []
        self.real_points = []

        self.max_points = 25000

        self.desired_sub = self.create_subscription(
            Pose,
            '/goal',
            self.desired_callback,
            10
        )

        self.real_sub = self.create_subscription(
            Pose,
            '/bebop1/pose',
            self.real_callback,
            10
        )

        self.odom_sub = self.create_subscription(
            Odometry,
            '/bebop1/odometry',
            self.odom_callback,
            10
        )

        self.desired_pub = self.create_publisher(
            Marker,
            '/desired_trajectory',
            10
        )

        self.real_pub = self.create_publisher(
            Marker,
            '/real_trajectory',
            10
        )
        self.startup_clear_count = 30
        self.timer = self.create_timer(0.1, self.publish_markers)

        self.get_logger().info(
            'Visualizador de trayectorias iniciado.'
        )

    def clear_trajectories(self):
        for marker_id, publisher in [
            (0, self.desired_pub),
            (1, self.real_pub)
        ]:
            marker = Marker()
            marker.header.frame_id = self.frame_id
            marker.header.stamp = self.get_clock().now().to_msg()
            marker.ns = 'trajectories'
            marker.id = marker_id
            marker.action = Marker.DELETE
            publisher.publish(marker)
        self.desired_points.clear()
        self.real_points.clear()
        self.get_logger().info(
            'Trayectorias anteriores eliminadas de RViz.'
        )
        
    def odom_callback(self, msg):
        self.frame_id = msg.header.frame_id
        current_time = (
            msg.header.stamp.sec +
            msg.header.stamp.nanosec * 1e-9
        )
        if (
            self.last_sim_time is not None
            and current_time < self.last_sim_time
        ):
            self.clear_trajectories()
            self.startup_clear_count = 30
            self.get_logger().info(
                f'Reinicio detectado: {self.last_sim_time:.2f} '
                f'-> {current_time:.2f} s'
            )
        self.last_sim_time = current_time

    def desired_callback(self, msg):

        point = Point()
        point.x = float(msg.position.x)
        point.y = float(msg.position.y)
        point.z = float(msg.position.z)

        self.desired_points.append(point)

        if len(self.desired_points) > self.max_points:
            self.desired_points.pop(0)

    def real_callback(self, msg):

        point = Point()
        point.x = float(msg.position.x)
        point.y = float(msg.position.y)
        point.z = float(msg.position.z)

        self.real_points.append(point)

        if len(self.real_points) > self.max_points:
            self.real_points.pop(0)

    def create_marker(self, marker_id, points, color):

        marker = Marker()

        marker.header.frame_id = self.frame_id
        marker.header.stamp = self.get_clock().now().to_msg()

        marker.ns = 'trajectories'
        marker.id = marker_id

        marker.type = Marker.LINE_STRIP
        marker.action = Marker.ADD

        marker.pose.orientation.w = 1.0

        marker.scale.x = 0.025

        marker.color.r = float(color[0])
        marker.color.g = float(color[1])
        marker.color.b = float(color[2])
        marker.color.a = 1.0

        marker.points = points

        return marker

    def publish_markers(self):

        if self.frame_id is None:
            return

        # Eliminar marcadores anteriores al iniciar.
        # Repetir durante 3 segundos para asegurar que RViz
        # reciba la instrucción de borrado.
        if self.startup_clear_count > 0:

            marker = Marker()
            marker.action = Marker.DELETEALL

            self.desired_pub.publish(marker)
            self.real_pub.publish(marker)

            self.startup_clear_count -= 1
            return

        desired = self.create_marker(
            0,
            self.desired_points,
            (0.0, 0.25, 1.0)
        )

        real = self.create_marker(
            1,
            self.real_points,
            (0.0, 0.85, 0.15)
        )

        self.desired_pub.publish(desired)
        self.real_pub.publish(real)


def main(args=None):

    rclpy.init(args=args)

    node = TrajectoryVisualizer()

    try:
        rclpy.spin(node)

    except KeyboardInterrupt:
        pass

    node.destroy_node()
    rclpy.shutdown()


if __name__ == '__main__':
    main()
