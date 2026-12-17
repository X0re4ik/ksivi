#include "ksivi_mecanum_control/mecanum_controller_node.hpp"

#include <chrono>
#include <memory>
#include <vector>

#include "ksivi_mecanum_control/limits.hpp"
#include "ksivi_mecanum_control/mecanum_inverse_kinematics.hpp"
#include "ksivi_mecanum_control/parameter_descriptors.hpp"
#include "ksivi_mecanum_control/watchdog.hpp"

namespace ksivi_mecanum_control {

constexpr int kDefaultQoS = 10;
constexpr std::chrono::milliseconds kMotorSpeedPeriod{50};
constexpr double kDefaultWheelRadius = 0.05;
constexpr double kDefaultWheelTrack = 0.25;
constexpr double kDefaultWheelBase = 0.25;

constexpr double kDefaultMaxLinear = 0.5;
constexpr double kDefaultMaxRot = 2.0;
constexpr double kDefaultMaxWheelSpeed = 15.0;

constexpr int kMaxPeriodWithoutUpdate = 5;

MecanumControllerNode::MecanumControllerNode()
    : rclcpp::Node("mecanum_controller"),
      cmd_vel_subscription_(
          this->create_subscription<geometry_msgs::msg::Twist>(
              "/cmd_vel", kDefaultQoS,
              [this](geometry_msgs::msg::Twist msg) {
                CmdVelSubscriptionCallback(msg);
              })),
      motor_speed_publisher_(
          this->create_publisher<std_msgs::msg::Float32MultiArray>(
              "/motor_speeds", kDefaultQoS)),
      motor_speed_timer_(this->create_wall_timer(
          kMotorSpeedPeriod,
          [this] { SendToMotorSpeedPublisher(last_velocity_); })),
      max_linear_(kDefaultMaxLinear),
      max_rot_(kDefaultMaxRot),
      max_wheel_speed_(kDefaultMaxWheelSpeed),
      cmd_timeout_(std::chrono::seconds(kMaxPeriodWithoutUpdate)) {
  this->declare_parameter("wheel_radius", kDefaultWheelRadius,
                          GetDescriptorWheelRadius());
  this->declare_parameter("wheel_track", kDefaultWheelTrack,
                          GetDescriptorWheelTrack());
  this->declare_parameter("wheel_base", kDefaultWheelBase,
                          GetDescriptorWheelBase());

  this->declare_parameter("max_linear", kDefaultMaxLinear,
                          GetDescriptorMaxLinear());
  this->declare_parameter("max_rot", kDefaultMaxRot, GetDescriptorMaxRot());
  this->declare_parameter("max_wheel_speed", kDefaultMaxWheelSpeed,
                          GetDescriptorMaxWheelSpeed());

  auto wheel_radius = this->get_parameter("wheel_radius").as_double();
  auto wheel_track = this->get_parameter("wheel_track").as_double();
  auto wheel_base = this->get_parameter("wheel_base").as_double();

  max_linear_ = this->get_parameter("max_linear").as_double();
  max_rot_ = this->get_parameter("max_rot").as_double();
  max_wheel_speed_ = this->get_parameter("max_wheel_speed").as_double();

  mecanum_inverse_kinematics_ =
      MakeMecanumInverseKinematics(wheel_radius, wheel_track, wheel_base);

  last_velocity_ = ChassisVelocity{.vx = 0, .vy = 0, .wz = 0};
  last_command_time_ = this->now();
}

void MecanumControllerNode::SendToMotorSpeedPublisher(
    const ChassisVelocity& vel) {
  constexpr int kThrottle = 5000;

  auto local_vel = vel;
  auto update_period = static_cast<double>(cmd_timeout_.count());

  // Проверка, если данные по скорости не обновляются более update_period секунд
  // - остановиться
  if (IsCommandStale(last_command_time_, this->now(), update_period)) {
    RCLCPP_WARN_THROTTLE(
        this->get_logger(), *this->get_clock(), kThrottle,
        "Speed data has not been updated for the last %f seconds",
        update_period);
    local_vel = ChassisVelocity{.vx = 0, .vy = 0, .wz = 0};
  }

  auto velocities_with_clamp = ClampInput(local_vel, max_linear_, max_rot_);
  auto wheel_velocities = mecanum_inverse_kinematics_->ComputeWheelVelocities(
      velocities_with_clamp);

  auto wheel_velocities_with_clamp =
      ClampWheelSpeed(wheel_velocities, max_wheel_speed_);

  // Send Array float values with speed wheels to /motor_speeds
  // Порядок колёс в Float32MultiArray: [FL, FR, BL, BR]
  std_msgs::msg::Float32MultiArray float_array_msg;
  std::vector<float> data = {
      static_cast<float>(wheel_velocities_with_clamp.front_left),
      static_cast<float>(wheel_velocities_with_clamp.front_right),
      static_cast<float>(wheel_velocities_with_clamp.back_left),
      static_cast<float>(wheel_velocities_with_clamp.back_right)};

  RCLCPP_INFO_THROTTLE(
      this->get_logger(), *this->get_clock(), kThrottle,
      "front_left=%f;front_right=%f;back_left=%f;back_right=%f", data[0],
      data[1], data[2], data[3]);

  float_array_msg.set__data(data);
  motor_speed_publisher_->publish(float_array_msg);
}

void MecanumControllerNode::CmdVelSubscriptionCallback(
    geometry_msgs::msg::Twist msg) {
  last_velocity_ = ChassisVelocity{
      .vx = msg.linear.x, .vy = msg.linear.y, .wz = msg.angular.z};
  last_command_time_ = this->now();
}

MecanumControllerNodePtr MakeMecanumControllerNode() {
  return std::make_shared<MecanumControllerNode>();
}

}  // namespace ksivi_mecanum_control