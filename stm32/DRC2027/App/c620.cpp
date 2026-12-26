#include "c620.hpp"
namespace drc {
namespace {
constexpr float rpm_per_rad_s = 9.549296586f;
uint16_t be(const Byte *p) { return uint16_t(p[0]) << 8 | p[1]; }
bool positive(float x) { return std::isfinite(x) && x > 0; }
} // namespace
bool C620Config::mapping_ok() const {
  unsigned mask = 0;
  for (int i = 0; i < 4; ++i) {
    if (id[i] < 1 || id[i] > 8 || (polarity[i] != 1 && polarity[i] != -1))
      return false;
    mask |= 1u << (id[i] - 1);
  }
  return mask == 15 || mask == 240;
}
bool C620Config::ready() const {
  return mapping_ok() && geometry.valid() && timeout_ms && max_temp_c && max_temp_c <= 255 &&
         positive(kp) && std::isfinite(ki) && ki >= 0 && positive(limit_ma) && limit_ma <= 20000 &&
         positive(feedback_ma_per_count);
}
int16_t C620::demand(float ma) {
  if (!std::isfinite(ma))
    return 0;
  return int16_t(std::lround(std::clamp(ma, -20000.f, 20000.f) * (16384.f / 20000.f)));
}
bool C620::receive(const CanData &f, uint64_t now) {
  if (!config.mapping_ok())
    return false;
  for (int i = 0; i < 4; i++) {
    if (f.id != 0x200 + config.id[i])
      continue;
    auto &s = samples[i];
    auto p = f.bytes;
    auto a = be(p);
    int rpm = int16_t(be(p + 2));
    if (a >= 8192 || rpm == -32768 || (s.seen && now < s.received)) {
      trip();
      return false;
    }
    if (!s.seen)
      s.continuous = true;
    else {
      int d = int(a) - s.angle;
      if (d > 4096)
        d -= 8192;
      if (d < -4096)
        d += 8192;
      // Half-turn ambiguity cannot be resolved from two samples alone.
      if (std::abs(d) == 4096 || now - s.received >= config.timeout_ms ||
          (config.geometry.valid() &&
           (now - s.received + 1) * config.geometry.max_motor_rad_s >= 3141.59265f)) {
        s.continuous = false;
        trip();
      }
      if (s.continuous)
        s.ticks += config.polarity[i] * d;
    }
    s.angle = a;
    s.rpm = int16_t(config.polarity[i] * rpm);
    s.current_raw = int16_t(be(p + 4));
    s.temperature = p[6];
    s.seen = true;
    s.received = now;
    if ((config.max_temp_c && s.temperature >= config.max_temp_c) ||
        (config.geometry.valid() &&
         std::abs(rpm) > config.geometry.max_motor_rad_s * rpm_per_rad_s))
      trip();
    return true;
  }
  return false;
}
bool C620::measure(uint64_t now, Measurements &m) {
  m.valid = 0;
  m.motion_ms = now;
  Wheels speed{};
  bool all = true;
  for (int i = 0; i < 4; i++) {
    auto &s = samples[i];
    if (!s.seen || now < s.received || now - s.received >= config.timeout_ms) {
      all = false;
      if (s.seen) {
        s.continuous = false;
        trip();
      }
      continue;
    }
    if (s.continuous) {
      m.angle[i] = int32_t(std::llround(double(s.ticks) * (6283.185307179586 / 8192.)));
      m.valid |= 1 << i;
    }
    m.rpm[i] = s.rpm;
    m.valid |= 16 << i;
    speed[i] = s.rpm / rpm_per_rad_s;
    if (positive(config.feedback_ma_per_count)) {
      float ma = s.current_raw * config.polarity[i] * config.feedback_ma_per_count;
      if (std::abs(ma) <= 32767) {
        m.current[i] = std::lround(ma);
        m.valid |= 256 << i;
      } else
        trip();
    }
  }
  Twist v{};
  if (all && !fault && forward(config.geometry, speed, v)) {
    for (int i = 0; i < 3; i++) {
      if (std::abs(v[i]) > 32.767f) {
        trip();
        return false;
      }
      m.velocity[i] = std::lround(v[i] * 1000);
    }
    m.valid |= 4096;
  }
  return all && !fault;
}
CanData C620::zero() {
  integral = {};
  regulating = false;
  return {uint16_t(config.id[0] <= 4 ? 0x200 : 0x1ff)};
}
CanData C620::step(uint64_t now, const Controller &c, bool permit) {
  if (!permit || c.state() != Active || !config.ready() || fault)
    return zero();
  auto cmd = c.command();
  Wheels w{};
  if ((regulating && now - previous != 1) ||
      !inverse(config.geometry, {cmd.vx * .001f, cmd.vy * .001f, cmd.wz * .001f}, w)) {
    trip();
    return zero();
  }
  if (!cmd.vx && !cmd.vy && !cmd.wz)
    return zero();
  previous = now;
  regulating = true;
  CanData result{uint16_t(config.id[0] <= 4 ? 0x200 : 0x1ff)};
  for (int i = 0; i < 4; i++) {
    const auto &s = samples[i];
    if (!s.seen || now - s.received >= config.timeout_ms) {
      trip();
      return zero();
    }
    float e = w[i] * rpm_per_rad_s - s.rpm;
    float candidate = integral[i] + config.ki * e * .001f;
    float ma = config.kp * e + candidate;
    if (!std::isfinite(ma)) {
      trip();
      return zero();
    }
    if (std::abs(ma) <= config.limit_ma)
      integral[i] = candidate;
    int bound = int(config.limit_ma * (16384.f / 20000.f));
    auto value = uint16_t(std::clamp(int(demand(config.polarity[i] * ma)), -bound, bound));
    auto p = result.bytes + 2 * ((config.id[i] - 1) % 4);
    p[0] = value >> 8;
    p[1] = value;
  }
  return result;
}
} // namespace drc
