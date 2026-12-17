# ksivi_teleop_bridge

Мост удалённого управления: внешние команды (JSON через MQTT) → ROS-топик
`/cmd_vel`.

## Архитектура

```
[телефон / MQTT-клиент] --publish JSON--> [MQTT-брокер (готовый, в облаке)]
                                                     │ subscribe
[робот: teleop_bridge (этот пакет)] <────────────────┘
        │ publish geometry_msgs/Twist
        ▼
   /cmd_vel ──▶ ksivi_mecanum_control ──▶ /motor_speeds
```

- Брокер — готовый сервис (например, HiveMQ Cloud / EMQX Serverless) или
  собственный `mosquitto` на VPS. Своего relay не пишем.
- `teleop_bridge` — ROS 2 узел на роботе: MQTT-клиент принимает JSON-команды
  и публикует `geometry_msgs/Twist` в `/cmd_vel`.
- Безопасность при обрыве связи обеспечивает watchdog в `ksivi_mecanum_control`:
  нет команд дольше `cmd_timeout` → колёса в нули.

## Статус

Каркас: узел `teleop_bridge`, паблишер `/cmd_vel` и параметры подключения
(`mqtt_host`, `mqtt_port`, `mqtt_topic`). MQTT-клиент ещё не реализован.

## Сборка и запуск

```bash
source /opt/ros/humble/setup.bash
colcon build --packages-select ksivi_teleop_bridge
source install/setup.bash
ros2 run ksivi_teleop_bridge teleop_bridge --ros-args \
  --params-file ksivi_teleop_bridge/config/teleop_bridge.yaml
```

## Следующие шаги

1. `sudo apt install libmosquitto-dev mosquitto-clients` и раскомментировать
   блок `PkgConfig`/`MOSQUITTO` в `CMakeLists.txt`.
2. Класс MQTT-клиента (`include/ksivi_teleop_bridge/mqtt_client.hpp` +
   `src/mqtt_client.cpp`): подключение, TLS, подписка на `mqtt_topic`,
   колбэк сообщения.
3. Парсер JSON (`{"type":"cmd_vel","vx":..,"vy":..,"wz":..}`) → `Twist`,
   чистая функция в core + юнит-тесты.
4. Публикация в `/cmd_vel`; проверить связку с `ksivi_mecanum_control`
   и watchdog'ом.
