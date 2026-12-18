#include "ksivi_teleop_bridge/mqtt_client.hpp"

#include <mosquitto.h>
#include <mqtt_protocol.h>

#include <iostream>
#include <string>
#include <string_view>
#include <utility>

namespace ksivi_teleop_bridge {

void MosquittoDeleter::operator()(mosquitto* ptr) const {
  if (ptr != nullptr) {
    mosquitto_destroy(ptr);
  }
}

MQTTClient::MQTTClient(std::string client_id,
                       MQTTConnectInfo mqtt_connection_info)
    : mqtt_ptr_(nullptr),
      mqtt_connection_info_(std::move(mqtt_connection_info)),
      client_id_(std::move(client_id)),
      local_client_info_(LocalClientInfo{
          client_id_, mqtt_connection_info_.topic, {}, "", -1}) {}

MQTTClient::~MQTTClient() { Stop(); }

void MQTTClient::Connect() {
  mqtt_ptr_ = std::unique_ptr<mosquitto, MosquittoDeleter>(
      mosquitto_new(client_id_.c_str(), true, &local_client_info_));
  if (!mqtt_ptr_) {
    throw MQTTClientException("mosquitto_new failed");
  }

  // Включаем MQTT 5.0 для поддержки message-expiry-interval
  int protocol_status = mosquitto_int_option(
      mqtt_ptr_.get(), MOSQ_OPT_PROTOCOL_VERSION, MQTT_PROTOCOL_V5);
  if (protocol_status != MOSQ_ERR_SUCCESS) {
    throw MQTTClientException(std::string(mosquitto_strerror(protocol_status)));
  }

  // Настраиваем mTLS (вызывается строго до mosquitto_connect)
  int tls_set_status = mosquitto_tls_set(
      mqtt_ptr_.get(),
      mqtt_connection_info_.cafile.c_str(),  // CA-сертификат брокера
      nullptr,
      mqtt_connection_info_.certfile.c_str(),  // сертификат клиента
      mqtt_connection_info_.keyfile.c_str(),  // приватный ключ клиента
      nullptr);

  if (tls_set_status != MOSQ_ERR_SUCCESS) {
    throw MQTTClientException(std::string(mosquitto_strerror(tls_set_status)));
  }

  // Callback-и на соединение
  mosquitto_connect_callback_set(mqtt_ptr_.get(), &MQTTClient::OnConnect);
  mosquitto_message_callback_set(mqtt_ptr_.get(), &MQTTClient::OnMessage);

  auto connection_status =
      mosquitto_connect(mqtt_ptr_.get(), mqtt_connection_info_.host.c_str(),
                        static_cast<int>(mqtt_connection_info_.port),
                        static_cast<int>(mqtt_connection_info_.keepalive));

  if (connection_status != MOSQ_ERR_SUCCESS) {
    throw MQTTClientException(
        std::string(mosquitto_strerror(connection_status)));
  }

  is_connect_ = true;
}

void MQTTClient::Run() {
  if (!is_connect_) {
    throw NotHasActiveConnectException();
  }
  int loop_status = mosquitto_loop_start(mqtt_ptr_.get());
  if (loop_status != MOSQ_ERR_SUCCESS) {
    throw MQTTClientException(std::string(mosquitto_strerror(loop_status)));
  }
}

ConnectionStatus MQTTClient::GetStatus() const {
  std::lock_guard lock(local_client_info_.mtx_);
  return ConnectionStatus{
      local_client_info_.error_code_ == -1 ? (ConnectionStatus::Status::Ok)
                                           : (ConnectionStatus::Status::Error),
      local_client_info_.error_msg_, local_client_info_.error_code_};
}

void MQTTClient::Stop() {
  if (!is_connect_) {
    return;
  }
  is_connect_ = false;
  mosquitto_disconnect(mqtt_ptr_.get());
  mosquitto_loop_stop(mqtt_ptr_.get(), false);
}

void MQTTClient::OnConnect(mosquitto* mosq, void* obj, int return_code) {
  if (obj == nullptr) {
    return;
  }

  auto* client_info_obj = static_cast<LocalClientInfo*>(obj);

  if (return_code != 0) {
    std::lock_guard lock(client_info_obj->mtx_);
    client_info_obj->error_msg_ = mosquitto_connack_string(return_code);
    client_info_obj->error_code_ = return_code;
    return;
  }

  auto topic = client_info_obj->topic;

  int sub_rc = mosquitto_subscribe(mosq, nullptr, topic.c_str(), 1);

  if (sub_rc != MOSQ_ERR_SUCCESS) {
    std::lock_guard lock(client_info_obj->mtx_);
    client_info_obj->error_msg_ = mosquitto_strerror(sub_rc);
    client_info_obj->error_code_ = sub_rc;
  }
}

void MQTTClient::SetMessageCallback(MessageCallback callback) {
  local_client_info_.on_message = std::move(callback);
}

void MQTTClient::OnMessage(mosquitto* /*mosq*/, void* obj,
                           const mosquitto_message* msg) {
  if (obj == nullptr || msg == nullptr) {
    return;
  }

  auto* client_info_obj = static_cast<LocalClientInfo*>(obj);
  if (!client_info_obj->on_message) {
    return;
  }

  std::string_view payload;
  if (msg->payload != nullptr && msg->payloadlen > 0) {
    payload = std::string_view(static_cast<const char*>(msg->payload),
                               static_cast<std::size_t>(msg->payloadlen));
  }
  client_info_obj->on_message(payload);
}

MQTTClientPtr GetMQTTClient(std::string client_id,
                            MQTTConnectInfo mqtt_connection_info) {
  return std::make_unique<MQTTClient>(std::move(client_id),
                                      std::move(mqtt_connection_info));
}

}  // namespace ksivi_teleop_bridge
