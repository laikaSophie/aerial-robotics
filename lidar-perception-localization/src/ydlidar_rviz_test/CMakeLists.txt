cmake_minimum_required(VERSION 3.8)
project(ydlidar_rviz_test)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(sensor_msgs REQUIRED)

add_executable(ydlidar_test_rviz2 src/ydlidar_test_rviz2.cpp)

target_include_directories(ydlidar_test_rviz2 PRIVATE
  /home/sanas/YDLidar-SDK/src
  /home/sanas/YDLidar-SDK
)

ament_target_dependencies(ydlidar_test_rviz2 rclcpp sensor_msgs)

target_link_libraries(ydlidar_test_rviz2
  /home/sanas/YDLidar-SDK/build/libydlidar_sdk.a
  pthread
)

install(TARGETS ydlidar_test_rviz2
  DESTINATION lib/${PROJECT_NAME})

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  set(ament_cmake_copyright_FOUND TRUE)
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()
