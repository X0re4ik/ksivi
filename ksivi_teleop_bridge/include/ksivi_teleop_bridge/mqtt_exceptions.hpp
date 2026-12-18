#ifndef KSIVI_TELEOP_BRIDGE_MQTT_EXCEPTIONS_HPP_
#define KSIVI_TELEOP_BRIDGE_MQTT_EXCEPTIONS_HPP_

#include "ksivi_teleop_bridge/common.hpp"

namespace ksivi_teleop_bridge {

class MQTTClientException : public TeleopBridgeBaseException {
 public:
  explicit MQTTClientException(String msg);
};

class NotHasActiveConnectException : public MQTTClientException {
 public:
  NotHasActiveConnectException();
};

}  // namespace ksivi_teleop_bridge

#endif  // KSIVI_TELEOP_BRIDGE_MQTT_EXCEPTIONS_HPP_
