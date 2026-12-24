// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from drc_interfaces:msg/MotorFeedback.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "drc_interfaces/msg/motor_feedback.hpp"


#ifndef DRC_INTERFACES__MSG__DETAIL__MOTOR_FEEDBACK__BUILDER_HPP_
#define DRC_INTERFACES__MSG__DETAIL__MOTOR_FEEDBACK__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "drc_interfaces/msg/detail/motor_feedback__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace drc_interfaces
{

namespace msg
{

namespace builder
{

class Init_MotorFeedback_valid
{
public:
  explicit Init_MotorFeedback_valid(::drc_interfaces::msg::MotorFeedback & msg)
  : msg_(msg)
  {}
  ::drc_interfaces::msg::MotorFeedback valid(::drc_interfaces::msg::MotorFeedback::_valid_type arg)
  {
    msg_.valid = std::move(arg);
    return std::move(msg_);
  }

private:
  ::drc_interfaces::msg::MotorFeedback msg_;
};

class Init_MotorFeedback_motor_current
{
public:
  explicit Init_MotorFeedback_motor_current(::drc_interfaces::msg::MotorFeedback & msg)
  : msg_(msg)
  {}
  Init_MotorFeedback_valid motor_current(::drc_interfaces::msg::MotorFeedback::_motor_current_type arg)
  {
    msg_.motor_current = std::move(arg);
    return Init_MotorFeedback_valid(msg_);
  }

private:
  ::drc_interfaces::msg::MotorFeedback msg_;
};

class Init_MotorFeedback_motor_position
{
public:
  explicit Init_MotorFeedback_motor_position(::drc_interfaces::msg::MotorFeedback & msg)
  : msg_(msg)
  {}
  Init_MotorFeedback_motor_current motor_position(::drc_interfaces::msg::MotorFeedback::_motor_position_type arg)
  {
    msg_.motor_position = std::move(arg);
    return Init_MotorFeedback_motor_current(msg_);
  }

private:
  ::drc_interfaces::msg::MotorFeedback msg_;
};

class Init_MotorFeedback_motor_rpm
{
public:
  explicit Init_MotorFeedback_motor_rpm(::drc_interfaces::msg::MotorFeedback & msg)
  : msg_(msg)
  {}
  Init_MotorFeedback_motor_position motor_rpm(::drc_interfaces::msg::MotorFeedback::_motor_rpm_type arg)
  {
    msg_.motor_rpm = std::move(arg);
    return Init_MotorFeedback_motor_position(msg_);
  }

private:
  ::drc_interfaces::msg::MotorFeedback msg_;
};

class Init_MotorFeedback_header
{
public:
  Init_MotorFeedback_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_MotorFeedback_motor_rpm header(::drc_interfaces::msg::MotorFeedback::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_MotorFeedback_motor_rpm(msg_);
  }

private:
  ::drc_interfaces::msg::MotorFeedback msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::drc_interfaces::msg::MotorFeedback>()
{
  return drc_interfaces::msg::builder::Init_MotorFeedback_header();
}

}  // namespace drc_interfaces

#endif  // DRC_INTERFACES__MSG__DETAIL__MOTOR_FEEDBACK__BUILDER_HPP_
