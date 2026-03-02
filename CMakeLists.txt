cmake_minimum_required(VERSION 3.8)
project(psyonic_ros)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)

find_package(rclcpp REQUIRED)
find_package(rclcpp_lifecycle REQUIRED)
find_package(rosidl_default_generators REQUIRED)

find_package(robif2b REQUIRED)

rosidl_generate_interfaces(${PROJECT_NAME}
  "msg/AbilityCommand.msg"
  "msg/AbilityFeedback.msg"
)
ament_export_dependencies(rosidl_default_runtime)
rosidl_get_typesupport_target(cpp_typesupport_target
  ${PROJECT_NAME} "rosidl_typesupport_cpp"
)

add_executable(psyonic_ability_node
  include/psyonic_ros/psyonic_ability_node.hpp
  src/psyonic_ability_node.cpp
)
target_include_directories(psyonic_ability_node
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)
target_link_libraries(psyonic_ability_node
  ability
  ${cpp_typesupport_target}
)
ament_target_dependencies(psyonic_ability_node
  rclcpp
  rclcpp_lifecycle
)

add_executable(ability_demo_node
  include/psyonic_ros/ability_demo_node.hpp
  src/ability_demo_node.cpp
)
target_include_directories(ability_demo_node
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)
target_link_libraries(ability_demo_node
  ${cpp_typesupport_target}
)
ament_target_dependencies(ability_demo_node
  rclcpp
)

install(TARGETS
  psyonic_ability_node
  ability_demo_node
  DESTINATION lib/${PROJECT_NAME}
)
install(DIRECTORY
  include/
  DESTINATION include
)
install(DIRECTORY
  launch/
  DESTINATION share/${PROJECT_NAME}/launch
)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # the following line skips the linter which checks for copyrights
  # comment the line when a copyright and license is added to all source files
  set(ament_cmake_copyright_FOUND TRUE)
  # the following line skips cpplint (only works in a git repo)
  # comment the line when this package is in a git repo and when
  # a copyright and license is added to all source files
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()
