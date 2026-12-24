# generated from rosidl_cmake/cmake/rosidl_cmake_aggregate_target-extras.cmake.in

# Create a convenience aggregate target drc_interfaces::drc_interfaces
# that links all generated interface targets, so downstream packages can use
# a single modern CMake target name instead of ${drc_interfaces_TARGETS}.
if(drc_interfaces_TARGETS AND NOT TARGET drc_interfaces::drc_interfaces)
  add_library(drc_interfaces::drc_interfaces INTERFACE IMPORTED)
  set_target_properties(drc_interfaces::drc_interfaces PROPERTIES
    INTERFACE_LINK_LIBRARIES "${drc_interfaces_TARGETS}")
endif()
