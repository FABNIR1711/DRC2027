#pragma once

#include <string>
#include <vector>
#include <cstdint>

namespace drc_hardware
{

class SerialPort
{
public:
    SerialPort();
    ~SerialPort();

    bool open(const std::string & device, int baudrate);
    void close();

    bool is_open() const;

    bool write_data(const std::vector<uint8_t> & data);
    std::vector<uint8_t> read_data();

private:
    int fd_;
};

}
