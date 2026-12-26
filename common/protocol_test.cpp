#include "protocol.hpp"
#include <cassert>
#include <fstream>
#include <sstream>
#include <vector>
using namespace drc;
std::vector<Byte> hexline(std::ifstream &in) {
  std::string l;
  std::getline(in, l);
  std::istringstream s(l);
  unsigned x;
  std::vector<Byte> v;
  while (s >> std::hex >> x)
    v.push_back(x);
  return v;
}
int main(int argc, char **argv) {
  assert(argc == 2);
  std::ifstream in(argv[1]);
  std::string line;
  int cases = 0;
  assert(crc((const Byte *)"123456789", 9) == 0x29b1);
  while (std::getline(in, line))
    if (line == "```text") {
      auto raw = hexline(in), wire = hexline(in);
      assert(raw.size() >= 19 && wire.size() == raw.size() + 2);
      auto valid = [&](const std::vector<Byte> &b) {
        auto w = cobs(b.data(), b.size());
        Frame f;
        return decode(w.data, w.size - 1, raw[3] < 128, f);
      };
      assert(valid(raw) == Ok);
      cases++;
      for (size_t split = 0; split <= wire.size(); split++) {
        Parser parser;
        int count = 0;
        auto cb = [&](Reject e, Frame f) {
          assert(e == Ok);
          auto w = encode(f);
          assert(w.size == wire.size() && std::equal(wire.begin(), wire.end(), w.data));
          count++;
        };
        parser.feed(wire.data(), split, 0, raw[3] < 128, cb);
        parser.feed(wire.data() + split, wire.size() - split, 1, raw[3] < 128, cb);
        parser.feed(wire.data(), wire.size(), 2, raw[3] < 128, cb);
        assert(count == 2);
      }
      for (size_t i = 0; i < raw.size() * 8; i++) {
        auto bad = raw;
        bad[i / 8] ^= 1 << (i % 8);
        assert(valid(bad) != Ok);
      }
      for (int i : {0, 2, 3, 16}) {
        auto bad = raw;
        bad[i] ^= 0x40;
        put(bad.data() + bad.size() - 2, crc(bad.data(), bad.size() - 2), 2);
        assert(valid(bad) == Format);
      }
    }
  assert(cases == 6);
  Byte a[max_raw]{}, b[max_raw]{};
  for (int x = 0; x < 256; x++) {
    for (size_t i = 0; i < sizeof a; i++)
      a[i] = Byte(i + x);
    auto w = cobs(a, sizeof a);
    assert(w.size == 117 && uncobs(w.data, 116, b) == 115 && std::equal(a, a + 115, b));
  }
  assert(!cobs(a, 116).size);
  assert(newer(0, UINT32_MAX) && !newer(1, 1) && !newer(1, 2) && !newer(0x80000000, 0));
  Parser p;
  Byte junk[118];
  std::fill_n(junk, 118, 1);
  int errors = 0;
  auto bad = [&](Reject r, Frame) {
    assert(r == Format);
    ++errors;
  };
  p.feed(junk, 118, 0, true, bad);
  junk[0] = 0;
  p.feed(junk, 2, 1, true, bad);
  assert(p.expire(16) && errors == 1);
}
