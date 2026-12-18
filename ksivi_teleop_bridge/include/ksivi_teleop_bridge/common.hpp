#ifndef KSIVI_TELEOP_BRIDGE_COMMON_HPP_
#define KSIVI_TELEOP_BRIDGE_COMMON_HPP_

#include <exception>
#include <string>
#include <utility>

#define KSIVI_NODISCARD [[nodiscard]]
#define KSIVI_DISCARD
#define KSIVI_NOEXCEPT noexcept
#define KSIVI_EXCEPT
#define KSIVI_MAYBE_UNUSED [[maybe_unused]]
#define KSIVI_DEFAULT_WHAT_METHOD const char* what() const noexcept override

namespace ksivi_teleop_bridge {

constexpr auto kProjectName = "ksivi_teleop_bridge";
constexpr auto kProjectVersion = "0.1.0";

using String = std::string;

/**
 * @brief Базовый класс ошибки пакета ksivi_teleop_bridge
 */
class TeleopBridgeBaseException : public std::exception {
 public:
  explicit TeleopBridgeBaseException(String msg) : msg_(std::move(msg)) {}

  KSIVI_DEFAULT_WHAT_METHOD { return msg_.c_str(); }

 private:
  String msg_;
};

}  // namespace ksivi_teleop_bridge

#endif  // KSIVI_TELEOP_BRIDGE_COMMON_HPP_
