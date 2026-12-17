#ifndef KSIVI_MECANUM_CONTROL_MECANUM_CONTROLLER_NODE_HPP_
#define KSIVI_MECANUM_CONTROL_MECANUM_CONTROLLER_NODE_HPP_

#include <chrono>
#include <geometry_msgs/msg/twist.hpp>
#include <memory>
#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/float32_multi_array.hpp>

#include "ksivi_mecanum_control/mecanum_inverse_kinematics.hpp"

namespace ksivi_mecanum_control {

class MecanumControllerNode : public rclcpp::Node {
 public:
  MecanumControllerNode();

 private:
  void CmdVelSubscriptionCallback(geometry_msgs::msg::Twist);
  void SendToMotorSpeedPublisher(const ChassisVelocity& vel);

  rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr
      cmd_vel_subscription_;
  rclcpp::Publisher<std_msgs::msg::Float32MultiArray>::SharedPtr
      motor_speed_publisher_;

  rclcpp::TimerBase::SharedPtr motor_speed_timer_;
  MecanumInverseKinematicsPtr mecanum_inverse_kinematics_;
  ChassisVelocity last_velocity_;

  double max_linear_;
  double max_rot_;
  double max_wheel_speed_;

  // Временная точка последнего обновления переменной last_velocity_ (watchdog)
  rclcpp::Time last_command_time_;

  // Максимальный период без обновления last_velocity_ в секундах
  std::chrono::seconds cmd_timeout_;
};

using MecanumControllerNodePtr = std::shared_ptr<MecanumControllerNode>;
MecanumControllerNodePtr MakeMecanumControllerNode();

}  // namespace ksivi_mecanum_control

#endif  // KSIVI_MECANUM_CONTROL_MECANUM_CONTROLLER_NODE_HPP_
