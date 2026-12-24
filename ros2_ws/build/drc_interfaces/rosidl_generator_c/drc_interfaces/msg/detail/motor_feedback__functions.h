// generated from rosidl_generator_c/resource/idl__functions.h.em
// with input from drc_interfaces:msg/MotorFeedback.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "drc_interfaces/msg/motor_feedback.h"


#ifndef DRC_INTERFACES__MSG__DETAIL__MOTOR_FEEDBACK__FUNCTIONS_H_
#define DRC_INTERFACES__MSG__DETAIL__MOTOR_FEEDBACK__FUNCTIONS_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stdlib.h>

#include "rosidl_runtime_c/action_type_support_struct.h"
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_runtime_c/service_type_support_struct.h"
#include "rosidl_runtime_c/type_description/type_description__struct.h"
#include "rosidl_runtime_c/type_description/type_source__struct.h"
#include "rosidl_runtime_c/type_hash.h"
#include "rosidl_runtime_c/visibility_control.h"
#include "drc_interfaces/msg/rosidl_generator_c__visibility_control.h"

#include "drc_interfaces/msg/detail/motor_feedback__struct.h"

/// Initialize msg/MotorFeedback message.
/**
 * If the init function is called twice for the same message without
 * calling fini inbetween previously allocated memory will be leaked.
 * \param[in,out] msg The previously allocated message pointer.
 * Fields without a default value will not be initialized by this function.
 * You might want to call memset(msg, 0, sizeof(
 * drc_interfaces__msg__MotorFeedback
 * )) before or use
 * drc_interfaces__msg__MotorFeedback__create()
 * to allocate and initialize the message.
 * \return true if initialization was successful, otherwise false
 */
ROSIDL_GENERATOR_C_PUBLIC_drc_interfaces
bool
drc_interfaces__msg__MotorFeedback__init(drc_interfaces__msg__MotorFeedback * msg);

/// Finalize msg/MotorFeedback message.
/**
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_drc_interfaces
void
drc_interfaces__msg__MotorFeedback__fini(drc_interfaces__msg__MotorFeedback * msg);

/// Create msg/MotorFeedback message.
/**
 * It allocates the memory for the message, sets the memory to zero, and
 * calls
 * drc_interfaces__msg__MotorFeedback__init().
 * \return The pointer to the initialized message if successful,
 * otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_drc_interfaces
drc_interfaces__msg__MotorFeedback *
drc_interfaces__msg__MotorFeedback__create(void);

/// Destroy msg/MotorFeedback message.
/**
 * It calls
 * drc_interfaces__msg__MotorFeedback__fini()
 * and frees the memory of the message.
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_drc_interfaces
void
drc_interfaces__msg__MotorFeedback__destroy(drc_interfaces__msg__MotorFeedback * msg);

/// Check for msg/MotorFeedback message equality.
/**
 * \param[in] lhs The message on the left hand size of the equality operator.
 * \param[in] rhs The message on the right hand size of the equality operator.
 * \return true if messages are equal, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_drc_interfaces
bool
drc_interfaces__msg__MotorFeedback__are_equal(const drc_interfaces__msg__MotorFeedback * lhs, const drc_interfaces__msg__MotorFeedback * rhs);

/// Copy a msg/MotorFeedback message.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source message pointer.
 * \param[out] output The target message pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer is null
 *   or memory allocation fails.
 */
ROSIDL_GENERATOR_C_PUBLIC_drc_interfaces
bool
drc_interfaces__msg__MotorFeedback__copy(
  const drc_interfaces__msg__MotorFeedback * input,
  drc_interfaces__msg__MotorFeedback * output);

/// Retrieve pointer to the hash of the description of this type.
ROSIDL_GENERATOR_C_PUBLIC_drc_interfaces
const rosidl_type_hash_t *
drc_interfaces__msg__MotorFeedback__get_type_hash(
  const rosidl_message_type_support_t * type_support);

