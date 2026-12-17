# TODO

## Код
- [ ] `cmd_timeout` сделать ROS-параметром, default 0.5 с по ТЗ (сейчас константа 5 с; тип `cmd_timeout_` поменять на `std::chrono::duration<double>` или `milliseconds`, добавить дескриптор).
- [ ] `test/test_watchdog.cpp`: свежая / устаревшая / ровно на границе (строго `>`).
- [ ] 2 юнит-теста кинематики: `StrafeLeft`, `ZeroCommand`.
- [ ] Safe-stop (M5): нули при Ctrl+C, `SignalHandlerOptions::None`, код выхода 0.
- [ ] Интеграционные тесты узла (`launch_testing`).

## Сделано
- [x] M1–M4: узел, `/cmd_vel` → таймер 20 Гц → `/motor_speeds`, кинематика, лимиты.
- [x] Watchdog: `IsCommandStale`, `last_command_time_`, нули по молчанию `cmd_timeout`.
