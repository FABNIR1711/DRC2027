#pragma once
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
namespace drc {
using Byte = uint8_t;
enum Type : Byte { Stop = 1, Arm = 2, Control = 3, Status = 129, Motion = 130, Mechanism = 131 };
enum State : Byte { Boot, Disarmed, Armed, Active, LinkLost, Fault, Estop };
enum Reject : Byte { Ok, Crc, Format, Identity, Order, Stale, Value, Interlock };
constexpr size_t max_payload = 96, max_raw = 115, max_wire = 117;
inline int length(Byte t) {
  switch (t) {
  case Stop:
    return 0;
  case Arm:
    return 8;
  case Control:
    return 20;
  case Status:
    return 24;
  case Motion:
    return 44;
  case Mechanism:
    return 16;
  default:
    return -1;
  }
}
inline uint64_t get(const Byte *p, unsigned n = 4) {
  uint64_t v = 0;
  while (n)
    v = (v << 8) | p[--n];
  return v;
}
inline void put(Byte *p, uint64_t v, unsigned n = 4) {
  while (n--) {
    *p++ = Byte(v);
    v >>= 8;
  }
}
inline int16_t s16(const Byte *p) { return static_cast<int16_t>(get(p, 2)); }
inline bool newer(uint32_t a, uint32_t b) { return a != b && a - b < 0x80000000u; }
struct Frame {
  Byte type{};
  uint32_t seq{};
  uint64_t session{};
  Byte p[max_payload]{};
};
struct Wire {
  Byte data[max_wire]{};
  size_t size{};
};
inline uint16_t crc(const Byte *p, size_t n) {
  uint16_t c = 0xffff;
  while (n--) {
    c ^= uint16_t(*p++) << 8;
    for (int j = 0; j < 8; j++)
      c = (c << 1) ^ ((c & 0x8000) ? 0x1021 : 0);
  }
  return c;
}
inline Wire cobs(const Byte *p, size_t n) {
  Wire w{};
  if (n > max_raw)
    return w;
  size_t k = 0;
  w.size = 1;
  for (size_t i = 0; i < n; i++) {
    if (p[i])
      w.data[w.size++] = p[i];
    else {
      w.data[k] = Byte(w.size - k);
      k = w.size++;
    }
  }
  w.data[k] = Byte(w.size - k);
  w.data[w.size++] = 0;
  return w;
}
inline size_t uncobs(const Byte *p, size_t n, Byte (&b)[max_raw]) {
  if (n > max_wire - 1)
    return 0;
  size_t i = 0, j = 0;
  while (i < n) {
    Byte code = p[i++];
    if (!code || i + code - 1 > n)
      return 0;
    for (int x = 1; x < code; x++) {
      if (!p[i])
        return 0;
      b[j++] = p[i++];
    }
    if (i < n)
      b[j++] = 0;
  }
  return j;
}
inline Wire encode(const Frame &f) {
  int n = length(f.type);
  if (n < 0)
    return {};
  Byte b[max_raw] = {0x44, 0x52, 1, f.type};
  put(b + 4, f.seq);
  put(b + 8, f.session, 8);
  b[16] = Byte(n);
  std::copy_n(f.p, n, b + 17);
  put(b + 17 + n, crc(b, 17 + n), 2);
  return cobs(b, 19 + n);
}
// CONTROL semantic violations must reach the safety machine to latch FAULT.
inline Reject decode(const Byte *p, size_t size, bool to_mcu, Frame &f) {
  Byte b[max_raw];
  size_t n = uncobs(p, size, b);
  if (n < 19 || n != 19u + b[16] || b[0] != 0x44 || b[1] != 0x52)
    return Format;
  if (crc(b, n - 2) != get(b + n - 2, 2))
    return Crc;
  Byte t = b[3];
  if (b[2] != 1 || length(t) != b[16] || ((t < 128) != to_mcu))
    return Format;
  auto session = get(b + 8, 8);
  auto a = b + 17;
  if ((t == Stop && session) || (!session && t != Stop && t != Status))
    return Identity;
  if (t == Status && (a[16] > 6 || a[17] & 0xc0 || a[18] > 7 || a[19] || get(a + 12) > 0x3fff ||
                      (!session && a[16] != Boot && a[16] != Fault && a[16] != Estop)))
    return Format;
  if (t == Motion && get(a + 4, 2) > 0x1fff)
    return Format;
  if (t == Mechanism && (get(a + 4, 2) > 127 || a[6] > 4 || a[7] > 3 || a[8] > 3 || a[9] > 2))
    return Format;
  f = {t, uint32_t(get(b + 4)), session};
  std::copy_n(a, b[16], f.p);
  return Ok;
}
class Parser {
  Byte bytes[max_wire - 1]{};
  size_t count{};
  uint64_t start{};
  bool discard{};

public:
  bool expire(uint64_t now) {
    if (count && now - start >= 15) {
      reset(true);
      return true;
    }
    return false;
  }
  void reset(bool lost = false) {
    count = 0;
    discard = lost;
  }
  template <class F> void feed(const Byte *p, size_t n, uint64_t now, bool to_mcu, F emit) {
    if (expire(now))
      emit(Format, Frame{});
    for (size_t i = 0; i < n; i++) {
      if (!p[i]) {
        if (count) {
          Frame f{};
          auto r = decode(bytes, count, to_mcu, f);
          emit(r, f);
        }
        reset();
      } else if (!discard) {
        if (count == sizeof bytes) {
          reset(true);
          emit(Format, Frame{});
          continue;
        }
        if (!count)
          start = now;
        bytes[count++] = p[i];
      }
    }
  }
};
} // namespace drc
