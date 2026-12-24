// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from drc_interfaces:msg/DriveCommand.idl
// generated code does not contain a copyright notice
#include "drc_interfaces/msg/detail/drive_command__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `header`
#include "std_msgs/msg/detail/header__functions.h"

bool
drc_interfaces__msg__DriveCommand__init(drc_interfaces__msg__DriveCommand * msg)
{
  if (!msg) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__init(&msg->header)) {
    drc_interfaces__msg__DriveCommand__fini(msg);
    return false;
  }
  // vx
  // vy
  // wz
  // timeout_ms
  // sequence
  return true;
}

void
drc_interfaces__msg__DriveCommand__fini(drc_interfaces__msg__DriveCommand * msg)
{
  if (!msg) {
    return;
  }
  // header
  std_msgs__msg__Header__fini(&msg->header);
  // vx
  // vy
  // wz
  // timeout_ms
  // sequence
}

bool
drc_interfaces__msg__DriveCommand__are_equal(const drc_interfaces__msg__DriveCommand * lhs, const drc_interfaces__msg__DriveCommand * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__are_equal(
      &(lhs->header), &(rhs->header)))
  {
    return false;
  }
  // vx
  if (lhs->vx != rhs->vx) {
    return false;
  }
  // vy
  if (lhs->vy != rhs->vy) {
    return false;
  }
  // wz
  if (lhs->wz != rhs->wz) {
    return false;
  }
  // timeout_ms
  if (lhs->timeout_ms != rhs->timeout_ms) {
    return false;
  }
  // sequence
  if (lhs->sequence != rhs->sequence) {
    return false;
  }
  return true;
}

bool
drc_interfaces__msg__DriveCommand__copy(
  const drc_interfaces__msg__DriveCommand * input,
  drc_interfaces__msg__DriveCommand * output)
{
  if (!input || !output) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__copy(
      &(input->header), &(output->header)))
  {
    return false;
  }
  // vx
  output->vx = input->vx;
  // vy
  output->vy = input->vy;
  // wz
  output->wz = input->wz;
  // timeout_ms
  output->timeout_ms = input->timeout_ms;
  // sequence
  output->sequence = input->sequence;
  return true;
}

drc_interfaces__msg__DriveCommand *
drc_interfaces__msg__DriveCommand__create(void)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  drc_interfaces__msg__DriveCommand * msg = (drc_interfaces__msg__DriveCommand *)allocator.allocate(sizeof(drc_interfaces__msg__DriveCommand), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(drc_interfaces__msg__DriveCommand));
  bool success = drc_interfaces__msg__DriveCommand__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
drc_interfaces__msg__DriveCommand__destroy(drc_interfaces__msg__DriveCommand * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    drc_interfaces__msg__DriveCommand__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
drc_interfaces__msg__DriveCommand__Sequence__init(drc_interfaces__msg__DriveCommand__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  drc_interfaces__msg__DriveCommand * data = NULL;

  if (size) {
    if (size > SIZE_MAX / sizeof(drc_interfaces__msg__DriveCommand)) {
      return false;
    }
    data = (drc_interfaces__msg__DriveCommand *)allocator.zero_allocate(size, sizeof(drc_interfaces__msg__DriveCommand), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = drc_interfaces__msg__DriveCommand__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        drc_interfaces__msg__DriveCommand__fini(&data[i - 1]);
      }
      allocator.deallocate(data, allocator.state);
      return false;
    }
  }
  array->data = data;
  array->size = size;
  array->capacity = size;
  return true;
}

void
drc_interfaces__msg__DriveCommand__Sequence__fini(drc_interfaces__msg__DriveCommand__Sequence * array)
{
  if (!array) {
    return;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();

  if (array->data) {
    // ensure that data and capacity values are consistent
    assert(array->capacity > 0);
    // finalize all array elements
    for (size_t i = 0; i < array->capacity; ++i) {
      drc_interfaces__msg__DriveCommand__fini(&array->data[i]);
    }
    allocator.deallocate(array->data, allocator.state);
    array->data = NULL;
    array->size = 0;
    array->capacity = 0;
  } else {
    // ensure that data, size, and capacity values are consistent
    assert(0 == array->size);
    assert(0 == array->capacity);
  }
}

drc_interfaces__msg__DriveCommand__Sequence *
drc_interfaces__msg__DriveCommand__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  drc_interfaces__msg__DriveCommand__Sequence * array = (drc_interfaces__msg__DriveCommand__Sequence *)allocator.allocate(sizeof(drc_interfaces__msg__DriveCommand__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = drc_interfaces__msg__DriveCommand__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
drc_interfaces__msg__DriveCommand__Sequence__destroy(drc_interfaces__msg__DriveCommand__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    drc_interfaces__msg__DriveCommand__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
drc_interfaces__msg__DriveCommand__Sequence__are_equal(const drc_interfaces__msg__DriveCommand__Sequence * lhs, const drc_interfaces__msg__DriveCommand__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!drc_interfaces__msg__DriveCommand__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
drc_interfaces__msg__DriveCommand__Sequence__copy(
  const drc_interfaces__msg__DriveCommand__Sequence * input,
  drc_interfaces__msg__DriveCommand__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    if (input->size > SIZE_MAX / sizeof(drc_interfaces__msg__DriveCommand)) {
      return false;
    }
    const size_t allocation_size =
      input->size * sizeof(drc_interfaces__msg__DriveCommand);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    drc_interfaces__msg__DriveCommand * data =
      (drc_interfaces__msg__DriveCommand *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!drc_interfaces__msg__DriveCommand__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          drc_interfaces__msg__DriveCommand__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!drc_interfaces__msg__DriveCommand__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
