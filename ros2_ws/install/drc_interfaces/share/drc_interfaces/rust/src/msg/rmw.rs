#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};


#[link(name = "drc_interfaces__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__drc_interfaces__msg__DriveCommand() -> *const std::ffi::c_void;
}

#[link(name = "drc_interfaces__rosidl_generator_c")]
extern "C" {
    fn drc_interfaces__msg__DriveCommand__init(msg: *mut DriveCommand) -> bool;
    fn drc_interfaces__msg__DriveCommand__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<DriveCommand>, size: usize) -> bool;
    fn drc_interfaces__msg__DriveCommand__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<DriveCommand>);
    fn drc_interfaces__msg__DriveCommand__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<DriveCommand>, out_seq: *mut rosidl_runtime_rs::Sequence<DriveCommand>) -> bool;
}

// Corresponds to drc_interfaces__msg__DriveCommand
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]


// This struct is not documented.
#[allow(missing_docs)]

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct DriveCommand {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::rmw::Header,

    /// 移動速度
    pub vx: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub vy: f32,

    /// 回転角速度
    pub wz: f32,

    /// 指令の有効時間
    pub timeout_ms: u16,

    /// 指令シーケンス番号
    pub sequence: u32,

}



impl Default for DriveCommand {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !drc_interfaces__msg__DriveCommand__init(&mut msg as *mut _) {
        panic!("Call to drc_interfaces__msg__DriveCommand__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for DriveCommand {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { drc_interfaces__msg__DriveCommand__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { drc_interfaces__msg__DriveCommand__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { drc_interfaces__msg__DriveCommand__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for DriveCommand {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for DriveCommand where Self: Sized {
  const TYPE_NAME: &'static str = "drc_interfaces/msg/DriveCommand";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__drc_interfaces__msg__DriveCommand() }
  }
}


#[link(name = "drc_interfaces__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__drc_interfaces__msg__MotorFeedback() -> *const std::ffi::c_void;
}

#[link(name = "drc_interfaces__rosidl_generator_c")]
extern "C" {
    fn drc_interfaces__msg__MotorFeedback__init(msg: *mut MotorFeedback) -> bool;
    fn drc_interfaces__msg__MotorFeedback__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<MotorFeedback>, size: usize) -> bool;
    fn drc_interfaces__msg__MotorFeedback__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<MotorFeedback>);
    fn drc_interfaces__msg__MotorFeedback__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<MotorFeedback>, out_seq: *mut rosidl_runtime_rs::Sequence<MotorFeedback>) -> bool;
}

// Corresponds to drc_interfaces__msg__MotorFeedback
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]


// This struct is not documented.
#[allow(missing_docs)]

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct MotorFeedback {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::rmw::Header,

    /// 各モーターの回転速度
    pub motor_rpm: [f32; 4],

    /// 各モーターの累積回転角
    pub motor_position: [f32; 4],

    /// モーター電流
    pub motor_current: [f32; 4],

    /// エンコーダ・モーター情報が有効か
    pub valid: bool,

}



impl Default for MotorFeedback {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !drc_interfaces__msg__MotorFeedback__init(&mut msg as *mut _) {
        panic!("Call to drc_interfaces__msg__MotorFeedback__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for MotorFeedback {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { drc_interfaces__msg__MotorFeedback__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { drc_interfaces__msg__MotorFeedback__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { drc_interfaces__msg__MotorFeedback__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for MotorFeedback {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for MotorFeedback where Self: Sized {
  const TYPE_NAME: &'static str = "drc_interfaces/msg/MotorFeedback";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__drc_interfaces__msg__MotorFeedback() }
  }
}


#[link(name = "drc_interfaces__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__drc_interfaces__msg__RobotStatus() -> *const std::ffi::c_void;
}

#[link(name = "drc_interfaces__rosidl_generator_c")]
extern "C" {
    fn drc_interfaces__msg__RobotStatus__init(msg: *mut RobotStatus) -> bool;
    fn drc_interfaces__msg__RobotStatus__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<RobotStatus>, size: usize) -> bool;
    fn drc_interfaces__msg__RobotStatus__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<RobotStatus>);
    fn drc_interfaces__msg__RobotStatus__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<RobotStatus>, out_seq: *mut rosidl_runtime_rs::Sequence<RobotStatus>) -> bool;
}

// Corresponds to drc_interfaces__msg__RobotStatus
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]


// This struct is not documented.
#[allow(missing_docs)]

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct RobotStatus {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::rmw::Header,

    /// 制御モード
    pub mode: u8,

    /// 異常状態
    pub error_flags: u32,

    /// 通信が正常か
    pub communication_ok: bool,

    /// 非常停止状態
    pub emergency_stop: bool,

}



impl Default for RobotStatus {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !drc_interfaces__msg__RobotStatus__init(&mut msg as *mut _) {
        panic!("Call to drc_interfaces__msg__RobotStatus__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for RobotStatus {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { drc_interfaces__msg__RobotStatus__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { drc_interfaces__msg__RobotStatus__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { drc_interfaces__msg__RobotStatus__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for RobotStatus {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for RobotStatus where Self: Sized {
  const TYPE_NAME: &'static str = "drc_interfaces/msg/RobotStatus";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__drc_interfaces__msg__RobotStatus() }
  }
}


