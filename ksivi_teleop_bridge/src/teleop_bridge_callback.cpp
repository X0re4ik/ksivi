#include <iostream>
#include <nlohmann/json.hpp>
#include <string>
#include <string_view>

#include "ksivi_teleop_bridge/teleop_bridge_node.hpp"

namespace ksivi_teleop_bridge {

// Контракт сообщения cmd_vel (полностью см. docs/protocol.schema.json).
//
// Пример сообщения:
// {
//   "type": "cmd_vel",
//   "vx": 0.3,
//   "vy": 0.0,
//   "wz": 0.5,
//   "seq": 42,
//   "ts": 1734540000000
// }
//
// Поля:
//   type — обязательно, строка; тип сообщения, для команды движения "cmd_vel".
//   vx   — обязательно, число, м/с; скорость вперёд(+)/назад(-), диапазон
//          [-0.5, 0.5] (робот дополнительно клампит по max_linear).
//   vy   — обязательно, число, м/с; скорость влево(+)/вправо(-) (страйф),
//          диапазон [-0.5, 0.5] (кламп по max_linear).
//   wz   — обязательно, число, рад/с; поворот против часовой(+)/по часовой(-),
//          диапазон [-2.0, 2.0] (кламп по max_rot).
//   seq  — необязательно, целое >= 0; номер пакета (0, 1, 2, ...), помогает
//          замечать потери и дубли; роботом пока не используется.
//   ts   — необязательно, целое >= 0; метка времени отправки, Unix-мс
//          (Date.now() в JS); для оценки задержки, роботом пока не
//          используется.
//
// Смысл примера: «едем вперёд 0.3 м/с и одновременно поворачиваем влево
// 0.5 рад/с, боком не движемся; это пакет №42».
//
// Правила: слать 10–20 Гц, пока робот должен ехать; остановка — нулевая
// команда (vx=vy=wz=0); если поток команд замолчал, watchdog робота через
// cmd_timeout переводит колёса в нули.
//
// Пока это простой парсер: если обязательного поля нет или тип неверный —
// пишем ошибку в std::cerr и команду не публикуем.
void TeleopBridgeNode::HandleMqttMessage(std::string_view payload) {
  nlohmann::json message;
  try {
    message = nlohmann::json::parse(payload);
  } catch (const nlohmann::json::parse_error& error) {
    std::cerr << "MQTT: JSON parse error: " << error.what() << '\n';
    return;
  }

  if (!message.is_object()) {
    std::cerr << "MQTT: message must be a JSON object\n";
    return;
  }

  if (!message.contains("type")) {
    std::cerr << "MQTT: missing required field 'type'\n";
    return;
  }
  if (!message["type"].is_string()) {
    std::cerr << "MQTT: field 'type' must be a string\n";
    return;
  }

  const auto message_type = message["type"].get<std::string>();
  if (message_type != "cmd_vel") {
    std::cerr << "MQTT: unsupported message type: " << message_type << '\n';
    return;
  }

  auto read_double = [&message](const char* field, double& value) -> bool {
    if (!message.contains(field)) {
      std::cerr << "MQTT: missing required field '" << field << "'\n";
      return false;
    }
    if (!message[field].is_number()) {
      std::cerr << "MQTT: field '" << field << "' must be a number\n";
      return false;
    }
    value = message[field].get<double>();
    return true;
  };

  geometry_msgs::msg::Twist twist;
  if (!read_double("vx", twist.linear.x) ||
      !read_double("vy", twist.linear.y) ||
      !read_double("wz", twist.angular.z)) {
    return;
  }

  cmd_vel_publisher_->publish(twist);
}

}  // namespace ksivi_teleop_bridge
