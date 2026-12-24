// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from drc_interfaces:msg/DriveCommand.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "drc_interfaces/msg/drive_command.h"


#ifndef DRC_INTERFACES__MSG__DETAIL__DRIVE_COMMAND__STRUCT_H_
#define DRC_INTERFACES__MSG__DETAIL__DRIVE_COMMAND__STRUCT_H_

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

/// Struct defined in msg/DriveCommand in the package drc_interfaces.
typedef struct drc_interfaces__msg__DriveCommand
{
  std_msgs__msg__Header header;
  /// 移動速度
  float vx;
  float vy;
  /// 回転角速度
  float wz;
  /// 指令の有効時間
  uint16_t timeout_ms;
  /// 指令シーケンス番号
  uint32_t sequence;
} drc_interfaces__msg__DriveCommand;

// Struct for a sequence of drc_interfaces__msg__DriveCommand.
typedef struct drc_interfaces__msg__DriveCommand__Sequence
{
  drc_interfaces__msg__DriveCommand * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} drc_interfaces__msg__DriveCommand__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // DRC_INTERFACES__MSG__DETAIL__DRIVE_COMMAND__STRUCT_H_
