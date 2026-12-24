// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from drc_interfaces:msg/RobotStatus.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "drc_interfaces/msg/robot_status.hpp"


#ifndef DRC_INTERFACES__MSG__DETAIL__ROBOT_STATUS__TRAITS_HPP_
#define DRC_INTERFACES__MSG__DETAIL__ROBOT_STATUS__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "drc_interfaces/msg/detail/robot_status__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__traits.hpp"

namespace drc_interfaces
{

namespace msg
{

inline void to_flow_style_yaml(
  const RobotStatus & msg,
  std::ostream & out)
{
  out << "{";
  // member: header
  {
    out << "header: ";
    to_flow_style_yaml(msg.header, out);
    out << ", ";
  }

  // member: mode
  {
    out << "mode: ";
    rosidl_generator_traits::value_to_yaml(msg.mode, out);
    out << ", ";
  }

  // member: error_flags
  {
    out << "error_flags: ";
    rosidl_generator_traits::value_to_yaml(msg.error_flags, out);
    out << ", ";
  }

  // member: communication_ok
  {
    out << "communication_ok: ";
    rosidl_generator_traits::value_to_yaml(msg.communication_ok, out);
    out << ", ";
  }

  // member: emergency_stop
  {
    out << "emergency_stop: ";
    rosidl_generator_traits::value_to_yaml(msg.emergency_stop, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const RobotStatus & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: header
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "header:\n";
    to_block_style_yaml(msg.header, out, indentation + 2);
  }

  // member: mode
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "mode: ";
    rosidl_generator_traits::value_to_yaml(msg.mode, out);
    out << "\n";
  }

  // member: error_flags
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "error_flags: ";
    rosidl_generator_traits::value_to_yaml(msg.error_flags, out);
    out << "\n";
  }

  // member: communication_ok
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "communication_ok: ";
    rosidl_generator_traits::value_to_yaml(msg.communication_ok, out);
    out << "\n";
  }

  // member: emergency_stop
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "emergency_stop: ";
    rosidl_generator_traits::value_to_yaml(msg.emergency_stop, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const RobotStatus & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace msg

}  // namespace drc_interfaces

namespace rosidl_generator_traits
{

[[deprecated("use drc_interfaces::msg::to_block_style_yaml() instead")]]
inline void to_yaml(
  const drc_interfaces::msg::RobotStatus & msg,
  std::ostream & out, size_t indentation = 0)
{
  drc_interfaces::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use drc_interfaces::msg::to_yaml() instead")]]
inline std::string to_yaml(const drc_interfaces::msg::RobotStatus & msg)
{
  return drc_interfaces::msg::to_yaml(msg);
}

template<>
inline const char * data_type<drc_interfaces::msg::RobotStatus>()
{
  return "drc_interfaces::msg::RobotStatus";
}

template<>
inline const char * name<drc_interfaces::msg::RobotStatus>()
{
  return "drc_interfaces/msg/RobotStatus";
}

template<>
struct has_fixed_size<drc_interfaces::msg::RobotStatus>
  : std::integral_constant<bool, has_fixed_size<std_msgs::msg::Header>::value> {};

template<>
struct has_bounded_size<drc_interfaces::msg::RobotStatus>
  : std::integral_constant<bool, has_bounded_size<std_msgs::msg::Header>::value> {};

template<>
struct is_message<drc_interfaces::msg::RobotStatus>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // DRC_INTERFACES__MSG__DETAIL__ROBOT_STATUS__TRAITS_HPP_
