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


include_directories(include)

add_executable(bebop_controller_node
  src/bebop_controller_node.cpp
  src/cuadri_quaternion_PD.cpp
  src/cuadri_quaternion_PD_initialize.cpp
  src/cuadri_quaternion_PD_terminate.cpp
  ../bebop_controller/bebop_controller/masa_variable_ros/Control_Masa_variable.c
  ../bebop_controller/bebop_controller/masa_variable_ros/Control_Masa_variable_initialize.c
  ../bebop_controller/bebop_controller/masa_variable_ros/Control_Masa_variable_terminate.c
  ../bebop_controller/bebop_controller/masa_variable_ros/mldivide.c
  ../bebop_controller/bebop_controller/masa_variable_ros/norm.c
  ../bebop_controller/bebop_controller/masa_variable_ros/rtGetInf.c
  ../bebop_controller/bebop_controller/masa_variable_ros/rtGetNaN.c
  ../bebop_controller/bebop_controller/masa_variable_ros/rt_nonfinite.c
  ../bebop_controller/bebop_controller/Control_Geometrico/Control_Geometrico.cpp
  ../bebop_controller/bebop_controller/Control_Geometrico/Control_Geometrico_initialize.cpp
  ../bebop_controller/bebop_controller/Control_Geometrico/Control_Geometrico_terminate.cpp
  ../bebop_controller/bebop_controller/Control_Geometrico/norm.cpp
  ../bebop_controller/bebop_controller/Control_Geometrico/eye.cpp
  ../bebop_controller/bebop_controller/GeometricoH1/geometricoH1/geometricoH1.cpp
  ../bebop_controller/bebop_controller/GeometricoH1/geometricoH1/dot.cpp
)


target_include_directories(bebop_controller_node PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/cuadri_quaternion_PD>
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../bebop_controller/bebop_controller/Control_Geometrico>
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../bebop_controller/bebop_controller/GeometricoH1/geometricoH1>
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../bebop_controller/bebop_controller/masa_variable_ros>
  $<INSTALL_INTERFACE:include>
)

ament_target_dependencies(bebop_controller_node
  rclcpp
  geometry_msgs
  actuator_msgs
  std_msgs
  nav_msgs
)

install(TARGETS
  bebop_controller_node
  DESTINATION lib/${PROJECT_NAME}
)

install(DIRECTORY include/
  DESTINATION include/
)

install(FILES
  controller.yaml
  DESTINATION share/${PROJECT_NAME}
)

ament_package()


