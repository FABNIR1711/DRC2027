#include "controller.hpp"
namespace drc {
Controller::Controller(uint32_t generation, Profile p) : profile(p) {
  if (!generation) {
    internal_fault = true;
    state_ = Fault;
    errors = 4096;
    return;
  }
  session_ = uint64_t(generation) << 32 | 1;
  state_ = Disarmed;
}
bool Controller::permitted() const {
  return session_ && profile.configured() && inputs.permit && !inputs.estop && !inputs.uart_fault &&
         (!profile.lift || inputs.limits_valid) &&
         (state_ == Armed || state_ == Active || state_ == Disarmed);
}
void Controller::revoke(State target) {
  command_ = {};
  owner = accepted = out_seq = 0;
  has_seq = echo_valid = lift_running = false;
  for (auto &h : history)
    h.valid = false;
  if (session_) {
    if (uint32_t(session_) == UINT32_MAX) {
      session_ = 0;
      internal_fault = true;
      errors |= 4096;
      if (target != Estop)
        target = Fault;
    } else
      ++session_;
  }
  state_ = target;
  dirty = true;
}
void Controller::tick(uint64_t now, Inputs in) {
  inputs = in;
  if (in.estop) {
    errors |= 2048;
    if (state_ != Estop)
      revoke(Estop);
    return;
  }
  if (state_ == Estop)
    return;
  uint32_t faults = 0;
  if (in.upper && in.lower)
    faults |= 64;
  if (profile.lift && (!in.limits_valid || in.lift_stalled ||
                       (lift_running && now - lift_start >= profile.max_lift_ms)))
    faults |= 128;
  if (in.arm_fault)
    faults |= 256;
  if (in.pump_fault)
    faults |= 512;
  if (in.wheel_fault)
    faults |= 1024;
  if (internal_fault)
    faults |= 4096;
  if (faults) {
    errors |= faults;
    if (state_ != Fault)
      revoke(Fault);
    return;
  }
  if (in.uart_fault)
    errors |= 8192;
  if (state_ != Active && state_ != Armed)
    return;
  if (in.uart_fault || now >= deadline) {
    if (now >= deadline)
      errors |= 1;
    revoke(LinkLost);
    return;
  }
  if (!permitted()) {
    revoke(Disarmed);
    return;
  }
  if ((command_.lift == 1 && in.upper) || (command_.lift == 2 && in.lower)) {
    command_.lift = 0;
    lift_running = false;
  }
}
bool Controller::reset(uint64_t now) {
  if (inputs.estop || internal_fault || inputs.uart_fault || state_ == Active || state_ == Armed)
    return false;
  errors = 0;
  reason = Ok;
  revoke(Disarmed);
  tick(now, inputs);
  return state_ == Disarmed;
}
void Controller::reject(Reject e) {
  if (rejected < 65535)
    ++rejected;
  reason = e;
  if (e == Crc && crc_errors < 65535)
    ++crc_errors;
  switch (e) {
  case Crc:
    errors |= 2;
    break;
  case Format:
    errors |= 16;
    break;
  case Order:
    errors |= 4;
    break;
  case Stale:
    errors |= 8;
    break;
  case Value:
    errors |= 32;
    break;
  default:
    break;
  }
}
void Controller::accept(uint64_t now, Reject e, const Frame &f) {
  tick(now, inputs);
  if (e != Ok)
    return reject(e);
  if (f.type == Stop && f.session == 0) {
    if (state_ == Active || state_ == Armed || state_ == Disarmed)
      revoke(Disarmed);
    return;
  }
  if (f.session != session_ || !session_)
    return reject(Identity);
  if (has_seq && !newer(f.seq, accepted))
    return reject(Order);
  const Byte *p = f.p;
  uint32_t echo = get(p), id = get(p + 4);
  const Echo *h = nullptr;
  for (auto &v : history)
    if (v.valid && v.seq == echo)
      h = &v;
  if (!h || now < h->time)
    return reject(Stale);
  if (!permitted())
    return reject(Interlock);
  if (f.type == Arm) {
    if (state_ != Disarmed || !id)
      return reject(Interlock);
    if (now - h->time >= 40)
      return reject(Stale);
    owner = id;
    state_ = Armed;
    dirty = true;
    deadline = now + 100;
  } else if (f.type == Control) {
    if (!owner || id != owner)
      return reject(Identity);
    auto ttl = get(p + 8, 2);
    if (ttl < 40 || ttl > 80 || p[19])
      return reject(Format);
    if (now - h->time >= ttl || (echo_valid && (h->time < last_echo_time ||
                                                (echo != last_echo && !newer(echo, last_echo)))))
      return reject(Stale);
    Command c{s16(p + 10), s16(p + 12), s16(p + 14), p[16], p[17], p[18]};
    auto outside = [](int x, int lim) { return x < -lim || x > lim; };
    if (outside(c.vx, profile.vx) || outside(c.vy, profile.vy) || outside(c.wz, profile.wz) ||
        c.lift > 2 || c.arm > 2 || c.pump > 2 || (!profile.lift && c.lift) ||
        (!profile.arm && c.arm) || (!profile.pump && c.pump != 2)) {
      reject(Value);
      revoke(Fault);
      return;
    }
    if ((state_ == Armed && h->state != Armed) || (!c.neutral() && h->state != Active))
      return reject(Interlock);
    if ((c.lift == 1 && inputs.upper) || (c.lift == 2 && inputs.lower))
      return reject(Interlock);
    if (c.lift && !lift_running)
      lift_start = now;
    lift_running = c.lift != 0;
    if (state_ != Active)
      dirty = true;
    state_ = Active;
    command_ = c;
    deadline = echo_valid && last_echo == echo ? std::min(deadline, h->time + ttl) : h->time + ttl;
    last_echo = echo;
    last_echo_time = h->time;
    echo_valid = true;
  } else
    return reject(Format);
  if (has_seq && f.seq - accepted != 1)
    errors |= 4;
  accepted = f.seq;
  has_seq = true;
}
} // namespace drc
