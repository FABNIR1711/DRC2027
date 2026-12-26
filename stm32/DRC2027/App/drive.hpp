#pragma once
#include "controller.hpp"
#include <cmath>
namespace drc {
struct Geometry {
  float radius_m{}, half_length_m{}, half_width_m{}, ratio{}, max_motor_rad_s{};
  bool valid() const {
    for (float x : {radius_m, half_length_m, half_width_m, ratio, max_motor_rad_s})
      if (!std::isfinite(x) || x <= 0)
        return false;
    return true;
  }
};
using Wheels = std::array<float, 4>;
using Twist = std::array<float, 3>;
// X roller arrangement, positive wheel rotation produces forward motion.
inline bool inverse(const Geometry &g, Twist v, Wheels &out) {
  out = {};
  if (!g.valid())
    return false;
  float x = v[0], y = v[1], z = (g.half_length_m + g.half_width_m) * v[2];
  Wheels result{x - y - z, x + y + z, x + y - z, x - y + z};
  for (auto &w : result) {
    w *= g.ratio / g.radius_m;
    if (!std::isfinite(w) || std::abs(w) > g.max_motor_rad_s)
      return false;
  }
  out = result;
  return true;
}
inline bool forward(const Geometry &g, Wheels w, Twist &out) {
  out = {};
  if (!g.valid())
    return false;
  for (auto &v : w) {
    if (!std::isfinite(v))
      return false;
    v *= g.radius_m / (4 * g.ratio);
  }
  Twist v{w[0] + w[1] + w[2] + w[3], -w[0] + w[1] + w[2] - w[3],
          (-w[0] + w[1] - w[2] + w[3]) / (g.half_length_m + g.half_width_m)};
  for (auto x : v)
    if (!std::isfinite(x))
      return false;
  out = v;
  return true;
}
struct Targets {
  Wheels motor_rad_s{};
  Byte lift{}, arm{}, pump{2};
};
struct Hardware {
  virtual void safe() = 0;
  // Board adapter validates all axes/interlocks before a single commit.
  virtual bool apply(const Targets &) = 0;

protected:
  ~Hardware() = default;
};
struct Inhibited final : Hardware {
  void safe() override {}
  bool apply(const Targets &) override { return false; }
};
inline bool output(const Controller &c, const Geometry &g, Hardware &hw) {
  auto v = c.command();
  Targets t{{}, v.lift, v.arm, v.pump};
  if (c.state() != Active ||
      !inverse(g, {v.vx * .001f, v.vy * .001f, v.wz * .001f}, t.motor_rad_s) || !hw.apply(t)) {
    hw.safe();
    return false;
  }
  return true;
}
} // namespace drc
