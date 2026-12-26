#pragma once
#include "drive.hpp"
namespace drc {
struct CanData {
  uint16_t id{};
  Byte bytes[8]{};
};
struct C620Config {
  // Logical indices FL, FR, RL, RR. Own a complete group of four on a dedicated bus.
  std::array<Byte, 4> id{};
  std::array<int, 4> polarity{};
  Geometry geometry{};
  unsigned timeout_ms{}, max_temp_c{};
  float feedback_ma_per_count{}; // zero = unavailable, independent of the TX scaling
  float kp{}, ki{}, limit_ma{};  // mA / RPM, mA / (RPM s)
  bool mapping_ok() const;
  bool ready() const;
};
struct MotorSample {
  uint16_t angle{};
  int16_t rpm{}, current_raw{};
  Byte temperature{};
  int64_t ticks{};
  uint64_t received{};
  bool seen{}, continuous{};
};
// All mutable state is owned by one control context.
class C620 {
  C620Config config;
  std::array<MotorSample, 4> samples{};
  std::array<float, 4> integral{};
  bool fault{};
  uint64_t previous{};
  bool regulating{};

public:
  explicit C620(const C620Config &c) : config(c) {}
  const auto &feedback() const { return samples; }
  bool receive(const CanData &, uint64_t now);
  bool measure(uint64_t now, Measurements &);
  bool failed() const { return fault; }
  void trip() {
    fault = true;
    regulating = false;
    integral = {};
  }
  CanData zero();
  // Exactly one step per millisecond; a missed step inhibits the loop.
  CanData step(uint64_t now, const Controller &, bool permit);
  static int16_t demand(float milliamps);
};
} // namespace drc
