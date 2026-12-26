cmake_minimum_required(VERSION 3.8)
project(drc_hardware)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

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

find_package(drc_interfaces REQUIRED)
find_package(std_srvs REQUIRED)
find_package(Threads REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(diagnostic_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
add_executable(scan_monitor src/scan_monitor.cpp)
ament_target_dependencies(scan_monitor rclcpp sensor_msgs diagnostic_msgs geometry_msgs)
install(TARGETS scan_monitor DESTINATION lib/${PROJECT_NAME})
set(root ${CMAKE_CURRENT_SOURCE_DIR}/../../..)
add_library(drc_transport STATIC src/transport.cpp)
target_include_directories(drc_transport PUBLIC src ${root}/common)
target_link_libraries(drc_transport PUBLIC serial_port Threads::Threads)
add_executable(stm32_bridge_node src/bridge.cpp)
target_link_libraries(stm32_bridge_node drc_transport)
ament_target_dependencies(stm32_bridge_node rclcpp drc_interfaces std_srvs)
install(TARGETS stm32_bridge_node DESTINATION lib/${PROJECT_NAME})
install(DIRECTORY config launch DESTINATION share/${PROJECT_NAME})
if(BUILD_TESTING)
 enable_testing()
 add_executable(protocol_test ${root}/common/protocol_test.cpp)
 add_executable(transport_test test/transport_test.cpp)
 add_executable(link_test test/link_test.cpp)
 foreach(t protocol_test transport_test link_test)
  target_link_libraries(${t} PRIVATE drc_transport util)
  target_compile_options(${t} PRIVATE -UNDEBUG)
  add_test(NAME ${t} COMMAND ${t} ${root}/docs/interfaces/uart_protocol_v1.md)
 endforeach()
endif()
ament_package()
