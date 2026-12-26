#include "transport.hpp"
#include <cassert>
#include <poll.h>
#include <pty.h>
#include <unistd.h>
using namespace drc;
struct Peer : Endpoint {
  int ups{}, downs{}, received{};
  bool send{};
  void connection(bool up, int) override {
    if (up)
      ups++;
    else
      downs++;
    send = up;
  }
  void receive(Reject e, const Frame &f) override {
    assert(e == Ok && f.type == Motion && f.p[6] == 13);
    received++;
  }
  bool transmit(Frame &f) override {
    if (!send)
      return false;
    send = false;
    f = {Stop, 1, 0};
    return true;
  }
  bool urgent() const override { return false; }
};
int main() {
  char dir[] = "/tmp/drc-XXXXXX";
  assert(mkdtemp(dir));
  std::string path = std::string(dir) + "/uart";
  Transport t(path);
  Peer app;
  for (int k = 1; k <= 2; k++) {
    int m, s;
    char name[128];
    assert(!openpty(&m, &s, name, nullptr, nullptr));
    close(s);
    assert(!symlink(name, path.c_str()));
    auto end = millis() + 2000;
    while (app.ups < k && millis() < end)
      t.step(app);
    assert(app.ups == k);
    pollfd p{m, POLLIN, 0};
    assert(poll(&p, 1, 100) > 0);
    Byte b[128];
    assert(read(m, b, sizeof b) == 21);
    drc_hardware::SerialPort other;
    assert(!other.open(path, 230400));
    Frame f{Motion, 1, 1};
    f.p[6] = 13;
    auto w = encode(f);
    assert(write(m, w.data, w.size) == ssize_t(w.size));
    for (int i = 0; i < 10 && app.received < k; i++)
      t.step(app);
    assert(app.received == k);
    close(m);
    unlink(path.c_str());
    t.step(app);
    assert(app.downs == k);
  }
  rmdir(dir);
}
