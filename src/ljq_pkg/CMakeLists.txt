cmake_minimum_required(VERSION 3.8)
project(ljq_pkg)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclcpp_action REQUIRED)
find_package(std_msgs REQUIRED)
find_package(action_msgs REQUIRED)
find_package(builtin_interfaces REQUIRED)
find_package(rosidl_default_generators REQUIRED)

# ============================================================
# 生成消息、服务、动作接口
# ============================================================
rosidl_generate_interfaces(${PROJECT_NAME}
  "msg/MyMessage.msg"
  "srv/AddTwoInts.srv"
  "action/Fibonacci.action"
  DEPENDENCIES builtin_interfaces action_msgs std_msgs
)

# ============================================================
# 消息发布者
# ============================================================
add_executable(msg_publisher src/msg_publisher.cpp)
ament_target_dependencies(msg_publisher rclcpp)
rosidl_target_interfaces(msg_publisher ${PROJECT_NAME} "rosidl_typesupport_cpp")

# ============================================================
# 消息订阅者
# ============================================================
add_executable(msg_subscriber src/msg_subscriber.cpp)
ament_target_dependencies(msg_subscriber rclcpp)
rosidl_target_interfaces(msg_subscriber ${PROJECT_NAME} "rosidl_typesupport_cpp")

# ============================================================
# 服务端
# ============================================================
add_executable(add_two_ints_server src/add_two_ints_server.cpp)
ament_target_dependencies(add_two_ints_server rclcpp)
rosidl_target_interfaces(add_two_ints_server ${PROJECT_NAME} "rosidl_typesupport_cpp")

# ============================================================
# 客户端
# ============================================================
add_executable(add_two_ints_client src/add_two_ints_client.cpp)
ament_target_dependencies(add_two_ints_client rclcpp)
rosidl_target_interfaces(add_two_ints_client ${PROJECT_NAME} "rosidl_typesupport_cpp")

# ============================================================
# 动作服务端
# ============================================================
add_executable(fibonacci_action_server src/fibonacci_action_server.cpp)
ament_target_dependencies(fibonacci_action_server rclcpp rclcpp_action)
rosidl_target_interfaces(fibonacci_action_server ${PROJECT_NAME} "rosidl_typesupport_cpp")

# ============================================================
# 动作客户端
# ============================================================
add_executable(fibonacci_action_client src/fibonacci_action_client.cpp)
ament_target_dependencies(fibonacci_action_client rclcpp rclcpp_action)
rosidl_target_interfaces(fibonacci_action_client ${PROJECT_NAME} "rosidl_typesupport_cpp")

# ============================================================
# 安装指令 - 将所有可执行文件安装到 lib/${PROJECT_NAME}
# ============================================================
install(TARGETS
  msg_publisher
  msg_subscriber
  add_two_ints_server
  add_two_ints_client
  fibonacci_action_server
  fibonacci_action_client
  DESTINATION lib/${PROJECT_NAME}
)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  set(ament_cmake_copyright_FOUND TRUE)
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()
