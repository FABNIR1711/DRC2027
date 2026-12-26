#include "controller.hpp"
#include <cassert>
using namespace drc;
int main() {
  for (int test = 0; test < 6; ++test) {
    Controller c(3, {500, 500, 1000, true, true, true, 10});
    Inputs i{};
    i.permit = i.limits_valid = true;
    c.tick(0, i);
    auto status = [&](uint64_t t) {
      auto f = c.prepare(Status, t, {});
      c.sent(f, t);
      return f.seq;
    };
    Frame a{Arm, UINT32_MAX, c.session()};
    put(a.p, status(0));
    put(a.p + 4, 42);
    c.accept(1, Ok, a);
    Frame f{Control, 0, c.session()};
    put(f.p, status(2));
    put(f.p + 4, 42);
    put(f.p + 8, 60, 2);
    f.p[18] = 2;
    f.p[16] = 1;
    c.accept(3, Ok, f);
    assert(c.state() == Armed);
    f.p[16] = 0;
    c.accept(4, Ok, f);
    assert(c.state() == Active);
    f.seq = 1;
    put(f.p, status(5));
    f.p[16] = 1;
    if (test == 0)
      put(f.p + 10, 501, 2);
    c.accept(6, Ok, f);
    if (test == 0) {
      assert(c.state() == Fault && c.command().neutral());
      continue;
    }
    assert(c.command().lift == 1);
    switch (test) {
    case 1:
      i.upper = true;
      c.tick(7, i);
      assert(c.command().lift == 0);
      break;
    case 2:
      c.tick(16, i);
      assert(c.state() == Fault);
      break;
    case 3:
      i.uart_fault = true;
      c.tick(7, i);
      assert(c.state() == LinkLost);
      break;
    case 4:
      c.accept(7, Ok, {Stop, 1, 0});
      assert(c.state() == Disarmed && c.session() != a.session);
      break;
    case 5:
      i.permit = false;
      c.tick(7, i);
      assert(c.state() == Disarmed);
      break;
    }
    assert(c.command().neutral());
  }
}
