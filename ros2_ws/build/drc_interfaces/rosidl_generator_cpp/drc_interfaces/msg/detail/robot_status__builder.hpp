// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from drc_interfaces:msg/RobotStatus.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "drc_interfaces/msg/robot_status.hpp"


#ifndef DRC_INTERFACES__MSG__DETAIL__ROBOT_STATUS__BUILDER_HPP_
#define DRC_INTERFACES__MSG__DETAIL__ROBOT_STATUS__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "drc_interfaces/msg/detail/robot_status__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace drc_interfaces
{

namespace msg
{

namespace builder
{

class Init_RobotStatus_emergency_stop
{
public:
  explicit Init_RobotStatus_emergency_stop(::drc_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  ::drc_interfaces::msg::RobotStatus emergency_stop(::drc_interfaces::msg::RobotStatus::_emergency_stop_type arg)
  {
    msg_.emergency_stop = std::move(arg);
    return std::move(msg_);
  }

private:
  ::drc_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_communication_ok
{
public:
  explicit Init_RobotStatus_communication_ok(::drc_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_emergency_stop communication_ok(::drc_interfaces::msg::RobotStatus::_communication_ok_type arg)
  {
    msg_.communication_ok = std::move(arg);
    return Init_RobotStatus_emergency_stop(msg_);
  }

private:
  ::drc_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_error_flags
{
public:
  explicit Init_RobotStatus_error_flags(::drc_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_communication_ok error_flags(::drc_interfaces::msg::RobotStatus::_error_flags_type arg)
  {
    msg_.error_flags = std::move(arg);
    return Init_RobotStatus_communication_ok(msg_);
  }

private:
  ::drc_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_mode
{
public:
  explicit Init_RobotStatus_mode(::drc_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_error_flags mode(::drc_interfaces::msg::RobotStatus::_mode_type arg)
  {
    msg_.mode = std::move(arg);
    return Init_RobotStatus_error_flags(msg_);
  }

private:
  ::drc_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_header
{
public:
  Init_RobotStatus_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_RobotStatus_mode header(::drc_interfaces::msg::RobotStatus::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_RobotStatus_mode(msg_);
  }

private:
  ::drc_interfaces::msg::RobotStatus msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::drc_interfaces::msg::RobotStatus>()
{
  return drc_interfaces::msg::builder::Init_RobotStatus_header();
}

}  // namespace drc_interfaces

#endif  // DRC_INTERFACES__MSG__DETAIL__ROBOT_STATUS__BUILDER_HPP_
