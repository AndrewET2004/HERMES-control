cmake_minimum_required(VERSION 3.8)
project(hermes_control_base)

find_package(ament_cmake REQUIRED)
find_package(hardware_interface REQUIRED)
find_package(pluginlib REQUIRED)
find_package(rclcpp REQUIRED)

add_library(hermes_control SHARED src/hermes_control.cpp)
target_include_directories(hermes_control PUBLIC 
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)

# Link libraries (ensure libgpiod-dev is installed on system)
target_link_libraries(hermes_control PRIVATE gpiod)
ament_target_dependencies(hermes_control hardware_interface pluginlib rclcpp)

pluginlib_export_plugin_description_file(hardware_interface hermes_control.xml)

install(TARGETS hermes_control DESTINATION lib/${PROJECT_NAME})
install(DIRECTORY include/ DESTINATION include)
install(DIRECTORY config launch urdf DESTINATION share/${PROJECT_NAME})

ament_package()