// generated from rosidl_generator_c/resource/idl__description.c.em
// with input from drc_interfaces:msg/RobotStatus.idl
// generated code does not contain a copyright notice

#include "drc_interfaces/msg/detail/robot_status__functions.h"

ROSIDL_GENERATOR_C_PUBLIC_drc_interfaces
const rosidl_type_hash_t *
drc_interfaces__msg__RobotStatus__get_type_hash(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_type_hash_t hash = {1, {
      0x9c, 0xb0, 0x07, 0x79, 0x5e, 0x30, 0xb3, 0x31,
      0x6f, 0xd6, 0x85, 0x0a, 0x95, 0x28, 0x06, 0x13,
      0x20, 0xf4, 0x47, 0x9e, 0x8e, 0x9a, 0xd1, 0x17,
      0x1a, 0x3c, 0x66, 0x0f, 0x7d, 0x38, 0xfc, 0x14,
    }};
  return &hash;
}

#include <assert.h>
#include <string.h>

// Include directives for referenced types
#include "std_msgs/msg/detail/header__functions.h"
#include "builtin_interfaces/msg/detail/time__functions.h"

// Hashes for external referenced types
#ifndef NDEBUG
static const rosidl_type_hash_t builtin_interfaces__msg__Time__EXPECTED_HASH = {1, {
    0xb1, 0x06, 0x23, 0x5e, 0x25, 0xa4, 0xc5, 0xed,
    0x35, 0x09, 0x8a, 0xa0, 0xa6, 0x1a, 0x3e, 0xe9,
    0xc9, 0xb1, 0x8d, 0x19, 0x7f, 0x39, 0x8b, 0x0e,
    0x42, 0x06, 0xce, 0xa9, 0xac, 0xf9, 0xc1, 0x97,
  }};
static const rosidl_type_hash_t std_msgs__msg__Header__EXPECTED_HASH = {1, {
    0xf4, 0x9f, 0xb3, 0xae, 0x2c, 0xf0, 0x70, 0xf7,
    0x93, 0x64, 0x5f, 0xf7, 0x49, 0x68, 0x3a, 0xc6,
    0xb0, 0x62, 0x03, 0xe4, 0x1c, 0x89, 0x1e, 0x17,
    0x70, 0x1b, 0x1c, 0xb5, 0x97, 0xce, 0x6a, 0x01,
  }};
#endif

static char drc_interfaces__msg__RobotStatus__TYPE_NAME[] = "drc_interfaces/msg/RobotStatus";
static char builtin_interfaces__msg__Time__TYPE_NAME[] = "builtin_interfaces/msg/Time";
static char std_msgs__msg__Header__TYPE_NAME[] = "std_msgs/msg/Header";

// Define type names, field names, and default values
static char drc_interfaces__msg__RobotStatus__FIELD_NAME__header[] = "header";
static char drc_interfaces__msg__RobotStatus__FIELD_NAME__mode[] = "mode";
static char drc_interfaces__msg__RobotStatus__FIELD_NAME__error_flags[] = "error_flags";
static char drc_interfaces__msg__RobotStatus__FIELD_NAME__communication_ok[] = "communication_ok";
static char drc_interfaces__msg__RobotStatus__FIELD_NAME__emergency_stop[] = "emergency_stop";

static rosidl_runtime_c__type_description__Field drc_interfaces__msg__RobotStatus__FIELDS[] = {
  {
    {drc_interfaces__msg__RobotStatus__FIELD_NAME__header, 6, 6},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_NESTED_TYPE,
      0,
      0,
      {std_msgs__msg__Header__TYPE_NAME, 19, 19},
    },
    {NULL, 0, 0},
  },
  {
    {drc_interfaces__msg__RobotStatus__FIELD_NAME__mode, 4, 4},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_UINT8,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {drc_interfaces__msg__RobotStatus__FIELD_NAME__error_flags, 11, 11},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_UINT32,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {drc_interfaces__msg__RobotStatus__FIELD_NAME__communication_ok, 16, 16},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_BOOLEAN,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {drc_interfaces__msg__RobotStatus__FIELD_NAME__emergency_stop, 14, 14},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_BOOLEAN,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
};

