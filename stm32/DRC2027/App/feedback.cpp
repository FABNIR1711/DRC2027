#include "controller.hpp"
namespace drc {
Frame Controller::prepare(Byte t, uint64_t now, const Measurements &m) const {
  Frame f{t, out_seq + 1, session_};
  auto p = f.p;
  if (t == Status) {
    put(p, now);
    put(p + 4, owner);
    put(p + 8, accepted);
    put(p + 12, errors);
    p[16] = state_;
    p[17] = (state_ == Active && now < deadline) | (state_ == Estop ? 2 : 0) |
            (permitted() ? 4 : 0) |
            ((!internal_fault && state_ != Boot && state_ != Fault) ? 8 : 0) | (has_seq ? 16 : 0) |
            (inputs.estop ? 32 : 0);
    p[18] = reason;
    put(p + 20, crc_errors, 2);
    put(p + 22, rejected, 2);
  } else if (t == Motion) {
    put(p, m.motion_ms);
    put(p + 4, m.valid & 0x1fff, 2);
    for (unsigned i = 0; i < 4; i++) {
      if (m.valid & (1u << i))
        put(p + 6 + 4 * i, m.angle[i]);
      if (m.valid & (16u << i))
        put(p + 22 + 2 * i, m.rpm[i], 2);
      if (m.valid & (256u << i))
        put(p + 30 + 2 * i, m.current[i], 2);
    }
    if (m.valid & 4096)
      for (int i = 0; i < 3; i++)
        put(p + 38 + 2 * i, m.velocity[i], 2);
  } else if (t == Mechanism) {
    put(p, m.mechanism_ms);
    auto v = m.mechanism_valid & 127;
    put(p + 4, v, 2);
    if (v & 1)
      p[6] = m.lift;
    p[7] = m.limits & ((v >> 1) & 3);
    if (v & 8)
      p[8] = m.arm;
    if (v & 16)
      p[9] = m.pump;
    if (v & 32)
      put(p + 10, m.pump_ma, 2);
    if (v & 64)
      put(p + 12, m.height);
  }
  return f;
}
void Controller::sent(const Frame &f, uint64_t now) {
  if (f.session != session_)
    return;
  out_seq = f.seq;
  if (f.type == Status) {
    history[cursor++ % 8] = {f.seq, now, state_, true};
    dirty = false;
  }
}
} // namespace drc