/// Retrieve pointer to the description of this type.
ROSIDL_GENERATOR_C_PUBLIC_drc_interfaces
const rosidl_runtime_c__type_description__TypeDescription *
drc_interfaces__msg__MotorFeedback__get_type_description(
  const rosidl_message_type_support_t * type_support);

/// Retrieve pointer to the single raw source text that defined this type.
ROSIDL_GENERATOR_C_PUBLIC_drc_interfaces
const rosidl_runtime_c__type_description__TypeSource *
drc_interfaces__msg__MotorFeedback__get_individual_type_description_source(
  const rosidl_message_type_support_t * type_support);

/// Retrieve pointer to the recursive raw sources that defined the description of this type.
ROSIDL_GENERATOR_C_PUBLIC_drc_interfaces
const rosidl_runtime_c__type_description__TypeSource__Sequence *
drc_interfaces__msg__MotorFeedback__get_type_description_sources(
  const rosidl_message_type_support_t * type_support);

/// Initialize array of msg/MotorFeedback messages.
/**
 * It allocates the memory for the number of elements and calls
 * drc_interfaces__msg__MotorFeedback__init()
 * for each element of the array.
 * \param[in,out] array The allocated array pointer.
 * \param[in] size The size / capacity of the array.
 * \return true if initialization was successful, otherwise false
 * If the array pointer is valid and the size is zero it is guaranteed
 # to return true.
 */
ROSIDL_GENERATOR_C_PUBLIC_drc_interfaces
bool
drc_interfaces__msg__MotorFeedback__Sequence__init(drc_interfaces__msg__MotorFeedback__Sequence * array, size_t size);

/// Finalize array of msg/MotorFeedback messages.
/**
 * It calls
 * drc_interfaces__msg__MotorFeedback__fini()
 * for each element of the array and frees the memory for the number of
 * elements.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_drc_interfaces
void
drc_interfaces__msg__MotorFeedback__Sequence__fini(drc_interfaces__msg__MotorFeedback__Sequence * array);

/// Create array of msg/MotorFeedback messages.
/**
 * It allocates the memory for the array and calls
 * drc_interfaces__msg__MotorFeedback__Sequence__init().
 * \param[in] size The size / capacity of the array.
 * \return The pointer to the initialized array if successful, otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_drc_interfaces
drc_interfaces__msg__MotorFeedback__Sequence *
drc_interfaces__msg__MotorFeedback__Sequence__create(size_t size);

/// Destroy array of msg/MotorFeedback messages.
/**
 * It calls
 * drc_interfaces__msg__MotorFeedback__Sequence__fini()
 * on the array,
 * and frees the memory of the array.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_drc_interfaces
void
drc_interfaces__msg__MotorFeedback__Sequence__destroy(drc_interfaces__msg__MotorFeedback__Sequence * array);

/// Check for msg/MotorFeedback message array equality.
/**
 * \param[in] lhs The message array on the left hand size of the equality operator.
 * \param[in] rhs The message array on the right hand size of the equality operator.
 * \return true if message arrays are equal in size and content, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_drc_interfaces
bool
drc_interfaces__msg__MotorFeedback__Sequence__are_equal(const drc_interfaces__msg__MotorFeedback__Sequence * lhs, const drc_interfaces__msg__MotorFeedback__Sequence * rhs);

/// Copy an array of msg/MotorFeedback messages.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source array pointer.
 * \param[out] output The target array pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer
 *   is null or memory allocation fails.
 */
ROSIDL_GENERATOR_C_PUBLIC_drc_interfaces
bool
drc_interfaces__msg__MotorFeedback__Sequence__copy(
  const drc_interfaces__msg__MotorFeedback__Sequence * input,
  drc_interfaces__msg__MotorFeedback__Sequence * output);

#ifdef __cplusplus
}
#endif

#endif  // DRC_INTERFACES__MSG__DETAIL__MOTOR_FEEDBACK__FUNCTIONS_H_
