#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace drc_hardware {

class SerialPort {
public:
  SerialPort();
  ~SerialPort();
  SerialPort(const SerialPort &) = delete;
  SerialPort &operator=(const SerialPort &) = delete;
  int native_handle() const { return fd_; }

  bool open(const std::string &device, int baudrate);
  void close();

  bool is_open() const;

  bool write_data(const std::vector<uint8_t> &data);
  std::vector<uint8_t> read_data();

private:
  int fd_;
};

} // namespace drc_hardware
