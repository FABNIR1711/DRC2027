// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from drc_interfaces:msg/DriveCommand.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "drc_interfaces/msg/drive_command.hpp"


#ifndef DRC_INTERFACES__MSG__DETAIL__DRIVE_COMMAND__TRAITS_HPP_
#define DRC_INTERFACES__MSG__DETAIL__DRIVE_COMMAND__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "drc_interfaces/msg/detail/drive_command__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__traits.hpp"

namespace drc_interfaces
{

namespace msg
{

inline void to_flow_style_yaml(
  const DriveCommand & msg,
  std::ostream & out)
{
  out << "{";
  // member: header
  {
    out << "header: ";
    to_flow_style_yaml(msg.header, out);
    out << ", ";
  }

  // member: vx
  {
    out << "vx: ";
    rosidl_generator_traits::value_to_yaml(msg.vx, out);
    out << ", ";
  }

  // member: vy
  {
    out << "vy: ";
    rosidl_generator_traits::value_to_yaml(msg.vy, out);
    out << ", ";
  }

  // member: wz
  {
    out << "wz: ";
    rosidl_generator_traits::value_to_yaml(msg.wz, out);
    out << ", ";
  }

  // member: timeout_ms
  {
    out << "timeout_ms: ";
    rosidl_generator_traits::value_to_yaml(msg.timeout_ms, out);
    out << ", ";
  }

  // member: sequence
  {
    out << "sequence: ";
    rosidl_generator_traits::value_to_yaml(msg.sequence, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const DriveCommand & msg,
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

  // member: vx
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "vx: ";
    rosidl_generator_traits::value_to_yaml(msg.vx, out);
    out << "\n";
  }

  // member: vy
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "vy: ";
    rosidl_generator_traits::value_to_yaml(msg.vy, out);
    out << "\n";
  }

  // member: wz
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "wz: ";
    rosidl_generator_traits::value_to_yaml(msg.wz, out);
    out << "\n";
  }

  // member: timeout_ms
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "timeout_ms: ";
    rosidl_generator_traits::value_to_yaml(msg.timeout_ms, out);
    out << "\n";
  }

  // member: sequence
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "sequence: ";
    rosidl_generator_traits::value_to_yaml(msg.sequence, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const DriveCommand & msg, bool use_flow_style = false)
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
  const drc_interfaces::msg::DriveCommand & msg,
  std::ostream & out, size_t indentation = 0)
{
  drc_interfaces::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use drc_interfaces::msg::to_yaml() instead")]]
inline std::string to_yaml(const drc_interfaces::msg::DriveCommand & msg)
{
  return drc_interfaces::msg::to_yaml(msg);
}

template<>
inline const char * data_type<drc_interfaces::msg::DriveCommand>()
{
  return "drc_interfaces::msg::DriveCommand";
}

template<>
inline const char * name<drc_interfaces::msg::DriveCommand>()
{
  return "drc_interfaces/msg/DriveCommand";
}

template<>
struct has_fixed_size<drc_interfaces::msg::DriveCommand>
  : std::integral_constant<bool, has_fixed_size<std_msgs::msg::Header>::value> {};

template<>
struct has_bounded_size<drc_interfaces::msg::DriveCommand>
  : std::integral_constant<bool, has_bounded_size<std_msgs::msg::Header>::value> {};

template<>
struct is_message<drc_interfaces::msg::DriveCommand>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // DRC_INTERFACES__MSG__DETAIL__DRIVE_COMMAND__TRAITS_HPP_
