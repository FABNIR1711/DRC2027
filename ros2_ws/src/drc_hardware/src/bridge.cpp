#include "link.hpp"
#include <drc_interfaces/msg/chassis_feedback.hpp>
#include <drc_interfaces/msg/drive_command.hpp>
#include <drc_interfaces/msg/link_status.hpp>
#include <drc_interfaces/msg/mechanism_command.hpp>
#include <drc_interfaces/msg/mechanism_status.hpp>
#include <drc_interfaces/msg/motor_feedback.hpp>
#include <drc_interfaces/msg/robot_status.hpp>
#include <rclcpp/rclcpp.hpp>
#include <std_srvs/srv/trigger.hpp>
#include <thread>
namespace drc {
using namespace drc_interfaces::msg;
using Trigger = std_srvs::srv::Trigger;
using namespace std::chrono_literals;
class Bridge final : public rclcpp::Node {
  template <class T> using Pub = typename rclcpp::Publisher<T>::SharedPtr;
  Pub<MotorFeedback> motors;
  Pub<RobotStatus> robot;
  Pub<ChassisFeedback> chassis;
  Pub<MechanismStatus> mechanisms;
  Pub<LinkStatus> diagnostics;
  rclcpp::Subscription<DriveCommand>::SharedPtr drive_sub;
  rclcpp::Subscription<MechanismCommand>::SharedPtr mechanism_sub;
  rclcpp::Service<Trigger>::SharedPtr arm, stop;
  rclcpp::TimerBase::SharedPtr timer;
  std::unique_ptr<Link> link;
  std::atomic_bool done{false};
  std::thread worker;
  int64_t last_motion{}, last_mechanism{};
  int last_error{};
  uint32_t last_bad{};
  template <typename T> T parameter(const std::string &name, T value) {
    rcl_interfaces::msg::ParameterDescriptor d;
    d.read_only = true;
    return declare_parameter<T>(name, value, d);
  }
  static int64_t stamp_ns(const builtin_interfaces::msg::Time &stamp) {
    if (stamp.sec < 0 || stamp.nanosec >= 1000000000u)
      return 0;
    return int64_t(stamp.sec) * 1000000000 + stamp.nanosec;
  }
  void publish() {
    auto s = link->snapshot();
    auto t = millis();
    if (last_error != s.error) {
      last_error = s.error;
      if (last_error)
        RCLCPP_ERROR(get_logger(), "UART errno=%d", last_error);
      else
        RCLCPP_INFO(get_logger(), "UART reopened");
    }
    if (last_bad != s.bad_frames) {
      last_bad = s.bad_frames;
      RCLCPP_WARN_THROTTLE(get_logger(), *get_clock(), 1000, "RX rejected=%u", last_bad);
    }
    LinkStatus l;
    auto &f = s.status.frame;
    auto p = f.p;
    l.header.stamp = rclcpp::Time(s.status.stamp);
    l.session = f.session;
    l.seq = f.seq;
    l.uptime_ms = get(p);
    l.owner = get(p + 4);
    l.accepted_seq = get(p + 8);
    l.error_flags = get(p + 12);
    l.state = p[16];
    l.flags = p[17];
    l.last_reject = p[18];
    l.crc_errors = get(p + 20, 2);
    l.rejected = get(p + 22, 2);
    l.rx_age_ms = s.status.rx ? std::min<uint64_t>(UINT32_MAX, t - s.status.rx) : UINT32_MAX;
    l.status_valid = s.status.fresh(t, 60);
    l.motion_valid = s.motion.fresh(t, 60);
    l.mechanism_valid = s.mechanism.fresh(t, 150);
    diagnostics->publish(l);
    RobotStatus r;
    r.header = l.header;
    r.mode = l.state;
    r.communication_ok = s.healthy;
    r.emergency_stop = l.flags & 2;
    r.error_flags = l.error_flags;
    robot->publish(r);
    if (l.motion_valid && s.motion.stamp != last_motion) {
      last_motion = s.motion.stamp;
      auto a = s.motion.frame.p;
      MotorFeedback m;
      ChassisFeedback c;
      c.header.stamp = rclcpp::Time(last_motion);
      c.header.frame_id = "base_link";
      c.sample_ms = get(a);
      c.valid_mask = get(a + 4, 2);
      c.vx = s16(a + 38) / 1000.f;
      c.vy = s16(a + 40) / 1000.f;
      c.wz = s16(a + 42) / 1000.f;
      m.header = c.header;
      m.valid = (c.valid_mask & 4095) == 4095;
      for (int j = 0; j < 4; j++) {
        m.motor_position[j] = (c.valid_mask & (1 << j)) ? s.angles[j] / 1000.f : 0;
        m.motor_rpm[j] = s16(a + 22 + 2 * j);
        m.motor_current[j] = s16(a + 30 + 2 * j) / 1000.f;
      }
      motors->publish(m);
      chassis->publish(c);
    }
    if (l.mechanism_valid && s.mechanism.stamp != last_mechanism) {
      last_mechanism = s.mechanism.stamp;
      auto a = s.mechanism.frame.p;
      MechanismStatus m;
      m.header.stamp = rclcpp::Time(last_mechanism);
      m.sample_ms = get(a);
      m.valid = get(a + 4, 2);
      m.lift_state = a[6];
      m.limit_flags = a[7];
      m.arm_state = a[8];
      m.pump_state = a[9];
      m.pump_current = get(a + 10, 2);
      m.lift_position = int32_t(get(a + 12));
      mechanisms->publish(m);
    }
  }

public:
  Bridge() : Node("stm32_bridge_node") {
    auto path = parameter<std::string>("device", "");
    if (path.empty() || get_parameter("use_sim_time").as_bool() || parameter("auto_arm", false))
      throw std::invalid_argument("device required, simulation clock and auto_arm forbidden");
    for (auto pair :
         std::initializer_list<std::pair<std::string, int>>{{"baudrate", 230400},
                                                            {"protocol_version", 1},
                                                            {"control_period_ms", 20},
                                                            {"ttl_ms", 60},
                                                            {"status_timeout_ms", 60},
                                                            {"motion_timeout_ms", 60},
                                                            {"mechanism_timeout_ms", 150},
                                                            {"frame_timeout_ms", 15},
                                                            {"write_timeout_ms", 15}})
      if (parameter(pair.first, pair.second) != pair.second)
        throw std::invalid_argument("v1 fixed parameter " + pair.first);
    auto limits = parameter<std::vector<int64_t>>("motion_limits", {0, 0, 0});
    auto profile = parameter<std::string>("safety_profile", "");
    Config cfg{};
    if (limits.size() != 3)
      throw std::invalid_argument("motion_limits requires three entries");
    cfg.enabled = !profile.empty();
    for (int i = 0; i < 3; i++) {
      if (limits[i] < 0 || limits[i] > 32767)
        throw std::invalid_argument("invalid motion limit");
      cfg.limits[i] = limits[i];
      if (!limits[i])
        cfg.enabled = false;
    }
    for (auto &s : parameter<std::vector<std::string>>("enabled_mechanisms", {})) {
      if (s == "lift")
        cfg.lift = true;
      else if (s == "arm_dc")
        cfg.arm = true;
      else if (s == "pump")
        cfg.pump = true;
      else
        throw std::invalid_argument("unknown mechanism");
    }
    if (!cfg.enabled)
      RCLCPP_WARN(get_logger(), "ARM inhibited: no approved limits/profile");
    link = std::make_unique<Link>(cfg);
    auto qos = rclcpp::QoS(1).best_effort();
    motors = create_publisher<MotorFeedback>("motor_feedback", qos);
    chassis = create_publisher<ChassisFeedback>("chassis_feedback", qos);
    mechanisms = create_publisher<MechanismStatus>("mechanism_status", qos);
    robot = create_publisher<RobotStatus>("robot_status", 1);
    diagnostics = create_publisher<LinkStatus>("link_status", 1);
    drive_sub =
        create_subscription<DriveCommand>("drive_command", qos, [this](const DriveCommand &m) {
          double v[] = {m.vx, m.vy, m.wz};
          link->input(true, stamp_ns(m.header.stamp), m.sequence, m.timeout_ms, v);
        });
    mechanism_sub = create_subscription<MechanismCommand>(
        "mechanism_command", qos, [this](const MechanismCommand &m) {
          double v[] = {double(m.lift), double(m.arm_dc), double(m.pump)};
          link->input(false, stamp_ns(m.header.stamp), m.sequence, m.timeout_ms, v);
        });
    arm = create_service<Trigger>(
        "request_arm", [this](Trigger::Request::SharedPtr, Trigger::Response::SharedPtr r) {
          r->success = link->request_arm();
          r->message = r->success ? "queued; check link_status" : "inhibited";
        });
    stop = create_service<Trigger>(
        "request_stop", [this](Trigger::Request::SharedPtr, Trigger::Response::SharedPtr r) {
          link->request_stop();
          r->success = true;
          r->message = "stop requested";
        });
    timer = create_wall_timer(10ms, [this] { publish(); });
    worker = std::thread([this, path] {
      Transport io(path);
      while (!done)
        io.step(*link);
      io.shutdown();
    });
  }
  ~Bridge() override {
    done = true;
    if (worker.joinable())
      worker.join();
  }
};
} // namespace drc
int main(int argc, char **argv) {
  rclcpp::init(argc, argv);
  try {
    rclcpp::spin(std::make_shared<drc::Bridge>());
  } catch (const std::exception &e) {
    fprintf(stderr, "%s\n", e.what());
    rclcpp::shutdown();
    return 1;
  }
  rclcpp::shutdown();
  return 0;
}
