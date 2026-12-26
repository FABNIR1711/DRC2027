#include "c620.hpp"
#include <cassert>
using namespace drc;
static bool stopped(CanData f) {
  for (auto x : f.bytes)
    if (x)
      return false;
  return true;
}
static void activate(Controller &c) {
  Inputs in{};
  in.permit = true;
  c.tick(0, in);
  auto echo = [&](int t) {
    auto s = c.prepare(Status, t, {});
    c.sent(s, t);
    return s.seq;
  };
  Frame a{Arm, 1, c.session()};
  put(a.p, echo(0));
  put(a.p + 4, 1);
  c.accept(1, Ok, a);
  Frame f{Control, 2, c.session()};
  put(f.p, echo(2));
  put(f.p + 4, 1);
  put(f.p + 8, 60, 2);
  f.p[18] = 2;
  c.accept(3, Ok, f);
  ++f.seq;
  put(f.p, echo(4));
  put(f.p + 10, 500, 2);
  auto w = encode(f);
  Frame decoded{};
  assert(decode(w.data, w.size - 1, true, decoded) == Ok);
  c.accept(5, Ok, decoded);
  assert(c.state() == Active);
}
int main() {
  assert(C620::demand(-20000) == -16384 && C620::demand(25000) == 16384 &&
         C620::demand(10000) == 8192);
  C620Config cfg{{2, 1, 4, 3}, {1, -1, 1, -1}, {.05f, .2f, .1f, 1, 500}, 4, 80, 0, 200, 0, 10000};
  assert(!cfg.ready());
  C620 unscaled(cfg);
  CanData neg{0x201, {0x1f, 0xff, 0xff, 0x9c, 0xff, 0xce, 40, 0}};
  assert(unscaled.receive(neg, 0));
  auto &s = unscaled.feedback()[1];
  assert(s.rpm == 100 && s.current_raw == -50 && s.temperature == 40);
  Measurements m{};
  unscaled.measure(0, m);
  assert(!(m.valid & 0xf00));
  neg.bytes[0] = neg.bytes[1] = 0;
  assert(unscaled.receive(neg, 1) && s.ticks == -1);
  assert(!unscaled.receive({0x205}, 1));
  neg.bytes[0] = 32;
  assert(!unscaled.receive(neg, 2) && unscaled.failed());
  cfg.feedback_ma_per_count = 2; // synthetic test calibration only
  assert(cfg.ready());
  Controller c(1, {1000, 1000, 1000});
  activate(c);
  for (int group : {0, 4}) {
    auto mapped = cfg;
    for (auto &id : mapped.id)
      id += group;
    C620 d(mapped);
    for (auto id : mapped.id)
      assert(d.receive({uint16_t(0x200 + id), {0, 0, 0, 0, 0, 3, 30, 0}}, 5));
    assert(d.measure(5, m) && m.valid == 8191 && m.current[1] == -6);
    auto wire = c.prepare(Motion, 5, m);
    assert(s16(wire.p + 32) == -6);
    assert(stopped(d.step(5, c, false)));
    auto tx = d.step(5, c, true);
    assert(tx.id == (group ? 0x1ff : 0x200));
    for (int j = 0; j < 8; j += 4)
      assert(tx.bytes[j] == 0xe0 && tx.bytes[j + 1] == 0 && tx.bytes[j + 2] == 0x20 &&
             tx.bytes[j + 3] == 0);
    assert(!d.measure(9, m) && !m.valid && d.failed() && stopped(d.step(9, c, true)));
  }
  C620 hot(cfg);
  assert(hot.receive({0x201, {0, 0, 0, 0, 0, 0, 80, 0}}, 0) && hot.failed());
  C620 safety(cfg);
  for (int j = 1; j <= 4; j++)
    safety.receive({uint16_t(0x200 + j)}, 5);
  assert(!stopped(safety.step(5, c, true)));
  Inputs i{};
  i.estop = true;
  c.tick(6, i);
  assert(stopped(safety.step(6, c, true)));
  cfg.id[2] = cfg.id[0];
  assert(!cfg.mapping_ok());
}
