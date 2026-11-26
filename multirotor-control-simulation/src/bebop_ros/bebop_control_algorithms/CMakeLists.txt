cmake_minimum_required(VERSION 3.8)
project(bebop_control_algorithms)

find_package(ament_cmake REQUIRED)

add_library(${PROJECT_NAME}
  # Controlador PD
  src/cuadri_quaternion_PD.cpp
  src/cuadri_quaternion_PD_initialize.cpp
  src/cuadri_quaternion_PD_terminate.cpp

  # Controlador de masa variable
  src/masa_variable_ros/Control_Masa_variable.c
  src/masa_variable_ros/Control_Masa_variable_initialize.c
  src/masa_variable_ros/Control_Masa_variable_terminate.c
  src/masa_variable_ros/mldivide.c
  src/masa_variable_ros/norm.c
  src/masa_variable_ros/rtGetInf.c
  src/masa_variable_ros/rtGetNaN.c
  src/masa_variable_ros/rt_nonfinite.c

  # Controlador geométrico
  src/Control_Geometrico/Control_Geometrico.cpp
  src/Control_Geometrico/Control_Geometrico_initialize.cpp
  src/Control_Geometrico/Control_Geometrico_terminate.cpp
  src/Control_Geometrico/norm.cpp
  src/Control_Geometrico/eye.cpp
  src/Control_Geometrico/rtGetInf.cpp
  src/Control_Geometrico/rtGetNaN.cpp
  src/Control_Geometrico/rt_nonfinite.cpp
)

target_include_directories(${PROJECT_NAME}
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
  PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src/cuadri_quaternion_PD
    ${CMAKE_CURRENT_SOURCE_DIR}/include/bebop_control_algorithms/cuadri_quaternion_PD
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Control_Geometrico
    ${CMAKE_CURRENT_SOURCE_DIR}/include/bebop_control_algorithms/Control_Geometrico
    ${CMAKE_CURRENT_SOURCE_DIR}/src/masa_variable_ros
    ${CMAKE_CURRENT_SOURCE_DIR}/include/bebop_control_algorithms/masa_variable_ros
)

set_target_properties(${PROJECT_NAME} PROPERTIES
  C_STANDARD 99
  C_STANDARD_REQUIRED ON
  CXX_STANDARD 17
  CXX_STANDARD_REQUIRED ON
)

target_link_libraries(${PROJECT_NAME} m)

install(
  TARGETS ${PROJECT_NAME}
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION bin
)

install(
  DIRECTORY include/
  DESTINATION include
)

ament_export_include_directories(include)
ament_export_libraries(${PROJECT_NAME})

ament_package()
