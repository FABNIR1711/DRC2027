#include <cmath>
#include <diagnostic_msgs/msg/diagnostic_array.hpp>
#include <geometry_msgs/msg/point_stamped.hpp>
#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/laser_scan.hpp>
using namespace std::chrono_literals;
class ScanMonitor final : public rclcpp::Node {
  using Scan = sensor_msgs::msg::LaserScan;
  using Status = diagnostic_msgs::msg::DiagnosticStatus;
  using Array = diagnostic_msgs::msg::DiagnosticArray;
  using Point = geometry_msgs::msg::PointStamped;
  using Clock = std::chrono::steady_clock;
  Clock::time_point last{};
  double interval{}, scan_time{}, nearest{};
  size_t valid{};
  rclcpp::Subscription<Scan>::SharedPtr sub;
  rclcpp::Publisher<Array>::SharedPtr diagnostics;
  rclcpp::Publisher<Point>::SharedPtr point;
  rclcpp::TimerBase::SharedPtr timer;
  void scan(const Scan &s) {
    auto t = Clock::now();
    if (last != Clock::time_point{})
      interval = std::chrono::duration<double>(t - last).count();
    last = t;
    scan_time = s.scan_time;
    valid = 0;
    nearest = INFINITY;
    if (s.header.frame_id.empty() || !std::isfinite(s.angle_min) ||
        !std::isfinite(s.angle_increment) || !s.angle_increment || !std::isfinite(s.range_min) ||
        !std::isfinite(s.range_max) || s.range_min < 0 || s.range_max <= s.range_min)
      return;
    double angle = 0;
    for (size_t i = 0; i < s.ranges.size(); ++i) {
      double r = s.ranges[i];
      if (!std::isfinite(r) || r <= 0 || r < s.range_min || r > s.range_max)
        continue;
      ++valid;
      if (r < nearest) {
        nearest = r;
        angle = s.angle_min + double(i) * s.angle_increment;
      }
    }
    if (!valid)
      return;
    Point p;
    p.header = s.header;
    p.point.x = nearest * std::cos(angle);
    p.point.y = nearest * std::sin(angle);
    point->publish(p);
  }
  void report() {
    Array a;
    a.header.stamp = now();
    Status s;
    s.name = "drc/g2_scan";
    s.hardware_id = "YDLIDAR G2";
    bool stale = last == Clock::time_point{} || Clock::now() - last >= 500ms;
    s.level = stale ? Status::STALE
                    : (!valid || !(scan_time > 0) || !std::isfinite(scan_time) || interval > .25
                           ? Status::WARN
                           : Status::OK);
    s.message = stale                     ? "no recent scan"
                : s.level == Status::WARN ? "check scan quality or period"
                                          : "receiving";
    auto add = [&](const char *k, double value) {
      diagnostic_msgs::msg::KeyValue kv;
      kv.key = k;
      kv.value = std::to_string(value);
      s.values.push_back(kv);
    };
    if (!stale) {
      add("valid_ranges", valid);
      add("scan_time_s", scan_time);
      add("arrival_period_s", interval);
      if (valid)
        add("nearest_m", nearest);
    }
    a.status.push_back(s);
    diagnostics->publish(a);
  }

public:
  ScanMonitor() : Node("scan_monitor") {
    diagnostics = create_publisher<Array>("diagnostics", 1);
    point = create_publisher<Point>("drc/nearest_return", 1);
    sub = create_subscription<Scan>("scan", rclcpp::SensorDataQoS().keep_last(1),
                                    [this](const Scan &s) { scan(s); });
    timer = create_wall_timer(100ms, [this] { report(); });
  }
};
int main(int argc, char **argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<ScanMonitor>());
  rclcpp::shutdown();
}
