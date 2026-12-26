#pragma once
#include "drc_hardware/serial_port.hpp"
#include "protocol.hpp"
#include <chrono>
#include <string>
namespace drc {
inline uint64_t millis() {
  using namespace std::chrono;
  return duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count();
}
class Endpoint {
public:
  virtual ~Endpoint() = default;
  virtual void connection(bool up, int error) = 0;
  virtual void receive(Reject, const Frame &) = 0;
  virtual bool transmit(Frame &) = 0;
  virtual bool urgent() const = 0;
};
// Owned exclusively by the bridge I/O worker. step() never waits for reconnect.
class Transport {
  drc_hardware::SerialPort port;
  std::string device;
  Parser parser;
  Wire pending{};
  size_t offset{};
  uint64_t started{}, retry{}, backoff = 500;
  bool stopping{};
  void lost(Endpoint &, int);

public:
  explicit Transport(std::string path) : device(std::move(path)) {}
  void step(Endpoint &);
  void shutdown();
};
} // namespace drc
