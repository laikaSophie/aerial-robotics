import os
import signal
import time

from launch import LaunchDescription
from launch.actions import IncludeLaunchDescription, ExecuteProcess
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch_ros.actions import Node
from ros_gz_bridge.actions import RosGzBridge
from ament_index_python.packages import (
    get_package_share_directory,
    get_package_prefix
)


def cleanup_orphan_visualizers():
    """Cierra visualizadores de ejecuciones anteriores de este workspace."""

    prefix = get_package_prefix('bebop_wind_viz')

    executables = {
        os.path.realpath(os.path.join(
            prefix, 'lib', 'bebop_wind_viz', 'wind_particles'
        )),
        os.path.realpath(os.path.join(
            prefix, 'lib', 'bebop_wind_viz', 'trajectory_viz'
        )),
        os.path.realpath(os.path.join(
            prefix, 'lib', 'bebop_wind_viz', 'bebop_model'
        ))
    }

    rviz_config = os.path.realpath(os.path.join(
        os.path.expanduser('~/ws_bebop'),
        'src/bebop_wind_viz/config/wind_visualization.rviz'
    ))

    pids = []

    for entry in os.listdir('/proc'):
        if not entry.isdigit():
            continue

        pid = int(entry)

        try:
            with open(f'/proc/{pid}/cmdline', 'rb') as file:
                args = [
                    arg.decode(errors='ignore')
                    for arg in file.read().split(b'\0')
                    if arg
                ]

            if not args:
                continue

            script = (
                os.path.realpath(args[1])
                if len(args) > 1 else ''
            )

            is_visualizer = script in executables

            is_our_rviz = (
                'rviz2' in os.path.basename(args[0])
                and any(
                    os.path.realpath(arg) == rviz_config
                    for arg in args
                )
            )

            if is_visualizer or is_our_rviz:
                os.kill(pid, signal.SIGTERM)
                pids.append(pid)

        except (FileNotFoundError, ProcessLookupError, PermissionError):
            pass

    # Esperar a que terminen normalmente.
    deadline = time.monotonic() + 2.0

    while pids and time.monotonic() < deadline:
        remaining = []

        for pid in pids:
            try:
                os.kill(pid, 0)
                remaining.append(pid)
            except ProcessLookupError:
                pass

        pids = remaining
        time.sleep(0.1)

    # Forzar el cierre únicamente si alguno no terminó.
    for pid in pids:
        try:
            os.kill(pid, signal.SIGKILL)
        except ProcessLookupError:
            pass


def generate_launch_description():

    # Limpiar visualizadores huérfanos antes de iniciar la simulación.
    cleanup_orphan_visualizers()

    pkg_ros_gz_sim = get_package_share_directory('ros_gz_sim')
    pkg_bebop_demo = get_package_share_directory('bebop_demo')

    robot_names = '["bebop1"]'
    initial_conditions = '[[0.0, 0.0, 0.0, 0.0]]'
    lider = 'bebop1'

    # GUI: ahora ROS 2 Launch supervisa directamente el proceso.
    state = Node(
        package='bebop_gui',
        executable='bebop_gui_one',
        name='bebop_gui_one',
        output='screen'
    )

    # Gazebo.
    gz_sim = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(
            os.path.join(
                pkg_ros_gz_sim,
                'launch',
                'gz_sim.launch.py'
            )
        ),
        launch_arguments={
            'gz_args': '-r -z 1000000 bebop1.sdf'
        }.items()
    )

    # Puente ROS-Gazebo.
    ros_gz_bridge = RosGzBridge(
        bridge_name='ros_gz_bridge',
        config_file=os.path.join(
            pkg_bebop_demo,
            'config',
            'bebop1.yaml'
        )
    )

    # Setpoint.
    setpoint = Node(
        package='bebop_demo',
        executable='setpoint',
        name='setpoint',
        output='screen',
        parameters=[{
            'h': 0.50,
            'r': 2.0,
            'angular_frequency': 0.20,
            'vertical_angular_frequency': 0.20,
            'lider_name': lider
        }]
    )

    # Posición inicial.
    set_pose = Node(
        package='bebop_demo',
        executable='set_pose',
        name='set_pose',
        output='screen',
        parameters=[{
            'robot_names': robot_names,
            'initial_conditions': initial_conditions
        }]
    )

    # Controlador C++.
    controller_cpp = Node(
        package='bebop_cpp_controller',
        executable='bebop_controller_node',
        name='bebop_controller_node',
        output='screen',
        parameters=[
            os.path.join(
                get_package_share_directory('bebop_cpp_controller'),
                'controller.yaml'
            )
        ]
    )
    # Transformación TF: odom -> bebop1/body.
    odom_to_tf = ExecuteProcess(
        cmd=[
            'python3',
            os.path.expanduser('~/ws_bebop/src/bebop_wind_viz/bebop_wind_viz/odom_to_tf.py'),
            '--ros-args',
            '-p', 'use_sim_time:=true'
        ],
        output='screen'
    )
    # Visualizador del cilindro: publica Marker para RViz.
    cylinder_marker = ExecuteProcess(
        cmd=[
            'python3',
            os.path.expanduser(
                '~/ws_bebop/src/bebop_wind_viz/bebop_wind_viz/cylinder_marker.py'
            ),
            '--ros-args',
            '-p', 'use_sim_time:=true'
        ],
        output='screen'
    )    


    return LaunchDescription([
        gz_sim,
        ros_gz_bridge,
        setpoint,
        set_pose,
        controller_cpp,
        odom_to_tf,
        cylinder_marker,
        state
    ])