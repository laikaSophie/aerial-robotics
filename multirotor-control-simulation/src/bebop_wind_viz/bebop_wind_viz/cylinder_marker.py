import rclpy

from rclpy.node import Node
from geometry_msgs.msg import PoseStamped
from visualization_msgs.msg import Marker


class CylinderMarker(Node):

    def __init__(self):
        super().__init__('cylinder_marker')

        self.subscription = self.create_subscription(
            PoseStamped,
            '/cylinder_payload/pose',
            self.pose_callback,
            10
        )

        self.publisher = self.create_publisher(
            Marker,
            '/cylinder_payload/marker',
            10
        )

        self.get_logger().info('Visualizador del cilindro iniciado.')

    def pose_callback(self, msg):

        marker = Marker()

        marker.header.stamp = msg.header.stamp
        marker.header.frame_id = 'odom'

        marker.ns = 'cylinder_payload'
        marker.id = 0

        marker.type = Marker.CYLINDER
        marker.action = Marker.ADD

        marker.pose = msg.pose

        # Dimensiones del cilindro en metros.
        marker.scale.x = 0.04
        marker.scale.y = 0.04
        marker.scale.z = 0.10

        # Color naranja.
        marker.color.r = 0.9
        marker.color.g = 0.25
        marker.color.b = 0.05
        marker.color.a = 1.0

        marker.lifetime.sec = 0

        self.publisher.publish(marker)


def main(args=None):

    rclpy.init(args=args)

    node = CylinderMarker()

    try:
        rclpy.spin(node)

    except KeyboardInterrupt:
        pass

    finally:
        node.destroy_node()
        rclpy.shutdown()


if __name__ == '__main__':
    main()
