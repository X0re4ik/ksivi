#ifndef KSIVI_MECANUM_CONTROL_WATCHDOG_HPP_
#define KSIVI_MECANUM_CONTROL_WATCHDOG_HPP_

#include <rclcpp/time.hpp>

namespace ksivi_mecanum_control {

// Возвращает true, если с момента последней команды прошло больше
// cmd_timeout секунд. На границе (ровно cmd_timeout) команда ещё свежая.
bool IsCommandStale(const rclcpp::Time& last_command_time,
                    const rclcpp::Time& now, double cmd_timeout);

}  // namespace ksivi_mecanum_control

#endif  // KSIVI_MECANUM_CONTROL_WATCHDOG_HPP_
