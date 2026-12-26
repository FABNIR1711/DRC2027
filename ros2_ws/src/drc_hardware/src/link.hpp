#pragma once
#include "transport.hpp"
#include <atomic>
#include <cmath>
#include <limits>
#include <mutex>
namespace drc {
struct Sample {
  Frame frame{};
  uint64_t rx{};
  int64_t stamp{};
  bool fresh(uint64_t t, uint64_t limit) const { return rx && t >= rx && t - rx < limit; }
};
struct Config {
  int limits[3]{};
  bool enabled{}, lift{}, arm{}, pump{};
  bool mechanisms() const { return lift || arm || pump; }
};
struct Input {
  uint32_t seq{};
  uint64_t expiry{};
  int64_t stamp{};
  bool update(int64_t ns, int64_t now, uint32_t number, uint16_t ttl, int64_t barrier) {
    if (ns <= barrier || ns <= stamp || ns > now || !ttl || ttl > 80 ||
        (stamp && !newer(number, seq)))
      return false;
    auto age = (now - ns + 999999) / 1000000;
    if (age >= ttl)
      return false;
    stamp = ns;
    seq = number;
    expiry = millis() + ttl - age;
    return true;
  }
};
struct Snapshot {
  Sample status, motion, mechanism;
  bool healthy{};
  int error{};
  uint32_t bad_frames{};
  int64_t angles[4]{};
};
class Link : public Endpoint {
  mutable std::mutex mutex;
  Config cfg;
  Snapshot data{};
  Input drive, mechanism;
  int16_t velocity[3]{};
  Byte lift{}, arm{}, pump{2};
  uint64_t session{}, armed_at{}, last_tx{}, progress{}, active_at{};
  int64_t barrier{}, last_clock{};
  uint32_t seq{}, peer_seq{}, owner{}, next_owner{}, ack{}, stop_seq{};
  bool seen{}, connected{}, arm_request{}, running{}, control_due{};
  unsigned synced{};
  std::atomic_bool stop{false};
  bool angle_ok[4]{};
  int64_t clock_ns() const {
    return std::chrono::duration_cast<std::chrono::nanoseconds>(
               std::chrono::system_clock::now().time_since_epoch())
        .count();
  }
  void clear_inputs() {
    drive = mechanism = {};
    barrier = clock_ns();
    lift = arm = 0;
    pump = 2;
    std::fill_n(velocity, 3, 0);
  }
  void cancel() {
    stop = true;
    owner = 0;
    running = arm_request = control_due = false;
    synced = 0;
    clear_inputs();
  }
  uint64_t remaining(uint64_t t) const {
    auto end = cfg.mechanisms() ? std::min(drive.expiry, mechanism.expiry) : drive.expiry;
    return end > t ? end - t : 0;
  }
  bool neutral() const {
    return !velocity[0] && !velocity[1] && !velocity[2] && !lift && !arm && pump == 2;
  }
  bool healthy(uint64_t t) const {
    return connected && data.status.fresh(t, 60) && (!running || t - progress < 60);
  }
  void motion(const Frame &f, uint64_t t, int64_t ns) {
    for (int j = 0; j < 4; j++) {
      int32_t a = get(f.p + 6 + 4 * j);
      bool valid = f.p[4] & (1 << j);
      if (!angle_ok[j])
        data.angles[j] = a;
      else if (data.motion.rx && !data.motion.fresh(t, 60)) {
        data.angles[j] = a;
        valid = false;
      } else
        data.angles[j] += int32_t(uint32_t(a) - uint32_t(data.angles[j]));
      angle_ok[j] = valid;
    }
    data.motion = {f, t, ns};
    for (int j = 0; j < 4; j++)
      if (!angle_ok[j])
        data.motion.frame.p[4] &= ~(1 << j);
  }

public:
  explicit Link(Config config) : cfg(config) {}
  Snapshot snapshot() {
    std::lock_guard lock(mutex);
    data.healthy = healthy(millis());
    return data;
  }
  bool urgent() const override { return stop.load(); }
  void connection(bool up, int error) override {
    std::lock_guard lock(mutex);
    connected = up;
    data.error = error;
    cancel();
    data.status.rx = data.motion.rx = data.mechanism.rx = 0;
    std::fill_n(angle_ok, 4, false);
  }
  void request_stop() {
    std::lock_guard lock(mutex);
    cancel();
  }
  bool request_arm() {
    std::lock_guard lock(mutex);
    auto t = millis();
    auto p = data.status.frame.p;
    if (!cfg.enabled || !healthy(t) || stop || owner || arm_request || synced < 3 ||
        p[16] != Disarmed || (p[17] & 14) != 12 || !neutral() || remaining(t) < 40 ||
        next_owner == UINT32_MAX)
      return false;
    arm_request = true;
    return true;
  }
  void input(bool drive_source, int64_t ns, uint32_t n, uint16_t ttl, const double *v) {
    std::lock_guard lock(mutex);
    auto now = clock_ns();
    if (!cfg.enabled || !connected || stop || (!drive_source && !cfg.mechanisms()))
      return;
    auto &src = drive_source ? drive : mechanism;
    if (!src.update(ns, now, n, ttl, barrier)) {
      if (owner || arm_request)
        cancel();
      return;
    }
    if (drive_source) {
      for (int j = 0; j < 3; j++) {
        auto x = v[j] * 1000;
        if (!std::isfinite(x) || std::abs(x) > cfg.limits[j] + 0.0001) {
          cancel();
          return;
        }
        velocity[j] = int16_t(std::round(x));
      }
    } else {
      if (v[0] > 2 || v[1] > 2 || v[2] > 2 || (!cfg.lift && v[0]) || (!cfg.arm && v[1]) ||
          (!cfg.pump && v[2] != 2)) {
        cancel();
        return;
      }
      lift = v[0];
      arm = v[1];
      pump = v[2];
    }
  }
  void receive(Reject e, const Frame &f) override {
    std::lock_guard lock(mutex);
    uint64_t t = millis();
    auto ns = clock_ns();
    if (e != Ok) {
      ++data.bad_frames;
      synced = 0;
      return;
    }
    if (!f.session) {
      if (f.type == Status) {
        if (owner || arm_request)
          cancel();
        data.status = {f, t, ns};
        data.motion.rx = data.mechanism.rx = 0;
        synced = 0;
      }
      return;
    }
    if (f.session < session)
      return;
    if (f.session != session) {
      if (f.type != Status)
        return;
      if (owner || arm_request)
        cancel();
      if ((f.session >> 32) != (session >> 32))
        std::fill_n(angle_ok, 4, false);
      running = false;
      clear_inputs();
      seq = 0;
      synced = 0;
      seen = false;
      session = f.session;
      data.motion.rx = data.mechanism.rx = 0;
    }
    if (seen && !newer(f.seq, peer_seq)) {
      ++data.bad_frames;
      synced = 0;
      return;
    }
    if (seen && f.seq - peer_seq != 1) {
      ++data.bad_frames;
      synced = 0;
    }
    seen = true;
    peer_seq = f.seq;
    if (f.type == Motion) {
      motion(f, t, ns);
      return;
    }
    if (f.type == Mechanism) {
      data.mechanism = {f, t, ns};
      return;
    }
    if (!data.status.fresh(t, 60)) {
      synced = 0;
      if (owner || arm_request)
        cancel();
    }
    data.status = {f, t, ns};
    auto p = f.p;
    if (stop)
      return;
    if (!owner) {
      synced = p[16] == Disarmed ? std::min(synced + 1, 3u) : 0;
      return;
    }
    if (get(p + 4) != owner || !(p[17] & 16) || (p[17] & 14) != 12 ||
        (p[16] != Armed && p[16] != Active) || (running && p[16] != Active)) {
      cancel();
      return;
    }
    uint32_t accepted = get(p + 8);
    if (newer(accepted, seq)) {
      cancel();
      return;
    }
    if (accepted != ack && ack && !newer(accepted, ack)) {
      cancel();
      return;
    }
    if (accepted != ack) {
      ack = accepted;
      progress = t;
    }
    if (p[16] == Active) {
      if (!(p[17] & 1) || (!running && !last_tx)) {
        cancel();
        return;
      }
      if (!running) {
        running = true;
        active_at = t;
        clear_inputs();
      }
    }
    control_due = true;
  }
  bool transmit(Frame &f) override {
    std::lock_guard lock(mutex);
    auto t = millis();
    auto clock = clock_ns();
    if (last_clock && clock < last_clock)
      cancel();
    last_clock = clock;
    if (owner && (!healthy(t) || (!running && t - armed_at >= 100) ||
                  (running &&
                   ((t - active_at >= 60 && !data.motion.fresh(t, 60)) ||
                    (cfg.mechanisms() && t - active_at >= 150 && !data.mechanism.fresh(t, 150))))))
      cancel();
    if (arm_request) {
      if (!healthy(t) || (data.status.frame.p[17] & 14) != 12 || !neutral() || synced < 3 ||
          remaining(t) < 40)
        cancel();
      else {
        arm_request = false;
        owner = ++next_owner;
        armed_at = progress = t;
        ack = 0;
        last_tx = 0;
        f = {Arm, ++seq, session};
        put(f.p, data.status.frame.seq);
        put(f.p + 4, owner);
        clear_inputs();
        return true;
      }
    }
    if (stop.exchange(false)) {
      f = {Stop, ++stop_seq, 0};
      return true;
    }
    if (!owner || !control_due || t - last_tx < 20)
      return false;
    if (!drive.stamp || (cfg.mechanisms() && !mechanism.stamp)) {
      if (t - (running ? active_at : armed_at) < 40)
        return false;
    }
    auto ttl = std::min<uint64_t>(60, remaining(t));
    if (ttl < 40 || (!running && !neutral())) {
      cancel();
      stop = false;
      f = {Stop, ++stop_seq, 0};
      return true;
    }
    control_due = false;
    last_tx = t;
    f = {Control, ++seq, session};
    put(f.p, data.status.frame.seq);
    put(f.p + 4, owner);
    put(f.p + 8, ttl, 2);
    for (int j = 0; j < 3; j++)
      put(f.p + 10 + 2 * j, velocity[j], 2);
    f.p[16] = lift;
    f.p[17] = arm;
    f.p[18] = pump;
    return true;
  }
};
} // namespace drc
