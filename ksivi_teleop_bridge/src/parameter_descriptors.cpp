#include "ksivi_teleop_bridge/parameter_descriptors.hpp"

namespace ksivi_teleop_bridge {

ParameterDescriptorType GetMQTTHost() {
  auto parameter_descriptor = rcl_interfaces::msg::ParameterDescriptor();
  parameter_descriptor.description = R"(
- Описание:
  Адрес MQTT-брокера (hostname или IP)

Примеры:
  - localhost
  - mqtt.ksivi.ru
)";
  return parameter_descriptor;
}

ParameterDescriptorType GetMQTTPort() {
  constexpr int kLower = 1;
  constexpr int kUpper = 65535;
  constexpr int kStep = 1;

  auto parameter_descriptor = rcl_interfaces::msg::ParameterDescriptor();
  parameter_descriptor.description = R"(
- Описание:
  Порт MQTT-брокера (TCP)

Примеры:
  - 1883 — без TLS
  - 8883 — TLS
)";
  parameter_descriptor.integer_range = {rcl_interfaces::msg::IntegerRange()
                                            .set__from_value(kLower)
                                            .set__to_value(kUpper)
                                            .set__step(kStep)};
  return parameter_descriptor;
}

ParameterDescriptorType GetMQTTTopic() {
  auto parameter_descriptor = rcl_interfaces::msg::ParameterDescriptor();
  parameter_descriptor.description = R"(
- Описание:
  MQTT-топик, из которого принимаются команды управления

Пример:
  - ksivi/robot/cmd
)";
  return parameter_descriptor;
}

ParameterDescriptorType GetMQTTCaCert() {
  auto parameter_descriptor = rcl_interfaces::msg::ParameterDescriptor();
  parameter_descriptor.description = R"(
- Описание:
  Путь к CA-сертификату брокера (PEM) для проверки TLS

Пример:
  - /path/to/ca.crt
)";
  return parameter_descriptor;
}

ParameterDescriptorType GetMQTTPublicCert() {
  auto parameter_descriptor = rcl_interfaces::msg::ParameterDescriptor();
  parameter_descriptor.description = R"(
- Описание:
  Путь к клиентскому сертификату (PEM) для mTLS

Пример:
  - /path/to/client.crt
)";
  return parameter_descriptor;
}

ParameterDescriptorType GetMQTTPrivateCert() {
  auto parameter_descriptor = rcl_interfaces::msg::ParameterDescriptor();
  parameter_descriptor.description = R"(
- Описание:
  Путь к приватному ключу клиента (PEM) для mTLS

Пример:
  - /path/to/client.key
)";
  return parameter_descriptor;
}

}  // namespace ksivi_teleop_bridge
