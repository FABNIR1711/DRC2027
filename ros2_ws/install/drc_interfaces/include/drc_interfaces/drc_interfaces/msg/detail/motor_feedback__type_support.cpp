// generated from rosidl_typesupport_introspection_cpp/resource/idl__type_support.cpp.em
// with input from drc_interfaces:msg/MotorFeedback.idl
// generated code does not contain a copyright notice

#include "array"
#include "cstddef"
#include "string"
#include "vector"
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_typesupport_cpp/message_type_support.hpp"
#include "rosidl_typesupport_interface/macros.h"
#include "drc_interfaces/msg/detail/motor_feedback__functions.h"
#include "drc_interfaces/msg/detail/motor_feedback__struct.hpp"
#include "rosidl_typesupport_introspection_cpp/field_types.hpp"
#include "rosidl_typesupport_introspection_cpp/identifier.hpp"
#include "rosidl_typesupport_introspection_cpp/message_introspection.hpp"
#include "rosidl_typesupport_introspection_cpp/message_type_support_decl.hpp"
#include "rosidl_typesupport_introspection_cpp/visibility_control.h"

namespace drc_interfaces
{

namespace msg
{

namespace rosidl_typesupport_introspection_cpp
{

void MotorFeedback_init_function(
  void * message_memory, rosidl_runtime_cpp::MessageInitialization _init)
{
  new (message_memory) drc_interfaces::msg::MotorFeedback(_init);
}

void MotorFeedback_fini_function(void * message_memory)
{
  auto typed_message = static_cast<drc_interfaces::msg::MotorFeedback *>(message_memory);
  typed_message->~MotorFeedback();
}

size_t size_function__MotorFeedback__motor_rpm(const void * untyped_member)
{
  (void)untyped_member;
  return 4;
}

const void * get_const_function__MotorFeedback__motor_rpm(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::array<float, 4> *>(untyped_member);
  return &member[index];
}

void * get_function__MotorFeedback__motor_rpm(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::array<float, 4> *>(untyped_member);
  return &member[index];
}

void fetch_function__MotorFeedback__motor_rpm(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const float *>(
    get_const_function__MotorFeedback__motor_rpm(untyped_member, index));
  auto & value = *reinterpret_cast<float *>(untyped_value);
  value = item;
}

void assign_function__MotorFeedback__motor_rpm(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<float *>(
    get_function__MotorFeedback__motor_rpm(untyped_member, index));
  const auto & value = *reinterpret_cast<const float *>(untyped_value);
  item = value;
}

size_t size_function__MotorFeedback__motor_position(const void * untyped_member)
{
  (void)untyped_member;
  return 4;
}

const void * get_const_function__MotorFeedback__motor_position(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::array<float, 4> *>(untyped_member);
  return &member[index];
}

void * get_function__MotorFeedback__motor_position(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::array<float, 4> *>(untyped_member);
  return &member[index];
}

void fetch_function__MotorFeedback__motor_position(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const float *>(
    get_const_function__MotorFeedback__motor_position(untyped_member, index));
  auto & value = *reinterpret_cast<float *>(untyped_value);
  value = item;
}

void assign_function__MotorFeedback__motor_position(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<float *>(
    get_function__MotorFeedback__motor_position(untyped_member, index));
  const auto & value = *reinterpret_cast<const float *>(untyped_value);
  item = value;
}

size_t size_function__MotorFeedback__motor_current(const void * untyped_member)
{
  (void)untyped_member;
  return 4;
}

const void * get_const_function__MotorFeedback__motor_current(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::array<float, 4> *>(untyped_member);
  return &member[index];
}

void * get_function__MotorFeedback__motor_current(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::array<float, 4> *>(untyped_member);
  return &member[index];
}

void fetch_function__MotorFeedback__motor_current(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const float *>(
    get_const_function__MotorFeedback__motor_current(untyped_member, index));
  auto & value = *reinterpret_cast<float *>(untyped_value);
  value = item;
}

void assign_function__MotorFeedback__motor_current(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<float *>(
    get_function__MotorFeedback__motor_current(untyped_member, index));
  const auto & value = *reinterpret_cast<const float *>(untyped_value);
  item = value;
}

static const ::rosidl_typesupport_introspection_cpp::MessageMember MotorFeedback_message_member_array[5] = {
  {
    "header",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    ::rosidl_typesupport_introspection_cpp::get_message_type_support_handle<std_msgs::msg::Header>(),  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(drc_interfaces::msg::MotorFeedback, header),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "motor_rpm",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    true,  // is array
    4,  // array size
    false,  // is upper bound
    offsetof(drc_interfaces::msg::MotorFeedback, motor_rpm),  // bytes offset in struct
    nullptr,  // default value
    size_function__MotorFeedback__motor_rpm,  // size() function pointer
    get_const_function__MotorFeedback__motor_rpm,  // get_const(index) function pointer
    get_function__MotorFeedback__motor_rpm,  // get(index) function pointer
    fetch_function__MotorFeedback__motor_rpm,  // fetch(index, &value) function pointer
    assign_function__MotorFeedback__motor_rpm,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "motor_position",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    true,  // is array
    4,  // array size
    false,  // is upper bound
    offsetof(drc_interfaces::msg::MotorFeedback, motor_position),  // bytes offset in struct
    nullptr,  // default value
    size_function__MotorFeedback__motor_position,  // size() function pointer
    get_const_function__MotorFeedback__motor_position,  // get_const(index) function pointer
    get_function__MotorFeedback__motor_position,  // get(index) function pointer
    fetch_function__MotorFeedback__motor_position,  // fetch(index, &value) function pointer
    assign_function__MotorFeedback__motor_position,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "motor_current",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    true,  // is array
    4,  // array size
    false,  // is upper bound
    offsetof(drc_interfaces::msg::MotorFeedback, motor_current),  // bytes offset in struct
    nullptr,  // default value
    size_function__MotorFeedback__motor_current,  // size() function pointer
    get_const_function__MotorFeedback__motor_current,  // get_const(index) function pointer
    get_function__MotorFeedback__motor_current,  // get(index) function pointer
    fetch_function__MotorFeedback__motor_current,  // fetch(index, &value) function pointer
    assign_function__MotorFeedback__motor_current,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "valid",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_BOOLEAN,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(drc_interfaces::msg::MotorFeedback, valid),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  }
};

static const ::rosidl_typesupport_introspection_cpp::MessageMembers MotorFeedback_message_members = {
  "drc_interfaces::msg",  // message namespace
  "MotorFeedback",  // message name
  5,  // number of fields
  sizeof(drc_interfaces::msg::MotorFeedback),
  false,  // has_any_key_member_
  MotorFeedback_message_member_array,  // message members
  MotorFeedback_init_function,  // function to initialize message memory (memory has to be allocated)
  MotorFeedback_fini_function  // function to terminate message instance (will not free memory)
};

static const rosidl_message_type_support_t MotorFeedback_message_type_support_handle = {
  ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  &MotorFeedback_message_members,
  get_message_typesupport_handle_function,
  &drc_interfaces__msg__MotorFeedback__get_type_hash,
  &drc_interfaces__msg__MotorFeedback__get_type_description,
  &drc_interfaces__msg__MotorFeedback__get_type_description_sources,
};

}  // namespace rosidl_typesupport_introspection_cpp

}  // namespace msg

}  // namespace drc_interfaces


namespace rosidl_typesupport_introspection_cpp
{

template<>
ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
get_message_type_support_handle<drc_interfaces::msg::MotorFeedback>()
{
  return &::drc_interfaces::msg::rosidl_typesupport_introspection_cpp::MotorFeedback_message_type_support_handle;
}

}  // namespace rosidl_typesupport_introspection_cpp

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, drc_interfaces, msg, MotorFeedback)() {
  return &::drc_interfaces::msg::rosidl_typesupport_introspection_cpp::MotorFeedback_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif
