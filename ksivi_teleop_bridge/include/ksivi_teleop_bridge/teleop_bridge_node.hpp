#ifndef KSIVI_TELEOP_BRIDGE_TELEOP_BRIDGE_NODE_HPP_
#define KSIVI_TELEOP_BRIDGE_TELEOP_BRIDGE_NODE_HPP_

#include <geometry_msgs/msg/twist.hpp>
#include <memory>
#include <rclcpp/rclcpp.hpp>

namespace ksivi_teleop_bridge {

class TeleopBridgeNode : public rclcpp::Node {
 public:
  TeleopBridgeNode();

 private:
  // Сюда MQTT-клиент будет публиковать команды, принятые от оператора.
  rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr cmd_vel_publisher_;
};

using TeleopBridgeNodePtr = std::shared_ptr<TeleopBridgeNode>;
TeleopBridgeNodePtr MakeTeleopBridgeNode();

}  // namespace ksivi_teleop_bridge

#endif  // KSIVI_TELEOP_BRIDGE_TELEOP_BRIDGE_NODE_HPP_
