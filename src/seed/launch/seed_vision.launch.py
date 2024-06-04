from launch import LaunchDescription
from launch_ros.actions import Node

import os
from ament_index_python.packages import get_package_share_directory
from launch.actions import IncludeLaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource

from launch_xml.launch_description_sources import XMLLaunchDescriptionSource

def generate_launch_description():
    return LaunchDescription([
        #Node(
        #    package='seed',
        #    executable='seed',
        #    name='mimic',
        #    output="screen",
        #    #output={"both","drone_ros2_log.txt"},
        #    arguments=["iiwa"]
        #),
        Node(
            package="tf2_ros",
            executable="static_transform_publisher",
            name="iiwa_to_world",
            arguments=["-0.1615", "0", "0", "0", "0", "0", "marker_0", "iiwa_base_link"],
            # output="screen",
        ),
        Node(
            package="tf2_ros",
            executable="static_transform_publisher",
            name="iiwa_to_home",
            arguments=["0.5", "0", "0.2", "0", "3.14", "0", "iiwa_base_link", "home"],
            # output="screen",
        ),
        Node(
            package="tf2_ros",
            executable="static_transform_publisher",
            name="iiwa_to_test3",
            arguments=["0.8", "0", "0.3", "0", "2.2", "0", "iiwa_base_link", "test3"],
            # output="screen",
        ),
        Node(
            package="tf2_ros",
            executable="static_transform_publisher",
            name="iiwa_to_test4",
            arguments=["0.5", "0.1", "0.3", "1.57", "1.57", "0", "iiwa_base_link", "test4"], # NOTE: yaw, pitch, roll
            # output="screen",
        ),
        
        #Node(
        #    package="tf2_ros",
        #    executable="static_transform_publisher",
        #    name="world_to_b1",
        #    arguments=["0.1", "-0.15", "0.3", "0", "-2.2", "0", "marker_1", "bottle.1"], # NOTE: yaw, pitch, roll
        #    # output="screen",
        #),
        #Node(
        #    package="tf2_ros",
        #    executable="static_transform_publisher",
        #    name="world_to_b2",
        #    arguments=["0.1", "-0.15", "0.15", "0", "-2.2", "0", "marker_1", "bottle.2"], # NOTE: yaw, pitch, roll
        #    # output="screen",
        #),
        #Node(
        #    package="tf2_ros",
        #    executable="static_transform_publisher",
        #    name="world_to_b3",
        #    arguments=["0.0", "-0.15", "0.15", "0", "-2.2", "0", "marker_1", "bottle.3"], # NOTE: yaw, pitch, roll
        #    # output="screen",
        #),
        
        IncludeLaunchDescription(
            PythonLaunchDescriptionSource([os.path.join(
            #get_package_share_directory('realsense2_camera'), 'launch'), '/rs_launch.py'] ),
            get_package_share_directory('seed'), 'launch'), '/rs_launch.py'] ),
            launch_arguments = { "align_depth.enable" : "True",
            			  "depth_module.profile" : "640x480x30",
            			  "rgb_camera.profile" : "640x480x30", 
            			  "depth_qos": "SENSOR_DATA",
            			  "color_qos": "SENSOR_DATA" 
            			  }.items(),
        ),
        IncludeLaunchDescription(
            XMLLaunchDescriptionSource([os.path.join(
            get_package_share_directory('seed'), 'launch'),
            '/seed_aruco.launch.xml'])
        ),
        #IncludeLaunchDescription(
        #    PythonLaunchDescriptionSource([os.path.join(
        #    get_package_share_directory('aruco_opencv'), 'launch'),
        #    '/aruco_tracker.launch.xml'])
        #),
    ])
