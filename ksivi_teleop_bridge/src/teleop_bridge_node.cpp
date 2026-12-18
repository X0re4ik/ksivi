#include "ksivi_teleop_bridge/teleop_bridge_node.hpp"

#include <filesystem>
#include <memory>
#include <string>
#include <system_error>

#include "ksivi_teleop_bridge/mqtt_client.hpp"
#include "ksivi_teleop_bridge/parameter_descriptors.hpp"

namespace ksivi_teleop_bridge {

namespace {

constexpr int kDefaultQoS = 10;
constexpr int kDefaultMqttPort = 1883;

bool IsRegularFile(const std::string& path) {
  if (path.empty()) {
    return false;
  }
  std::error_code error_code;
  return std::filesystem::is_regular_file(path, error_code);
}

void LogCertificateStatus(const rclcpp::Logger& logger,
                          const std::string& parameter_name,
                          const std::string& path,
                          const char* certificate_name) {
  if (IsRegularFile(path)) {
    RCLCPP_INFO(logger, "%s найден: %s (параметр %s)", certificate_name,
                path.c_str(), parameter_name.c_str());
  } else {
    RCLCPP_ERROR(logger, "%s не найден: %s (параметр %s)", certificate_name,
                 path.c_str(), parameter_name.c_str());
  }
}

}  // namespace

TeleopBridgeNode::TeleopBridgeNode()
    : rclcpp::Node("teleop_bridge"),
      cmd_vel_publisher_(this->create_publisher<geometry_msgs::msg::Twist>(
          "/cmd_vel", kDefaultQoS)) {
  // Параметры подключения к MQTT-брокеру (используются в MQTT-клиенте).
  this->declare_parameter("mqtt_host", "localhost", GetMQTTHost());
  this->declare_parameter("mqtt_port", kDefaultMqttPort, GetMQTTPort());
  this->declare_parameter("mqtt_topic", "ksivi/robot/cmd", GetMQTTTopic());

  // Пути к сертификатам для mTLS и проверка их наличия.
  mqtt_ca_cert_ = this->declare_parameter("mqtt_ca_cert", "", GetMQTTCaCert());
  mqtt_public_cert_ =
      this->declare_parameter("mqtt_public_cert", "", GetMQTTPublicCert());
  mqtt_private_cert_ =
      this->declare_parameter("mqtt_private_cert", "", GetMQTTPrivateCert());

  LogCertificateStatus(this->get_logger(), "mqtt_ca_cert", mqtt_ca_cert_,
                       "CA-сертификат (цепочка)");
  LogCertificateStatus(this->get_logger(), "mqtt_public_cert",
                       mqtt_public_cert_, "Публичный сертификат клиента");
  LogCertificateStatus(this->get_logger(), "mqtt_private_cert",
                       mqtt_private_cert_, "Приватный ключ клиента");

  RCLCPP_INFO(
      this->get_logger(),
      "teleop_bridge skeleton started: MQTT client not implemented yet");

  auto mqqt_connect_info = MQTTConnectInfo{
      this->get_parameter("mqtt_host").as_string(),
      static_cast<std::size_t>(this->get_parameter("mqtt_port").as_int()),
      mqtt_ca_cert_,
      mqtt_public_cert_,
      mqtt_private_cert_,
      this->get_parameter("mqtt_topic").as_string()};

  mqtt_client_ptr_ = GetMQTTClient("test", std::move(mqqt_connect_info));
  mqtt_client_ptr_->SetMessageCallback(
      [this](std::string_view payload) { HandleMqttMessage(payload); });
  mqtt_client_ptr_->Connect();
  RCLCPP_INFO(this->get_logger(), "Connect to MQTT success");
  mqtt_client_ptr_->Run();
  RCLCPP_INFO(this->get_logger(), "Listen topic thread success");
}

TeleopBridgeNodePtr MakeTeleopBridgeNode() {
  return std::make_shared<TeleopBridgeNode>();
}

}  // namespace ksivi_teleop_bridge
