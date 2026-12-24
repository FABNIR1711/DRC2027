cmake_minimum_required(VERSION 3.8)
project(drc_hardware)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)

add_library(serial_port
    src/serial_port.cpp
)

target_include_directories(serial_port PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

add_executable(serial_test_node
    src/serial_test_node.cpp
)

target_link_libraries(serial_test_node serial_port)

ament_target_dependencies(serial_test_node
    rclcpp
)

install(
    DIRECTORY include/
    DESTINATION include
)

install(
    TARGETS serial_port serial_test_node
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION lib/${PROJECT_NAME}
)

ament_package()
