#include "transport.hpp"
#include <cerrno>
#include <poll.h>
#include <termios.h>
#include <thread>
#include <unistd.h>
namespace drc {
void Transport::lost(Endpoint &app, int e) {
  port.close();
  pending = {};
  offset = 0;
  parser.reset();
  retry = millis() + backoff;
  backoff = std::min<uint64_t>(5000, backoff * 2);
  app.connection(false, e);
}
void Transport::step(Endpoint &app) {
  if (!port.is_open()) {
    if (millis() < retry) {
      std::this_thread::sleep_for(std::chrono::milliseconds(2));
      return;
    }
    if (!port.open(device, 230400)) {
      lost(app, errno);
      return;
    }
    backoff = 500;
    app.connection(true, 0);
  }
  int fd = port.native_handle();
  pollfd p{fd, short(POLLIN | (pending.size ? POLLOUT : 0)), 0};
  if (poll(&p, 1, 1) < 0) {
    if (errno != EINTR)
      lost(app, errno);
    return;
  }
  if (p.revents & (POLLERR | POLLHUP | POLLNVAL)) {
    lost(app, EIO);
    return;
  }
  if (parser.expire(millis()))
    app.receive(Format, {});
  if (p.revents & POLLIN) {
    Byte b[1024];
    auto n = ::read(fd, b, sizeof b);
    if (n < 0 && errno != EAGAIN && errno != EINTR) {
      lost(app, errno);
      return;
    }
    if (n > 0)
      parser.feed(b, n, millis(), false, [&](Reject e, const Frame &f) { app.receive(e, f); });
  }
  if (pending.size && millis() - started >= 15) {
    shutdown();
    lost(app, ETIMEDOUT);
    return;
  }
  if (pending.size && !stopping && app.urgent()) {
    if (offset) {
      pending.data[0] = 0;
      pending.size = 1;
    } else
      pending = {};
    offset = 0;
    stopping = true;
  }
  if (!pending.size) {
    Frame f;
    if (!app.transmit(f))
      return;
    pending = encode(f);
    started = millis();
    stopping = f.type == Stop;
  }
  auto n = ::write(fd, pending.data + offset, pending.size - offset);
  if (n < 0) {
    if (errno != EINTR && errno != EAGAIN)
      lost(app, errno);
    return;
  }
  offset += n;
  if (offset == pending.size) {
    pending = {};
    offset = 0;
  }
}
void Transport::shutdown() {
  if (!port.is_open())
    return;
  tcflush(port.native_handle(), TCOFLUSH);
  auto stop = encode({Stop, 1, 0});
  std::vector<Byte> bytes{0};
  bytes.insert(bytes.end(), stop.data, stop.data + stop.size);
  port.write_data(bytes);
  port.close();
}
} // namespace drc
