// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from drc_interfaces:msg/RobotStatus.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "drc_interfaces/msg/robot_status.h"


#ifndef DRC_INTERFACES__MSG__DETAIL__ROBOT_STATUS__STRUCT_H_
#define DRC_INTERFACES__MSG__DETAIL__ROBOT_STATUS__STRUCT_H_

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

/// Struct defined in msg/RobotStatus in the package drc_interfaces.
typedef struct drc_interfaces__msg__RobotStatus
{
  std_msgs__msg__Header header;
  /// 制御モード
  uint8_t mode;
  /// 異常状態
  uint32_t error_flags;
  /// 通信が正常か
  bool communication_ok;
  /// 非常停止状態
  bool emergency_stop;
} drc_interfaces__msg__RobotStatus;

// Struct for a sequence of drc_interfaces__msg__RobotStatus.
typedef struct drc_interfaces__msg__RobotStatus__Sequence
{
  drc_interfaces__msg__RobotStatus * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} drc_interfaces__msg__RobotStatus__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // DRC_INTERFACES__MSG__DETAIL__ROBOT_STATUS__STRUCT_H_
