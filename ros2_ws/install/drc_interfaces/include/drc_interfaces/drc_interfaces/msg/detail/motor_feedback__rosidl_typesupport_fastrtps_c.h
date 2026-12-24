// generated from rosidl_typesupport_fastrtps_c/resource/idl__rosidl_typesupport_fastrtps_c.h.em
// with input from drc_interfaces:msg/MotorFeedback.idl
// generated code does not contain a copyright notice
#ifndef DRC_INTERFACES__MSG__DETAIL__MOTOR_FEEDBACK__ROSIDL_TYPESUPPORT_FASTRTPS_C_H_
#define DRC_INTERFACES__MSG__DETAIL__MOTOR_FEEDBACK__ROSIDL_TYPESUPPORT_FASTRTPS_C_H_


#include <stddef.h>
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_typesupport_interface/macros.h"
#include "drc_interfaces/msg/rosidl_typesupport_fastrtps_c__visibility_control.h"
#include "drc_interfaces/msg/detail/motor_feedback__struct.h"
#include "fastcdr/Cdr.h"

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_drc_interfaces
bool cdr_serialize_drc_interfaces__msg__MotorFeedback(
  const drc_interfaces__msg__MotorFeedback * ros_message,
  eprosima::fastcdr::Cdr & cdr);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_drc_interfaces
bool cdr_deserialize_drc_interfaces__msg__MotorFeedback(
  eprosima::fastcdr::Cdr &,
  drc_interfaces__msg__MotorFeedback * ros_message);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_drc_interfaces
size_t get_serialized_size_drc_interfaces__msg__MotorFeedback(
  const void * untyped_ros_message,
  size_t current_alignment);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_drc_interfaces
size_t max_serialized_size_drc_interfaces__msg__MotorFeedback(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_drc_interfaces
bool cdr_serialize_key_drc_interfaces__msg__MotorFeedback(
  const drc_interfaces__msg__MotorFeedback * ros_message,
  eprosima::fastcdr::Cdr & cdr);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_drc_interfaces
size_t get_serialized_size_key_drc_interfaces__msg__MotorFeedback(
  const void * untyped_ros_message,
  size_t current_alignment);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_drc_interfaces
size_t max_serialized_size_key_drc_interfaces__msg__MotorFeedback(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_drc_interfaces
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, drc_interfaces, msg, MotorFeedback)();

#ifdef __cplusplus
}
#endif

#endif  // DRC_INTERFACES__MSG__DETAIL__MOTOR_FEEDBACK__ROSIDL_TYPESUPPORT_FASTRTPS_C_H_
