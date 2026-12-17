#include "ksivi_mecanum_control/watchdog.hpp"

namespace ksivi_mecanum_control {

bool IsCommandStale(const rclcpp::Time& last_command_time,
                    const rclcpp::Time& now, double cmd_timeout) {
  auto period = now - last_command_time;
  return period.seconds() > cmd_timeout;
}
}  // namespace ksivi_mecanum_control