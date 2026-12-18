#ifndef KSIVI_TELEOP_BRIDGE_TELEOP_BRIDGE_NODE_HPP_
#define KSIVI_TELEOP_BRIDGE_TELEOP_BRIDGE_NODE_HPP_

#include <geometry_msgs/msg/twist.hpp>
#include <memory>
#include <rclcpp/rclcpp.hpp>
#include <string>
#include <string_view>

#include "ksivi_teleop_bridge/mqtt_client.hpp"

namespace ksivi_teleop_bridge {

class TeleopBridgeNode : public rclcpp::Node {
 public:
  TeleopBridgeNode();

 private:
  void HandleMqttMessage(std::string_view payload);

  // Сюда MQTT-клиент будет публиковать команды, принятые от оператора.
  rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr cmd_vel_publisher_;

  std::string mqtt_ca_cert_;
  std::string mqtt_public_cert_;
  std::string mqtt_private_cert_;

  MQTTClientPtr mqtt_client_ptr_;
};

using TeleopBridgeNodePtr = std::shared_ptr<TeleopBridgeNode>;
TeleopBridgeNodePtr MakeTeleopBridgeNode();

}  // namespace ksivi_teleop_bridge

#endif  // KSIVI_TELEOP_BRIDGE_TELEOP_BRIDGE_NODE_HPP_
