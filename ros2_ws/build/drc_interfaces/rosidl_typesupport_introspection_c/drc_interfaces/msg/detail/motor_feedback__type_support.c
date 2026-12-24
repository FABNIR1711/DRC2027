// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from drc_interfaces:msg/MotorFeedback.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "drc_interfaces/msg/detail/motor_feedback__rosidl_typesupport_introspection_c.h"
#include "drc_interfaces/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "drc_interfaces/msg/detail/motor_feedback__functions.h"
#include "drc_interfaces/msg/detail/motor_feedback__struct.h"


// Include directives for member types
// Member `header`
#include "std_msgs/msg/header.h"
// Member `header`
#include "std_msgs/msg/detail/header__rosidl_typesupport_introspection_c.h"

#ifdef __cplusplus
extern "C"
{
#endif

void drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__MotorFeedback_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  drc_interfaces__msg__MotorFeedback__init(message_memory);
}

void drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__MotorFeedback_fini_function(void * message_memory)
{
  drc_interfaces__msg__MotorFeedback__fini(message_memory);
}

size_t drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__size_function__MotorFeedback__motor_rpm(
  const void * untyped_member)
{
  (void)untyped_member;
  return 4;
}

const void * drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__get_const_function__MotorFeedback__motor_rpm(
  const void * untyped_member, size_t index)
{
  const float * member =
    (const float *)(untyped_member);
  return &member[index];
}

void * drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__get_function__MotorFeedback__motor_rpm(
  void * untyped_member, size_t index)
{
  float * member =
    (float *)(untyped_member);
  return &member[index];
}

void drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__fetch_function__MotorFeedback__motor_rpm(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const float * item =
    ((const float *)
    drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__get_const_function__MotorFeedback__motor_rpm(untyped_member, index));
  float * value =
    (float *)(untyped_value);
  *value = *item;
}

void drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__assign_function__MotorFeedback__motor_rpm(
  void * untyped_member, size_t index, const void * untyped_value)
{
  float * item =
    ((float *)
    drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__get_function__MotorFeedback__motor_rpm(untyped_member, index));
  const float * value =
    (const float *)(untyped_value);
  *item = *value;
}

size_t drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__size_function__MotorFeedback__motor_position(
  const void * untyped_member)
{
  (void)untyped_member;
  return 4;
}

const void * drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__get_const_function__MotorFeedback__motor_position(
  const void * untyped_member, size_t index)
{
  const float * member =
    (const float *)(untyped_member);
  return &member[index];
}

void * drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__get_function__MotorFeedback__motor_position(
  void * untyped_member, size_t index)
{
  float * member =
    (float *)(untyped_member);
  return &member[index];
}

void drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__fetch_function__MotorFeedback__motor_position(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const float * item =
    ((const float *)
    drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__get_const_function__MotorFeedback__motor_position(untyped_member, index));
  float * value =
    (float *)(untyped_value);
  *value = *item;
}

void drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__assign_function__MotorFeedback__motor_position(
  void * untyped_member, size_t index, const void * untyped_value)
{
  float * item =
    ((float *)
    drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__get_function__MotorFeedback__motor_position(untyped_member, index));
  const float * value =
    (const float *)(untyped_value);
  *item = *value;
}

size_t drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__size_function__MotorFeedback__motor_current(
  const void * untyped_member)
{
  (void)untyped_member;
  return 4;
}

const void * drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__get_const_function__MotorFeedback__motor_current(
  const void * untyped_member, size_t index)
{
  const float * member =
    (const float *)(untyped_member);
  return &member[index];
}

void * drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__get_function__MotorFeedback__motor_current(
  void * untyped_member, size_t index)
{
  float * member =
    (float *)(untyped_member);
  return &member[index];
}

void drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__fetch_function__MotorFeedback__motor_current(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const float * item =
    ((const float *)
    drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__get_const_function__MotorFeedback__motor_current(untyped_member, index));
  float * value =
    (float *)(untyped_value);
  *value = *item;
}

void drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__assign_function__MotorFeedback__motor_current(
  void * untyped_member, size_t index, const void * untyped_value)
{
  float * item =
    ((float *)
    drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__get_function__MotorFeedback__motor_current(untyped_member, index));
  const float * value =
    (const float *)(untyped_value);
  *item = *value;
}

static rosidl_typesupport_introspection_c__MessageMember drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__MotorFeedback_message_member_array[5] = {
  {
    "header",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(drc_interfaces__msg__MotorFeedback, header),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "motor_rpm",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is key
    true,  // is array
    4,  // array size
    false,  // is upper bound
    offsetof(drc_interfaces__msg__MotorFeedback, motor_rpm),  // bytes offset in struct
    NULL,  // default value
    drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__size_function__MotorFeedback__motor_rpm,  // size() function pointer
    drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__get_const_function__MotorFeedback__motor_rpm,  // get_const(index) function pointer
    drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__get_function__MotorFeedback__motor_rpm,  // get(index) function pointer
    drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__fetch_function__MotorFeedback__motor_rpm,  // fetch(index, &value) function pointer
    drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__assign_function__MotorFeedback__motor_rpm,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "motor_position",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is key
    true,  // is array
    4,  // array size
    false,  // is upper bound
    offsetof(drc_interfaces__msg__MotorFeedback, motor_position),  // bytes offset in struct
    NULL,  // default value
    drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__size_function__MotorFeedback__motor_position,  // size() function pointer
    drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__get_const_function__MotorFeedback__motor_position,  // get_const(index) function pointer
    drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__get_function__MotorFeedback__motor_position,  // get(index) function pointer
    drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__fetch_function__MotorFeedback__motor_position,  // fetch(index, &value) function pointer
    drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__assign_function__MotorFeedback__motor_position,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "motor_current",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is key
    true,  // is array
    4,  // array size
    false,  // is upper bound
    offsetof(drc_interfaces__msg__MotorFeedback, motor_current),  // bytes offset in struct
    NULL,  // default value
    drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__size_function__MotorFeedback__motor_current,  // size() function pointer
    drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__get_const_function__MotorFeedback__motor_current,  // get_const(index) function pointer
    drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__get_function__MotorFeedback__motor_current,  // get(index) function pointer
    drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__fetch_function__MotorFeedback__motor_current,  // fetch(index, &value) function pointer
    drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__assign_function__MotorFeedback__motor_current,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "valid",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_BOOLEAN,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(drc_interfaces__msg__MotorFeedback, valid),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__MotorFeedback_message_members = {
  "drc_interfaces__msg",  // message namespace
  "MotorFeedback",  // message name
  5,  // number of fields
  sizeof(drc_interfaces__msg__MotorFeedback),
  false,  // has_any_key_member_
  drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__MotorFeedback_message_member_array,  // message members
  drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__MotorFeedback_init_function,  // function to initialize message memory (memory has to be allocated)
  drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__MotorFeedback_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__MotorFeedback_message_type_support_handle = {
  0,
  &drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__MotorFeedback_message_members,
  get_message_typesupport_handle_function,
  &drc_interfaces__msg__MotorFeedback__get_type_hash,
  &drc_interfaces__msg__MotorFeedback__get_type_description,
  &drc_interfaces__msg__MotorFeedback__get_type_description_sources,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_drc_interfaces
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, drc_interfaces, msg, MotorFeedback)() {
  drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__MotorFeedback_message_member_array[0].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, std_msgs, msg, Header)();
  if (!drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__MotorFeedback_message_type_support_handle.typesupport_identifier) {
    drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__MotorFeedback_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &drc_interfaces__msg__MotorFeedback__rosidl_typesupport_introspection_c__MotorFeedback_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
