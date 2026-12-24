// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from drc_interfaces:msg/MotorFeedback.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "drc_interfaces/msg/motor_feedback.hpp"


#ifndef DRC_INTERFACES__MSG__DETAIL__MOTOR_FEEDBACK__TRAITS_HPP_
#define DRC_INTERFACES__MSG__DETAIL__MOTOR_FEEDBACK__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "drc_interfaces/msg/detail/motor_feedback__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__traits.hpp"

namespace drc_interfaces
{

namespace msg
{

inline void to_flow_style_yaml(
  const MotorFeedback & msg,
  std::ostream & out)
{
  out << "{";
  // member: header
  {
    out << "header: ";
    to_flow_style_yaml(msg.header, out);
    out << ", ";
  }

  // member: motor_rpm
  {
    if (msg.motor_rpm.size() == 0) {
      out << "motor_rpm: []";
    } else {
      out << "motor_rpm: [";
      size_t pending_items = msg.motor_rpm.size();
      for (auto item : msg.motor_rpm) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: motor_position
  {
    if (msg.motor_position.size() == 0) {
      out << "motor_position: []";
    } else {
      out << "motor_position: [";
      size_t pending_items = msg.motor_position.size();
      for (auto item : msg.motor_position) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: motor_current
  {
    if (msg.motor_current.size() == 0) {
      out << "motor_current: []";
    } else {
      out << "motor_current: [";
      size_t pending_items = msg.motor_current.size();
      for (auto item : msg.motor_current) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: valid
  {
    out << "valid: ";
    rosidl_generator_traits::value_to_yaml(msg.valid, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const MotorFeedback & msg,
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

  // member: motor_rpm
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.motor_rpm.size() == 0) {
      out << "motor_rpm: []\n";
    } else {
      out << "motor_rpm:\n";
      for (auto item : msg.motor_rpm) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: motor_position
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.motor_position.size() == 0) {
      out << "motor_position: []\n";
    } else {
      out << "motor_position:\n";
      for (auto item : msg.motor_position) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: motor_current
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.motor_current.size() == 0) {
      out << "motor_current: []\n";
    } else {
      out << "motor_current:\n";
      for (auto item : msg.motor_current) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: valid
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "valid: ";
    rosidl_generator_traits::value_to_yaml(msg.valid, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const MotorFeedback & msg, bool use_flow_style = false)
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
  const drc_interfaces::msg::MotorFeedback & msg,
  std::ostream & out, size_t indentation = 0)
{
  drc_interfaces::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use drc_interfaces::msg::to_yaml() instead")]]
inline std::string to_yaml(const drc_interfaces::msg::MotorFeedback & msg)
{
  return drc_interfaces::msg::to_yaml(msg);
}

template<>
inline const char * data_type<drc_interfaces::msg::MotorFeedback>()
{
  return "drc_interfaces::msg::MotorFeedback";
}

template<>
inline const char * name<drc_interfaces::msg::MotorFeedback>()
{
  return "drc_interfaces/msg/MotorFeedback";
}

template<>
struct has_fixed_size<drc_interfaces::msg::MotorFeedback>
  : std::integral_constant<bool, has_fixed_size<std_msgs::msg::Header>::value> {};

template<>
struct has_bounded_size<drc_interfaces::msg::MotorFeedback>
  : std::integral_constant<bool, has_bounded_size<std_msgs::msg::Header>::value> {};

template<>
struct is_message<drc_interfaces::msg::MotorFeedback>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // DRC_INTERFACES__MSG__DETAIL__MOTOR_FEEDBACK__TRAITS_HPP_
