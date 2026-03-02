# psyonic_ros

ROS 2 interface for Psyonic Ability Hands using robif2b backend.

## Setup

Make sure you have the correct build of robif2b installed with the `ENABLE_PSYONIC=ON` and `ENABLE_INSTALL_TARGETS` definitions set for the backend.

You can simply build this package via `colcon build` after cloning it into your workspace.

As robif2b is a shared library, you may encounter issues regarding finding `libability.so` when trying to run the node.
Therefore, you may need to add the library path to your `LD_LIBRARY_PATH` after sourcing `install/setup.bash`:

```
export LD_LIBRARY_PATH=/usr/local/lib:$LD_LIBRARY_PATH
```

## Usage

The `psyonic_ros` package primarily provides a `psyonic_ability_node` lifecycle node that you can run and send events to like any other node:

```
ros2 run psyonic_ros psyonic_ability_node
```

The package also includes a launch file which automatically configures and activates the node:

```
ros2 launch psyonic_ros ability_node.launch.py
```

### Demo

This package further provides a node which plays the `hand_wave` example for the Psyonic Ability hands to the node:

```
ros2 run psyonic_ros ability_demo_node
```

There also is a bundled launch file which autostarts the main node und runs the example:

```
ros2 launch psyonic_ros demo_ability.launch.py
```
