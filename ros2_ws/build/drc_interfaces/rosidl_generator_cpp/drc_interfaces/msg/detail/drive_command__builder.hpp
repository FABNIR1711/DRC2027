// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from drc_interfaces:msg/DriveCommand.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "drc_interfaces/msg/drive_command.hpp"


#ifndef DRC_INTERFACES__MSG__DETAIL__DRIVE_COMMAND__BUILDER_HPP_
#define DRC_INTERFACES__MSG__DETAIL__DRIVE_COMMAND__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "drc_interfaces/msg/detail/drive_command__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace drc_interfaces
{

namespace msg
{

namespace builder
{

class Init_DriveCommand_sequence
{
public:
  explicit Init_DriveCommand_sequence(::drc_interfaces::msg::DriveCommand & msg)
  : msg_(msg)
  {}
  ::drc_interfaces::msg::DriveCommand sequence(::drc_interfaces::msg::DriveCommand::_sequence_type arg)
  {
    msg_.sequence = std::move(arg);
    return std::move(msg_);
  }

private:
  ::drc_interfaces::msg::DriveCommand msg_;
};

class Init_DriveCommand_timeout_ms
{
public:
  explicit Init_DriveCommand_timeout_ms(::drc_interfaces::msg::DriveCommand & msg)
  : msg_(msg)
  {}
  Init_DriveCommand_sequence timeout_ms(::drc_interfaces::msg::DriveCommand::_timeout_ms_type arg)
  {
    msg_.timeout_ms = std::move(arg);
    return Init_DriveCommand_sequence(msg_);
  }

private:
  ::drc_interfaces::msg::DriveCommand msg_;
};

class Init_DriveCommand_wz
{
public:
  explicit Init_DriveCommand_wz(::drc_interfaces::msg::DriveCommand & msg)
  : msg_(msg)
  {}
  Init_DriveCommand_timeout_ms wz(::drc_interfaces::msg::DriveCommand::_wz_type arg)
  {
    msg_.wz = std::move(arg);
    return Init_DriveCommand_timeout_ms(msg_);
  }

private:
  ::drc_interfaces::msg::DriveCommand msg_;
};

class Init_DriveCommand_vy
{
public:
  explicit Init_DriveCommand_vy(::drc_interfaces::msg::DriveCommand & msg)
  : msg_(msg)
  {}
  Init_DriveCommand_wz vy(::drc_interfaces::msg::DriveCommand::_vy_type arg)
  {
    msg_.vy = std::move(arg);
    return Init_DriveCommand_wz(msg_);
  }

private:
  ::drc_interfaces::msg::DriveCommand msg_;
};

class Init_DriveCommand_vx
{
public:
  explicit Init_DriveCommand_vx(::drc_interfaces::msg::DriveCommand & msg)
  : msg_(msg)
  {}
  Init_DriveCommand_vy vx(::drc_interfaces::msg::DriveCommand::_vx_type arg)
  {
    msg_.vx = std::move(arg);
    return Init_DriveCommand_vy(msg_);
  }

private:
  ::drc_interfaces::msg::DriveCommand msg_;
};

class Init_DriveCommand_header
{
public:
  Init_DriveCommand_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_DriveCommand_vx header(::drc_interfaces::msg::DriveCommand::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_DriveCommand_vx(msg_);
  }

private:
  ::drc_interfaces::msg::DriveCommand msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::drc_interfaces::msg::DriveCommand>()
{
  return drc_interfaces::msg::builder::Init_DriveCommand_header();
}

}  // namespace drc_interfaces

#endif  // DRC_INTERFACES__MSG__DETAIL__DRIVE_COMMAND__BUILDER_HPP_
