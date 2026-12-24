// generated from rosidl_generator_c/resource/idl__description.c.em
// with input from drc_interfaces:msg/MotorFeedback.idl
// generated code does not contain a copyright notice

#include "drc_interfaces/msg/detail/motor_feedback__functions.h"

ROSIDL_GENERATOR_C_PUBLIC_drc_interfaces
const rosidl_type_hash_t *
drc_interfaces__msg__MotorFeedback__get_type_hash(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_type_hash_t hash = {1, {
      0xa9, 0x8a, 0x37, 0x02, 0xa1, 0x61, 0xf9, 0x3d,
      0x08, 0xfe, 0xd6, 0xc3, 0x4a, 0x2b, 0x23, 0x4a,
      0x0e, 0xd2, 0x41, 0x18, 0x4c, 0x66, 0x98, 0x59,
      0x13, 0xda, 0xa2, 0x46, 0x9f, 0x35, 0x59, 0xdd,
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

static char drc_interfaces__msg__MotorFeedback__TYPE_NAME[] = "drc_interfaces/msg/MotorFeedback";
static char builtin_interfaces__msg__Time__TYPE_NAME[] = "builtin_interfaces/msg/Time";
static char std_msgs__msg__Header__TYPE_NAME[] = "std_msgs/msg/Header";

// Define type names, field names, and default values
static char drc_interfaces__msg__MotorFeedback__FIELD_NAME__header[] = "header";
static char drc_interfaces__msg__MotorFeedback__FIELD_NAME__motor_rpm[] = "motor_rpm";
static char drc_interfaces__msg__MotorFeedback__FIELD_NAME__motor_position[] = "motor_position";
static char drc_interfaces__msg__MotorFeedback__FIELD_NAME__motor_current[] = "motor_current";
static char drc_interfaces__msg__MotorFeedback__FIELD_NAME__valid[] = "valid";

static rosidl_runtime_c__type_description__Field drc_interfaces__msg__MotorFeedback__FIELDS[] = {
  {
    {drc_interfaces__msg__MotorFeedback__FIELD_NAME__header, 6, 6},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_NESTED_TYPE,
      0,
      0,
      {std_msgs__msg__Header__TYPE_NAME, 19, 19},
    },
    {NULL, 0, 0},
  },
  {
    {drc_interfaces__msg__MotorFeedback__FIELD_NAME__motor_rpm, 9, 9},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_FLOAT_ARRAY,
      4,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {drc_interfaces__msg__MotorFeedback__FIELD_NAME__motor_position, 14, 14},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_FLOAT_ARRAY,
      4,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {drc_interfaces__msg__MotorFeedback__FIELD_NAME__motor_current, 13, 13},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_FLOAT_ARRAY,
      4,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {drc_interfaces__msg__MotorFeedback__FIELD_NAME__valid, 5, 5},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_BOOLEAN,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
};

static rosidl_runtime_c__type_description__IndividualTypeDescription drc_interfaces__msg__MotorFeedback__REFERENCED_TYPE_DESCRIPTIONS[] = {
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
drc_interfaces__msg__MotorFeedback__get_type_description(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static bool constructed = false;
  static const rosidl_runtime_c__type_description__TypeDescription description = {
    {
      {drc_interfaces__msg__MotorFeedback__TYPE_NAME, 32, 32},
      {drc_interfaces__msg__MotorFeedback__FIELDS, 5, 5},
    },
    {drc_interfaces__msg__MotorFeedback__REFERENCED_TYPE_DESCRIPTIONS, 2, 2},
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
  "# \\xe5\\x90\\x84\\xe3\\x83\\xa2\\xe3\\x83\\xbc\\xe3\\x82\\xbf\\xe3\\x83\\xbc\\xe3\\x81\\xae\\xe5\\x9b\\x9e\\xe8\\xbb\\xa2\\xe9\\x80\\x9f\\xe5\\xba\\xa6 [rpm]\n"
  "float32[4] motor_rpm\n"
  "\n"
  "# \\xe5\\x90\\x84\\xe3\\x83\\xa2\\xe3\\x83\\xbc\\xe3\\x82\\xbf\\xe3\\x83\\xbc\\xe3\\x81\\xae\\xe7\\xb4\\xaf\\xe7\\xa9\\x8d\\xe5\\x9b\\x9e\\xe8\\xbb\\xa2\\xe8\\xa7\\x92 [rad]\n"
  "float32[4] motor_position\n"
  "\n"
  "# \\xe3\\x83\\xa2\\xe3\\x83\\xbc\\xe3\\x82\\xbf\\xe3\\x83\\xbc\\xe9\\x9b\\xbb\\xe6\\xb5\\x81 [A]\n"
  "float32[4] motor_current\n"
  "\n"
  "# \\xe3\\x82\\xa8\\xe3\\x83\\xb3\\xe3\\x82\\xb3\\xe3\\x83\\xbc\\xe3\\x83\\x80\\xe3\\x83\\xbb\\xe3\\x83\\xa2\\xe3\\x83\\xbc\\xe3\\x82\\xbf\\xe3\\x83\\xbc\\xe6\\x83\\x85\\xe5\\xa0\\xb1\\xe3\\x81\\x8c\\xe6\\x9c\\x89\\xe5\\x8a\\xb9\\xe3\\x81\\x8b\n"
  "bool valid";

static char msg_encoding[] = "msg";

// Define all individual source functions

const rosidl_runtime_c__type_description__TypeSource *
drc_interfaces__msg__MotorFeedback__get_individual_type_description_source(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static const rosidl_runtime_c__type_description__TypeSource source = {
    {drc_interfaces__msg__MotorFeedback__TYPE_NAME, 32, 32},
    {msg_encoding, 3, 3},
    {toplevel_type_raw_source, 181, 181},
  };
  return &source;
}

const rosidl_runtime_c__type_description__TypeSource__Sequence *
drc_interfaces__msg__MotorFeedback__get_type_description_sources(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_runtime_c__type_description__TypeSource sources[3];
  static const rosidl_runtime_c__type_description__TypeSource__Sequence source_sequence = {sources, 3, 3};
  static bool constructed = false;
  if (!constructed) {
    sources[0] = *drc_interfaces__msg__MotorFeedback__get_individual_type_description_source(NULL),
    sources[1] = *builtin_interfaces__msg__Time__get_individual_type_description_source(NULL);
    sources[2] = *std_msgs__msg__Header__get_individual_type_description_source(NULL);
    constructed = true;
  }
  return &source_sequence;
}
