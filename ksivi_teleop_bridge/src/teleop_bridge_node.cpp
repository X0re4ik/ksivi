#include "ksivi_teleop_bridge/teleop_bridge_node.hpp"

#include <memory>

namespace ksivi_teleop_bridge {

namespace {

constexpr int kDefaultQoS = 10;
constexpr int kDefaultMqttPort = 1883;

}  // namespace

TeleopBridgeNode::TeleopBridgeNode()
    : rclcpp::Node("teleop_bridge"),
      cmd_vel_publisher_(this->create_publisher<geometry_msgs::msg::Twist>(
          "/cmd_vel", kDefaultQoS)) {
  // Параметры подключения к MQTT-брокеру (используются в MQTT-клиенте).
  this->declare_parameter("mqtt_host", "localhost");
  this->declare_parameter("mqtt_port", kDefaultMqttPort);
  this->declare_parameter("mqtt_topic", "ksivi/robot/cmd");

  RCLCPP_INFO(
      this->get_logger(),
      "teleop_bridge skeleton started: MQTT client not implemented yet");
}

TeleopBridgeNodePtr MakeTeleopBridgeNode() {
  return std::make_shared<TeleopBridgeNode>();
}

}  // namespace ksivi_teleop_bridge
