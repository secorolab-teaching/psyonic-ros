from launch import LaunchDescription
from launch_ros.actions import LifecycleNode

def generate_launch_description():

    ability_node = LifecycleNode(
            package="psyonic_ros",
            executable="psyonic_ability_node",
            name="psyonic_ability_node",
            namespace="",
            autostart=True,
    )

    return LaunchDescription([
        ability_node,
    ])
