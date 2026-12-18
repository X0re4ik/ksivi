#ifndef KSIVI_TELEOP_BRIDGE_PARAMETER_DESCRIPTORS_HPP_
#define KSIVI_TELEOP_BRIDGE_PARAMETER_DESCRIPTORS_HPP_

#include <rcl_interfaces/msg/parameter_descriptor.hpp>

namespace ksivi_teleop_bridge {

using ParameterDescriptorType = rcl_interfaces::msg::ParameterDescriptor;

ParameterDescriptorType GetMQTTHost();
ParameterDescriptorType GetMQTTPort();
ParameterDescriptorType GetMQTTTopic();

ParameterDescriptorType GetMQTTCaCert();
ParameterDescriptorType GetMQTTPublicCert();
ParameterDescriptorType GetMQTTPrivateCert();

}  // namespace ksivi_teleop_bridge

#endif  // KSIVI_TELEOP_BRIDGE_PARAMETER_DESCRIPTORS_HPP_
