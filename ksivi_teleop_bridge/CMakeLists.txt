cmake_minimum_required(VERSION 3.8)
set(CMAKE_CXX_COMPILER clang++)

project(ksivi_teleop_bridge)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -gdwarf-4")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(rcl_interfaces REQUIRED)

find_package(PkgConfig REQUIRED)
pkg_check_modules(MOSQUITTO REQUIRED IMPORTED_TARGET libmosquitto)

set(
  KSIVI_TELEOP_BRIDGE_CORE_SOURCE
  src/teleop_bridge_node.cpp
  src/teleop_bridge_callback.cpp
  src/parameter_descriptors.cpp
  src/mqtt_client.cpp
  src/mqtt_exceptions.cpp
)


message(STATUS "[INFO] Load external dependence with FetchContent")
include(FetchContent)
fetchcontent_declare(json URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz)
fetchcontent_makeavailable(json)
message(DEBUG "json_POPULATED=${json_POPULATED}")
message(STATUS "[INFO] json 🟢")

add_library(
  ${PROJECT_NAME}_core
  STATIC
  ${KSIVI_TELEOP_BRIDGE_CORE_SOURCE}
)

target_include_directories(
  ${PROJECT_NAME}_core
  PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)

ament_target_dependencies(
  ${PROJECT_NAME}_core
  rclcpp
  geometry_msgs
  rcl_interfaces
)

target_link_libraries(
  ${PROJECT_NAME}_core
  PkgConfig::MOSQUITTO
  nlohmann_json::nlohmann_json
)

add_executable(
  teleop_bridge
  src/main.cpp
)

target_link_libraries(
  teleop_bridge
  ${PROJECT_NAME}_core
)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  set(ament_cmake_copyright_FOUND TRUE)
  set(ament_cmake_cpplint_FOUND TRUE)
  # uncrustify требует ROS-стиль и конфликтует с Google-стилем (.clang-format)
  set(ament_cmake_uncrustify_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

install(
  TARGETS teleop_bridge
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()
