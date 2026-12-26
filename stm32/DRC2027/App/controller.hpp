#pragma once
#include "protocol.hpp"
namespace drc {
struct Command {
  int16_t vx{}, vy{}, wz{};
  Byte lift{}, arm{}, pump{2};
  bool neutral() const { return !vx && !vy && !wz && !lift && !arm && pump == 2; }
};
struct Inputs {
  bool permit{}, estop{}, upper{}, lower{}, limits_valid{}, lift_stalled{}, arm_fault{},
      pump_fault{}, wheel_fault{}, uart_fault{};
};
struct Profile {
  int vx{}, vy{}, wz{};
  bool lift{}, arm{}, pump{};
  uint32_t max_lift_ms{};
  bool configured() const {
    return vx > 0 && vy > 0 && wz > 0 && vx <= 32767 && vy <= 32767 && wz <= 32767 &&
           (!lift || max_lift_ms);
  }
};
struct Measurements {
  uint32_t motion_ms{}, mechanism_ms{};
  uint16_t valid{};
  int32_t angle[4]{};
  int16_t rpm[4]{}, current[4]{}, velocity[3]{};
  Byte mechanism_valid{}, lift{}, limits{}, arm{}, pump{};
  uint16_t pump_ma{};
  int32_t height{};
};
// Platform serializes accept(), tick(), reset() and TX commit. No HAL calls inside tick.
class Controller {
  struct Echo {
    uint32_t seq{};
    uint64_t time{};
    State state{};
    bool valid{};
  };
  Echo history[8]{};
  unsigned cursor{};
  Profile profile;
  Inputs inputs{};
  uint64_t session_{}, deadline{}, lift_start{}, last_echo_time{};
  uint32_t owner{}, accepted{}, out_seq{}, errors{}, last_echo{};
  uint16_t crc_errors{}, rejected{};
  Reject reason{};
  State state_{Boot};
  Command command_{};
  bool has_seq{}, echo_valid{}, lift_running{}, dirty{true}, internal_fault{};
  void revoke(State);
  void reject(Reject);
  bool permitted() const;

public:
  // boot_generation must have been atomically reserved in persistent storage. Zero fails closed.
  explicit Controller(uint32_t boot_generation = 0, Profile p = {});
  Controller(const Controller &) = delete;
  Controller &operator=(const Controller &) = delete;
  void tick(uint64_t now, Inputs);
  bool reset(uint64_t now);
  void accept(uint64_t now, Reject, const Frame &);
  State state() const { return state_; }
  uint64_t session() const { return session_; }
  bool changed() const { return dirty; }
  Command command() const { return state_ == Active ? command_ : Command{}; }
  Frame prepare(Byte type, uint64_t now, const Measurements &) const;
  void sent(const Frame &, uint64_t now);
};
class Scheduler {
  uint64_t due[3]{}, extra{};

public:
  Byte next(uint64_t now, const Controller &c) const {
    if (now >= due[0] || (c.changed() && now >= extra))
      return Status;
    if (!c.session())
      return 0;
    if (now >= due[1])
      return Motion;
    return now >= due[2] ? Mechanism : 0;
  }
  void sent(Byte type, uint64_t now) {
    auto &i = due[type - Status];
    if (now >= i)
      i = now + (type == Mechanism ? 50 : 20);
    else
      extra = now + 20;
  }
};
} // namespace drc
