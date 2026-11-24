from launch import LaunchDescription
from launch_ros.actions import Node
from launch.actions import ExecuteProcess

def generate_launch_description():
    return LaunchDescription([
        # Nodo oficial para el LiDAR
        Node(
            package='rplidar_ros',
            executable='rplidar_composition',
            name='rplidar_node',
            parameters=[{
                'serial_port': '/dev/rplidar',
                'serial_baudrate': 256000,
                'frame_id': 'laser_frame',
                'angle_compensate': True,
                'scan_mode': 'Standard'
            }],
            output='screen'
        ),
        
        # Proceso para tu script de Python (registro de datos)
        ExecuteProcess(
            cmd=['python3', '/home/sanas/Dron_ws/src/lidar/lidar/LiDAR_datos.py'],
            output='screen',
            shell=True
        )
    ])
