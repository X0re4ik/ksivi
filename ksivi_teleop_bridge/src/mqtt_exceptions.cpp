#include "ksivi_teleop_bridge/mqtt_exceptions.hpp"

#include <utility>

namespace ksivi_teleop_bridge {

MQTTClientException::MQTTClientException(String msg)
    : TeleopBridgeBaseException(std::move(msg)) {}

NotHasActiveConnectException::NotHasActiveConnectException()
    : MQTTClientException(
          "No active connection. Call `Connect` to establish a connection.") {}

}  // namespace ksivi_teleop_bridge
