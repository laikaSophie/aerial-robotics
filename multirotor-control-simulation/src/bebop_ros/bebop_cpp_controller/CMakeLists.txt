cmake_minimum_required(VERSION 3.8)
project(bebop_cpp_controller)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic -O3)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(actuator_msgs REQUIRED)
find_package(std_msgs REQUIRED)
find_package(nav_msgs REQUIRED)
find_package(bebop_control_algorithms REQUIRED)

add_executable(bebop_controller_node
  src/bebop_controller_node.cpp
)

target_include_directories(bebop_controller_node PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)

ament_target_dependencies(bebop_controller_node
  rclcpp
  geometry_msgs
  actuator_msgs
  std_msgs
  nav_msgs
  bebop_control_algorithms
)

install(
  TARGETS bebop_controller_node
  DESTINATION lib/${PROJECT_NAME}
)

install(
  FILES controller.yaml
  DESTINATION share/${PROJECT_NAME}
)

ament_package()
