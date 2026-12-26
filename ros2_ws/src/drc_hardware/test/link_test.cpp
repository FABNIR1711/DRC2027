#include "link.hpp"
#include <cassert>
using namespace drc;
int main() {
  Input src;
  assert(!src.update(0, 1, 1, 80, 0));
  assert(!src.update(90000000, 170000000, 1, 80, 0));
  assert(!src.update(100, 90, 1, 80, 0));
  assert(src.update(100, 100, 1, 80, 0));
  assert(!src.update(200, 200, 1, 80, 0));
  assert(!src.update(300, 300, 2, 81, 0));
  Link link({});
  link.connection(true, 0);
  Frame out{};
  assert(link.transmit(out) && out.type == Stop);
  Frame s{Status, 1, 5};
  s.p[16] = Disarmed;
  s.p[17] = 12;
  for (int i = 0; i < 3; i++) {
    link.receive(Ok, s);
    s.seq++;
  }
  assert(!link.request_arm());
  s.session = 4;
  s.p[16] = Active;
  link.receive(Ok, s);
  assert(link.snapshot().status.frame.session == 5);
  Frame m{Motion, 4, 5};
  m.p[4] = 1;
  put(m.p + 6, 0x7fffffffu);
  link.receive(Ok, m);
  m.seq++;
  put(m.p + 6, 0x80000000u);
  link.receive(Ok, m);
  assert(link.snapshot().angles[0] == 2147483648LL);
  link.connection(false, 5);
  assert(!link.snapshot().healthy);
}
