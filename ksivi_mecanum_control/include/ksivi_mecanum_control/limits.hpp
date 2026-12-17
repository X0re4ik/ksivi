#ifndef KSIVI_MECANUM_CONTROL_LIMITS_HPP_
#define KSIVI_MECANUM_CONTROL_LIMITS_HPP_

#include "ksivi_mecanum_control/mecanum_inverse_kinematics.hpp"

namespace ksivi_mecanum_control {

ChassisVelocity ClampInput(const ChassisVelocity& chassis_velocity,
                           double max_linear, double max_rot);

WheelVelocities ClampWheelSpeed(const WheelVelocities& wheel_velocities,
                                double max_wheel_speed);

}  // namespace ksivi_mecanum_control

#endif  // KSIVI_MECANUM_CONTROL_LIMITS_HPP_
