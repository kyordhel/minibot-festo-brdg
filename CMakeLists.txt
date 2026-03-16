cmake_minimum_required(VERSION 3.5)
project(festo_brdg)

# Default to C++14
if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 14)
endif()

# if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
#   add_compile_options(-Wall -Wextra -Wpedantic)
# endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(nav_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)

add_executable(festo_brdg
  src/main.cpp
  src/driver.cpp
  src/hal.cpp
  src/reply.cpp
  src/request.cpp
  src/session.cpp
  src/server.cpp
  src/tcp_message.cpp
)


ament_target_dependencies(festo_brdg
  rclcpp
  std_msgs
  nav_msgs
  geometry_msgs
  sensor_msgs
)


target_include_directories(festo_brdg PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)

install(TARGETS
  festo_brdg
  DESTINATION lib/${PROJECT_NAME})

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()
