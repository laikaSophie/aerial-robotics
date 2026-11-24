cmake_minimum_required(VERSION 3.8)

project(my_lidar_robot)

find_package(ament_cmake REQUIRED)

install(
  DIRECTORY models worlds launch
  DESTINATION share/${PROJECT_NAME}
)

ament_environment_hooks("${CMAKE_CURRENT_SOURCE_DIR}/env-hooks/my_lidar_robot.sh")

ament_package()

