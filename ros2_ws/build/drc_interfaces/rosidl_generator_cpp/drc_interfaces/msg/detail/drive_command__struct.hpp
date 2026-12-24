// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from drc_interfaces:msg/DriveCommand.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "drc_interfaces/msg/drive_command.hpp"


#ifndef DRC_INTERFACES__MSG__DETAIL__DRIVE_COMMAND__STRUCT_HPP_
#define DRC_INTERFACES__MSG__DETAIL__DRIVE_COMMAND__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__drc_interfaces__msg__DriveCommand __attribute__((deprecated))
#else
# define DEPRECATED__drc_interfaces__msg__DriveCommand __declspec(deprecated)
#endif

namespace drc_interfaces
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct DriveCommand_
{
  using Type = DriveCommand_<ContainerAllocator>;

  explicit DriveCommand_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->vx = 0.0f;
      this->vy = 0.0f;
      this->wz = 0.0f;
      this->timeout_ms = 0;
      this->sequence = 0ul;
    }
  }

  explicit DriveCommand_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_alloc, _init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->vx = 0.0f;
      this->vy = 0.0f;
      this->wz = 0.0f;
      this->timeout_ms = 0;
      this->sequence = 0ul;
    }
  }

  // field types and members
  using _header_type =
    std_msgs::msg::Header_<ContainerAllocator>;
  _header_type header;
  using _vx_type =
    float;
  _vx_type vx;
  using _vy_type =
    float;
  _vy_type vy;
  using _wz_type =
    float;
  _wz_type wz;
  using _timeout_ms_type =
    uint16_t;
  _timeout_ms_type timeout_ms;
  using _sequence_type =
    uint32_t;
  _sequence_type sequence;

  // setters for named parameter idiom
  Type & set__header(
    const std_msgs::msg::Header_<ContainerAllocator> & _arg)
  {
    this->header = _arg;
    return *this;
  }
  Type & set__vx(
    const float & _arg)
  {
    this->vx = _arg;
    return *this;
  }
  Type & set__vy(
    const float & _arg)
  {
    this->vy = _arg;
    return *this;
  }
  Type & set__wz(
    const float & _arg)
  {
    this->wz = _arg;
    return *this;
  }
  Type & set__timeout_ms(
    const uint16_t & _arg)
  {
    this->timeout_ms = _arg;
    return *this;
  }
  Type & set__sequence(
    const uint32_t & _arg)
  {
    this->sequence = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    drc_interfaces::msg::DriveCommand_<ContainerAllocator> *;
  using ConstRawPtr =
    const drc_interfaces::msg::DriveCommand_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<drc_interfaces::msg::DriveCommand_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<drc_interfaces::msg::DriveCommand_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      drc_interfaces::msg::DriveCommand_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<drc_interfaces::msg::DriveCommand_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      drc_interfaces::msg::DriveCommand_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<drc_interfaces::msg::DriveCommand_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<drc_interfaces::msg::DriveCommand_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<drc_interfaces::msg::DriveCommand_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__drc_interfaces__msg__DriveCommand
    std::shared_ptr<drc_interfaces::msg::DriveCommand_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__drc_interfaces__msg__DriveCommand
    std::shared_ptr<drc_interfaces::msg::DriveCommand_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const DriveCommand_ & other) const
  {
    if (this->header != other.header) {
      return false;
    }
    if (this->vx != other.vx) {
      return false;
    }
    if (this->vy != other.vy) {
      return false;
    }
    if (this->wz != other.wz) {
      return false;
    }
    if (this->timeout_ms != other.timeout_ms) {
      return false;
    }
    if (this->sequence != other.sequence) {
      return false;
    }
    return true;
  }
  bool operator!=(const DriveCommand_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct DriveCommand_

// alias to use template instance with default allocator
using DriveCommand =
  drc_interfaces::msg::DriveCommand_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace drc_interfaces

#endif  // DRC_INTERFACES__MSG__DETAIL__DRIVE_COMMAND__STRUCT_HPP_
