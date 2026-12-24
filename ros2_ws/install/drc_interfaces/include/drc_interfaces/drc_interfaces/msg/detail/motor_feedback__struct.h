// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from drc_interfaces:msg/MotorFeedback.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "drc_interfaces/msg/motor_feedback.h"


#ifndef DRC_INTERFACES__MSG__DETAIL__MOTOR_FEEDBACK__STRUCT_H_
#define DRC_INTERFACES__MSG__DETAIL__MOTOR_FEEDBACK__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// Constants defined in the message

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__struct.h"

/// Struct defined in msg/MotorFeedback in the package drc_interfaces.
typedef struct drc_interfaces__msg__MotorFeedback
{
  std_msgs__msg__Header header;
  /// 各モーターの回転速度
  float motor_rpm[4];
  /// 各モーターの累積回転角
  float motor_position[4];
  /// モーター電流
  float motor_current[4];
  /// エンコーダ・モーター情報が有効か
  bool valid;
} drc_interfaces__msg__MotorFeedback;

// Struct for a sequence of drc_interfaces__msg__MotorFeedback.
typedef struct drc_interfaces__msg__MotorFeedback__Sequence
{
  drc_interfaces__msg__MotorFeedback * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} drc_interfaces__msg__MotorFeedback__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // DRC_INTERFACES__MSG__DETAIL__MOTOR_FEEDBACK__STRUCT_H_
