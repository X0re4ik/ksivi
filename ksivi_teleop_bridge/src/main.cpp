#include "ksivi_teleop_bridge/teleop_bridge_node.hpp"

int main(int argc, char** argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(ksivi_teleop_bridge::MakeTeleopBridgeNode());
  rclcpp::shutdown();
  return 0;
}
