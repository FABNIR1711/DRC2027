#include <memory>
#include <chrono>

#include "rclcpp/rclcpp.hpp"
#include "drc_hardware/serial_port.hpp"

using namespace std::chrono_literals;

class SerialTestNode : public rclcpp::Node
{
public:
    SerialTestNode()
    : Node("serial_test_node")
    {
        port_ = std::make_unique<drc_hardware::SerialPort>();

        const std::string device =
            this->declare_parameter<std::string>(
                "device", "/dev/ttyACM0");

        const int baudrate =
            this->declare_parameter<int>("baudrate", 115200);

        if (port_->open(device, baudrate)) {
            RCLCPP_INFO(
                this->get_logger(),
                "Serial connected: %s", device.c_str());
        } else {
            RCLCPP_ERROR(
                this->get_logger(),
                "Failed to open serial port: %s", device.c_str());
        }

        timer_ = this->create_wall_timer(
            1000ms,
            std::bind(&SerialTestNode::timer_callback, this));
    }

private:
    void timer_callback()
    {
        if (!port_->is_open()) {
            return;
        }

        auto data = port_->read_data();

        if (!data.empty()) {
            RCLCPP_INFO(
                this->get_logger(),
                "Received %zu bytes", data.size());
        }
    }

    std::unique_ptr<drc_hardware::SerialPort> port_;
    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char ** argv)
{
    rclcpp::init(argc, argv);

    rclcpp::spin(std::make_shared<SerialTestNode>());

    rclcpp::shutdown();

    return 0;
}
