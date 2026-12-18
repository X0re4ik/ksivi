#ifndef KSIVI_TELEOP_BRIDGE_MQTT_CLIENT_HPP_
#define KSIVI_TELEOP_BRIDGE_MQTT_CLIENT_HPP_

#include <cstddef>
#include <functional>
#include <memory>
#include <mutex>
#include <string>
#include <string_view>

#include "ksivi_teleop_bridge/common.hpp"
#include "ksivi_teleop_bridge/mqtt_exceptions.hpp"

struct mosquitto;
struct mosquitto_message;

namespace ksivi_teleop_bridge {

using MessageCallback = std::function<void(std::string_view)>;

struct LocalClientInfo {
  std::string client_id;
  std::string topic;
  mutable std::mutex mtx_;

  // ОС для обработки ошибок
  std::string error_msg_;
  int error_code_ = -1;

  // Пользовательский обработчик входящих сообщений (задаётся до Run()).
  MessageCallback on_message;
};

struct MQTTConnectInfo {
  std::string host;
  std::size_t port;
  std::string cafile;
  std::string certfile;
  std::string keyfile;
  std::string topic;
  std::size_t keepalive = 60;
};

struct ConnectionStatus {
  enum class Status { Ok = 100, Error = 200 };
  Status status;

  std::string error_msg;
  int code;
};

struct MosquittoDeleter {
  void operator()(mosquitto* ptr) const;
};

class MQTTClient final {
 public:
  MQTTClient(std::string client_id, MQTTConnectInfo mqtt_connection_info);
  ~MQTTClient();

  MQTTClient(const MQTTClient&) = delete;
  MQTTClient& operator=(const MQTTClient&) = delete;

  MQTTClient(MQTTClient&&) = delete;
  MQTTClient& operator=(MQTTClient&&) = delete;

  void Connect();
  void Run();
  void Stop();

  // Задать обработчик входящих сообщений. Вызывать до Run().
  void SetMessageCallback(MessageCallback callback);

  ConnectionStatus GetStatus() const;

 private:
  static void OnConnect(mosquitto* mosq, void* obj, int return_code);
  static void OnMessage(mosquitto* mosq, void* obj,
                        const mosquitto_message* msg);

  std::unique_ptr<mosquitto, MosquittoDeleter> mqtt_ptr_;
  mutable MQTTConnectInfo mqtt_connection_info_;
  std::string client_id_;
  LocalClientInfo local_client_info_;
  bool is_connect_ = false;
};

using MQTTClientPtr = std::unique_ptr<MQTTClient>;
MQTTClientPtr GetMQTTClient(std::string client_id,
                            MQTTConnectInfo mqtt_connection_info);

}  // namespace ksivi_teleop_bridge

#endif  // KSIVI_TELEOP_BRIDGE_MQTT_CLIENT_HPP_
