#include "ksivi_mecanum_control/limits.hpp"

#include <algorithm>

namespace ksivi_mecanum_control {

ChassisVelocity ClampInput(const ChassisVelocity& chassis_velocity,
                           double max_linear, double max_rot) {
  ChassisVelocity result_chassis_velocity;
  result_chassis_velocity.vx =
      std::clamp(chassis_velocity.vx, -max_linear, max_linear);
  result_chassis_velocity.vy =
      std::clamp(chassis_velocity.vy, -max_linear, max_linear);
  result_chassis_velocity.wz =
      std::clamp(chassis_velocity.wz, -max_rot, max_rot);

  return result_chassis_velocity;
}

WheelVelocities ClampWheelSpeed(const WheelVelocities& wheel_velocities,
                                double max_wheel_speed) {
  WheelVelocities result_wheel_velocities;
  result_wheel_velocities.back_left =
      std::clamp(wheel_velocities.back_left, -max_wheel_speed, max_wheel_speed);
  result_wheel_velocities.front_left = std::clamp(
      wheel_velocities.front_left, -max_wheel_speed, max_wheel_speed);
  result_wheel_velocities.back_right = std::clamp(
      wheel_velocities.back_right, -max_wheel_speed, max_wheel_speed);
  result_wheel_velocities.front_right = std::clamp(
      wheel_velocities.front_right, -max_wheel_speed, max_wheel_speed);

  return result_wheel_velocities;
}

}  // namespace ksivi_mecanum_control