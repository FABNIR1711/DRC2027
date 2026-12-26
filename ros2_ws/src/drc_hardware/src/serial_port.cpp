#include "drc_hardware/serial_port.hpp"
#include <cerrno>
#include <chrono>
#include <fcntl.h>
#include <poll.h>
#include <sys/file.h>
#include <termios.h>
#include <unistd.h>
namespace drc_hardware {
SerialPort::SerialPort() : fd_(-1) {}
SerialPort::~SerialPort() { close(); }
bool SerialPort::open(const std::string &device, int baudrate) {
  close();
  speed_t speed;
  switch (baudrate) {
  case 9600:
    speed = B9600;
    break;
  case 57600:
    speed = B57600;
    break;
  case 115200:
    speed = B115200;
    break;
  case 230400:
    speed = B230400;
    break;
  default:
    errno = EINVAL;
    return false;
  }
  fd_ = ::open(device.c_str(), O_RDWR | O_NOCTTY | O_NONBLOCK | O_CLOEXEC);
  if (fd_ < 0)
    return false;
  auto fail = [this] {
    int e = errno;
    close();
    errno = e;
    return false;
  };
  termios tty{};
  if (flock(fd_, LOCK_EX | LOCK_NB) || tcgetattr(fd_, &tty))
    return fail();
  cfmakeraw(&tty);
  tty.c_cflag &= ~(CSIZE | PARENB | CSTOPB | CRTSCTS);
  tty.c_cflag |= CS8 | CLOCAL | CREAD;
  tty.c_iflag &= ~(IXON | IXOFF | IXANY);
  tty.c_cc[VMIN] = 0;
  tty.c_cc[VTIME] = 0;
  if (cfsetispeed(&tty, speed) || cfsetospeed(&tty, speed) || tcsetattr(fd_, TCSANOW, &tty) ||
      tcflush(fd_, TCIOFLUSH))
    return fail();
  return true;
}
void SerialPort::close() {
  if (fd_ >= 0)
    ::close(fd_);
  fd_ = -1;
}
bool SerialPort::is_open() const { return fd_ >= 0; }
bool SerialPort::write_data(const std::vector<uint8_t> &v) {
  auto until = std::chrono::steady_clock::now() + std::chrono::milliseconds(15);
  for (size_t pos = 0; pos < v.size();) {
    if (std::chrono::steady_clock::now() >= until) {
      errno = ETIMEDOUT;
      return false;
    }
    auto n = ::write(fd_, v.data() + pos, v.size() - pos);
    if (n > 0)
      pos += n;
    else if (n < 0 && errno == EINTR)
      continue;
    else if (n < 0 && errno == EAGAIN) {
      pollfd p{fd_, POLLOUT, 0};
      ::poll(&p, 1, 1);
    } else
      return false;
  }
  return true;
}
std::vector<uint8_t> SerialPort::read_data() {
  std::vector<uint8_t> b(1024);
  auto n = ::read(fd_, b.data(), b.size());
  if (n < 0 && errno != EAGAIN && errno != EINTR) {
    close();
    return {};
  }
  b.resize(n > 0 ? n : 0);
  return b;
}
} // namespace drc_hardware