static rosidl_runtime_c__type_description__IndividualTypeDescription drc_interfaces__msg__RobotStatus__REFERENCED_TYPE_DESCRIPTIONS[] = {
  {
    {builtin_interfaces__msg__Time__TYPE_NAME, 27, 27},
    {NULL, 0, 0},
  },
  {
    {std_msgs__msg__Header__TYPE_NAME, 19, 19},
    {NULL, 0, 0},
  },
};

const rosidl_runtime_c__type_description__TypeDescription *
drc_interfaces__msg__RobotStatus__get_type_description(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static bool constructed = false;
  static const rosidl_runtime_c__type_description__TypeDescription description = {
    {
      {drc_interfaces__msg__RobotStatus__TYPE_NAME, 30, 30},
      {drc_interfaces__msg__RobotStatus__FIELDS, 5, 5},
    },
    {drc_interfaces__msg__RobotStatus__REFERENCED_TYPE_DESCRIPTIONS, 2, 2},
  };
  if (!constructed) {
    assert(0 == memcmp(&builtin_interfaces__msg__Time__EXPECTED_HASH, builtin_interfaces__msg__Time__get_type_hash(NULL), sizeof(rosidl_type_hash_t)));
    description.referenced_type_descriptions.data[0].fields = builtin_interfaces__msg__Time__get_type_description(NULL)->type_description.fields;
    assert(0 == memcmp(&std_msgs__msg__Header__EXPECTED_HASH, std_msgs__msg__Header__get_type_hash(NULL), sizeof(rosidl_type_hash_t)));
    description.referenced_type_descriptions.data[1].fields = std_msgs__msg__Header__get_type_description(NULL)->type_description.fields;
    constructed = true;
  }
  return &description;
}

static char toplevel_type_raw_source[] =
  "std_msgs/Header header\n"
  "\n"
  "# \\xe5\\x88\\xb6\\xe5\\xbe\\xa1\\xe3\\x83\\xa2\\xe3\\x83\\xbc\\xe3\\x83\\x89\n"
  "uint8 mode\n"
  "\n"
  "# \\xe7\\x95\\xb0\\xe5\\xb8\\xb8\\xe7\\x8a\\xb6\\xe6\\x85\\x8b\n"
  "uint32 error_flags\n"
  "\n"
  "# \\xe9\\x80\\x9a\\xe4\\xbf\\xa1\\xe3\\x81\\x8c\\xe6\\xad\\xa3\\xe5\\xb8\\xb8\\xe3\\x81\\x8b\n"
  "bool communication_ok\n"
  "\n"
  "# \\xe9\\x9d\\x9e\\xe5\\xb8\\xb8\\xe5\\x81\\x9c\\xe6\\xad\\xa2\\xe7\\x8a\\xb6\\xe6\\x85\\x8b\n"
  "bool emergency_stop";

static char msg_encoding[] = "msg";

// Define all individual source functions

const rosidl_runtime_c__type_description__TypeSource *
drc_interfaces__msg__RobotStatus__get_individual_type_description_source(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static const rosidl_runtime_c__type_description__TypeSource source = {
    {drc_interfaces__msg__RobotStatus__TYPE_NAME, 30, 30},
    {msg_encoding, 3, 3},
    {toplevel_type_raw_source, 132, 132},
  };
  return &source;
}

const rosidl_runtime_c__type_description__TypeSource__Sequence *
drc_interfaces__msg__RobotStatus__get_type_description_sources(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_runtime_c__type_description__TypeSource sources[3];
  static const rosidl_runtime_c__type_description__TypeSource__Sequence source_sequence = {sources, 3, 3};
  static bool constructed = false;
  if (!constructed) {
    sources[0] = *drc_interfaces__msg__RobotStatus__get_individual_type_description_source(NULL),
    sources[1] = *builtin_interfaces__msg__Time__get_individual_type_description_source(NULL);
    sources[2] = *std_msgs__msg__Header__get_individual_type_description_source(NULL);
    constructed = true;
  }
  return &source_sequence;
}
