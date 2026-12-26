#include "drive.hpp"
#include <cassert>
using namespace drc;
int main() {
  Geometry g{.05f, .2f, .1f, 2, 200};
  Wheels w;
  assert(!inverse({}, {1, 0, 0}, w));
  assert(inverse(g, {0, 1, 0}, w) && w[0] < 0 && w[1] > 0 && w[2] > 0 && w[3] < 0);
  assert(inverse(g, {0, 0, 1}, w) && w[0] < 0 && w[1] > 0 && w[2] < 0 && w[3] > 0);
  assert(!inverse(g, {10, 0, 0}, w) && w == Wheels{});
  Twist v{.5f, -.2f, 1.2f}, back;
  assert(inverse(g, v, w) && forward(g, w, back));
  for (int i = 0; i < 3; i++)
    assert(std::abs(v[i] - back[i]) < 1e-5f);
  Inhibited off;
  Controller c(1);
  assert(!output(c, g, off));
}
