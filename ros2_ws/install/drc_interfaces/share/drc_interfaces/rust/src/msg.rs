#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};



// Corresponds to drc_interfaces__msg__DriveCommand

// This struct is not documented.
#[allow(missing_docs)]

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct DriveCommand {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::Header,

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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::DriveCommand::default())
  }
}

impl rosidl_runtime_rs::Message for DriveCommand {
  type RmwMsg = super::msg::rmw::DriveCommand;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Owned(msg.header)).into_owned(),
        vx: msg.vx,
        vy: msg.vy,
        wz: msg.wz,
        timeout_ms: msg.timeout_ms,
        sequence: msg.sequence,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Borrowed(&msg.header)).into_owned(),
      vx: msg.vx,
      vy: msg.vy,
      wz: msg.wz,
      timeout_ms: msg.timeout_ms,
      sequence: msg.sequence,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      header: std_msgs::msg::Header::from_rmw_message(msg.header),
      vx: msg.vx,
      vy: msg.vy,
      wz: msg.wz,
      timeout_ms: msg.timeout_ms,
      sequence: msg.sequence,
    }
  }
}


// Corresponds to drc_interfaces__msg__MotorFeedback

// This struct is not documented.
#[allow(missing_docs)]

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct MotorFeedback {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::Header,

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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::MotorFeedback::default())
  }
}

impl rosidl_runtime_rs::Message for MotorFeedback {
  type RmwMsg = super::msg::rmw::MotorFeedback;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Owned(msg.header)).into_owned(),
        motor_rpm: msg.motor_rpm,
        motor_position: msg.motor_position,
        motor_current: msg.motor_current,
        valid: msg.valid,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Borrowed(&msg.header)).into_owned(),
        motor_rpm: msg.motor_rpm,
        motor_position: msg.motor_position,
        motor_current: msg.motor_current,
      valid: msg.valid,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      header: std_msgs::msg::Header::from_rmw_message(msg.header),
      motor_rpm: msg.motor_rpm,
      motor_position: msg.motor_position,
      motor_current: msg.motor_current,
      valid: msg.valid,
    }
  }
}


// Corresponds to drc_interfaces__msg__RobotStatus

// This struct is not documented.
#[allow(missing_docs)]

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct RobotStatus {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::Header,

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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::RobotStatus::default())
  }
}

impl rosidl_runtime_rs::Message for RobotStatus {
  type RmwMsg = super::msg::rmw::RobotStatus;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Owned(msg.header)).into_owned(),
        mode: msg.mode,
        error_flags: msg.error_flags,
        communication_ok: msg.communication_ok,
        emergency_stop: msg.emergency_stop,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Borrowed(&msg.header)).into_owned(),
      mode: msg.mode,
      error_flags: msg.error_flags,
      communication_ok: msg.communication_ok,
      emergency_stop: msg.emergency_stop,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      header: std_msgs::msg::Header::from_rmw_message(msg.header),
      mode: msg.mode,
      error_flags: msg.error_flags,
      communication_ok: msg.communication_ok,
      emergency_stop: msg.emergency_stop,
    }
  }
}


