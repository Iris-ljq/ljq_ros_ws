/**
 * @file add_two_ints_client.cpp
 * @brief 客户端 - 发送两个整数到服务端并获取结果
 */

#include <chrono>
#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "ljq_pkg/srv/add_two_ints.hpp"

using namespace std::chrono_literals;

class AddTwoIntsClient : public rclcpp::Node
{
public:
  AddTwoIntsClient()
  : Node("add_two_ints_client")
  {
    client_ = this->create_client<ljq_pkg::srv::AddTwoInts>("add_two_ints");
    RCLCPP_INFO(this->get_logger(), "加法客户端已启动");
  }

  void send_request(int64_t a, int64_t b)
  {
    // 等待服务端上线
    while (!client_->wait_for_service(1s)) {
      if (!rclcpp::ok()) {
        RCLCPP_ERROR(this->get_logger(), "等待服务时被中断");
        return;
      }
      RCLCPP_INFO(this->get_logger(), "等待服务端上线...");
    }

    auto request = std::make_shared<ljq_pkg::srv::AddTwoInts::Request>();
    request->a = a;
    request->b = b;

    RCLCPP_INFO(this->get_logger(), "发送请求: %ld + %ld", a, b);

    auto result = client_->async_send_request(request);

    // 等待结果
    if (rclcpp::spin_until_future_complete(
        this->get_node_base_interface(), result) ==
      rclcpp::FutureReturnCode::SUCCESS)
    {
      RCLCPP_INFO(this->get_logger(),
        "收到响应: %s", result.get()->message.c_str());
    } else {
      RCLCPP_ERROR(this->get_logger(), "请求失败");
    }
  }

private:
  rclcpp::Client<ljq_pkg::srv::AddTwoInts>::SharedPtr client_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  auto client = std::make_shared<AddTwoIntsClient>();

  // 发送多个测试请求
  client->send_request(10, 20);
  client->send_request(100, 200);
  client->send_request(-5, 15);

  rclcpp::shutdown();
  return 0;
}
