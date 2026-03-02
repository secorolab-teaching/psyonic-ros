from launch import LaunchDescription
from launch_ros.actions import Node, LifecycleNode

def generate_launch_description():

    ability_node = LifecycleNode(
        package="psyonic_ros",
        executable="psyonic_ability_node",
        name="psyonic_ability_node",
        namespace="",
        autostart=True,
    )

    ability_demo_node = Node(
        package="psyonic_ros",
        executable="ability_demo_node",
        name="ability_demo_node",
        namespace="",
    )

    return LaunchDescription([
        ability_node,
        ability_demo_node,
    ])
