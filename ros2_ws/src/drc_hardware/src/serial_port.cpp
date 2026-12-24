#include "drc_hardware/serial_port.hpp"

#include <fcntl.h>
#include <unistd.h>
#include <termios.h>
#include <cerrno>

namespace drc_hardware
{

SerialPort::SerialPort()
: fd_(-1)
{
}

SerialPort::~SerialPort()
{
    close();
}

bool SerialPort::open(const std::string & device, int baudrate)
{
    fd_ = ::open(device.c_str(), O_RDWR | O_NOCTTY | O_NONBLOCK);

    if (fd_ < 0) {
        return false;
    }

    termios tty{};

    if (tcgetattr(fd_, &tty) != 0) {
        close();
        return false;
    }

    speed_t speed = B115200;

    if (baudrate == 9600) speed = B9600;
    else if (baudrate == 57600) speed = B57600;
    else if (baudrate == 115200) speed = B115200;
    else if (baudrate == 230400) speed = B230400;

    cfsetispeed(&tty, speed);
    cfsetospeed(&tty, speed);

    tty.c_cflag &= ~PARENB;
    tty.c_cflag &= ~CSTOPB;
    tty.c_cflag &= ~CSIZE;
    tty.c_cflag |= CS8;
    tty.c_cflag |= CLOCAL | CREAD;

    tty.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);
    tty.c_iflag &= ~(IXON | IXOFF | IXANY);
    tty.c_oflag &= ~OPOST;

    tty.c_cc[VMIN] = 0;
    tty.c_cc[VTIME] = 0;

    if (tcsetattr(fd_, TCSANOW, &tty) != 0) {
        close();
        return false;
    }

    return true;
}

void SerialPort::close()
{
    if (fd_ >= 0) {
        ::close(fd_);
        fd_ = -1;
    }
}

bool SerialPort::is_open() const
{
    return fd_ >= 0;
}

bool SerialPort::write_data(const std::vector<uint8_t> & data)
{
    if (fd_ < 0) return false;

    const auto written = ::write(fd_, data.data(), data.size());

    return written == static_cast<ssize_t>(data.size());
}

std::vector<uint8_t> SerialPort::read_data()
{
    std::vector<uint8_t> buffer(256);

    if (fd_ < 0) return {};

    const auto received = ::read(fd_, buffer.data(), buffer.size());

    if (received <= 0) return {};

    buffer.resize(static_cast<size_t>(received));

    return buffer;
}

}
