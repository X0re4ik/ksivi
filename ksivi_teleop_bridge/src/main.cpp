#include <mosquitto.h>

#include "ksivi_teleop_bridge/teleop_bridge_node.hpp"

int main(int argc, char** argv) {
  mosquitto_lib_init();
  rclcpp::init(argc, argv);
  rclcpp::spin(ksivi_teleop_bridge::MakeTeleopBridgeNode());
  rclcpp::shutdown();
  mosquitto_lib_cleanup();
  return 0;
}
