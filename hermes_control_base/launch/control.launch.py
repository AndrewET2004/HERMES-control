from launch import LaunchDescription
from launch_ros.actions import Node
from launch.substitutions import Command
import os
from ament_index_python.packages import get_package_share_directory

def generate_launch_description():
    pkg_share = get_package_share_directory('hermes_control_base')
    xacro_file = os.path.join(pkg_share, 'urdf', 'hermes.urdf.xacro')
    controller_config = os.path.join(pkg_share, 'config', 'control_params.yaml')

    robot_description = {'robot_description': Command(['xacro ', xacro_file])}

    return LaunchDescription([
        Node(package='robot_state_publisher', executable='robot_state_publisher', parameters=[robot_description]),
        Node(package='controller_manager', executable='ros2_control_node', parameters=[robot_description, controller_config], output='screen'),
        Node(package='controller_manager', executable='spawner', arguments=['diff_drive_controller']),
        Node(package='controller_manager', executable='spawner', arguments=['joint_state_broadcaster'])
    ])