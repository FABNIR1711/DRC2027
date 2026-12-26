#include "c620.hpp"
#include <cerrno>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <poll.h>
#include <unistd.h>
namespace {
using namespace drc;
uint64_t now() {
  using namespace std::chrono;
  static auto start = steady_clock::now();
  return duration_cast<milliseconds>(steady_clock::now() - start).count();
}
} // namespace
int main(int argc, char **argv) {
  if (argc != 2)
    return 2;
  int fd = std::atoi(argv[1]);
  Parser parser;
  Scheduler schedule;
  Controller mcu(1, {1000, 1000, 1500, true, true, true, 500});
  Inputs in{};
  in.permit = in.limits_valid = true;
  Measurements m{};
  m.valid = 8191;
  m.mechanism_valid = 127;
  // Synthetic dimensions, calibration and gains, not a vehicle configuration.
  Geometry g{.05f, .2f, .15f, 10, 500};
  C620 motors({{1, 2, 3, 4}, {1, -1, 1, -1}, g, 5, 90, 1, 5, 0, 10000});
  uint64_t sim_ms = 0;
  std::array<int, 4> rpm{};
  double counts[4]{};
  CanData tx{};
  State previous = Boot;
  while (true) {
    pollfd p{fd, POLLIN, 0};
    poll(&p, 1, 1);
    if (p.revents & POLLIN) {
      Byte buf[512];
      auto n = read(fd, buf, sizeof buf);
      if (n <= 0)
        return 0;
      parser.feed(buf, n, now(), true, [&](Reject e, const Frame &f) { mcu.accept(now(), e, f); });
    }
    auto t = now();
    mcu.tick(t, in);
    if (mcu.state() != previous) {
      previous = mcu.state();
      fprintf(stderr, "mock state=%u\n", unsigned(previous));
    }
    auto v = mcu.command();
    m.motion_ms = m.mechanism_ms = t;
    // Virtual 1 ms CAN bus. A nonzero current command permits the
    // ideal wheel to reach its requested speed on the next simulation tick.
    Wheels wheels{};
    if (!inverse(g, {v.vx * .001f, v.vy * .001f, v.wz * .001f}, wheels))
      return 3;
    ++sim_ms;
    for (int j = 0; j < 4; j++) {
      counts[j] += rpm[j] * 8192. / 60000.;
      auto angle = uint16_t(std::lround(counts[j])) & 8191;
      auto speed = uint16_t(rpm[j]);
      CanData rx{uint16_t(0x201 + j),
                 {Byte(angle >> 8), Byte(angle), Byte(speed >> 8), Byte(speed), tx.bytes[2 * j],
                  tx.bytes[2 * j + 1], 30, 0}};
      if (!motors.receive(rx, sim_ms))
        return 5;
    }
    if (!motors.measure(sim_ms, m))
      return 6;
    m.motion_ms = t;
    tx = motors.step(sim_ms, mcu, in.permit);
    if (tx.id != 0x200 || motors.failed())
      return 7;
    for (int j = 0; j < 4; j++) {
      int desired = std::lround(wheels[j] * 9.5492966f) * (j % 2 ? -1 : 1);
      int raw = int16_t(uint16_t(tx.bytes[2 * j]) << 8 | tx.bytes[2 * j + 1]);
      if (!desired)
        rpm[j] = 0;
      else if (raw * (desired - rpm[j]) > 0)
        rpm[j] = desired;
    }
    m.lift = v.lift;
    m.arm = v.arm;
    m.pump = v.pump == 1;
    if (auto type = schedule.next(t, mcu)) {
      auto f = mcu.prepare(type, t, m);
      auto w = encode(f);
      if (write(fd, w.data, w.size) != ssize_t(w.size))
        return 4;
      mcu.sent(f, t);
      schedule.sent(type, t);
    }
  }
}
