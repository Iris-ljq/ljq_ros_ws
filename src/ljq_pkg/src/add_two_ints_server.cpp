/**
 * @file add_two_ints_server.cpp
 * @brief 服务端 - 接收两个整数，返回它们的和
 */

#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "ljq_pkg/srv/add_two_ints.hpp"

class AddTwoIntsServer : public rclcpp::Node
{
public:
  AddTwoIntsServer()
  : Node("add_two_ints_server")
  {
    service_ = this->create_service<ljq_pkg::srv::AddTwoInts>(
      "add_two_ints",
      std::bind(&AddTwoIntsServer::handle_service, this,
        std::placeholders::_1, std::placeholders::_2));
    RCLCPP_INFO(this->get_logger(), "加法服务端已启动，等待请求...");
  }

private:
  void handle_service(
    const std::shared_ptr<ljq_pkg::srv::AddTwoInts::Request> request,
    std::shared_ptr<ljq_pkg::srv::AddTwoInts::Response> response)
  {
    response->sum = request->a + request->b;
    response->message = std::to_string(request->a) + " + " +
                        std::to_string(request->b) + " = " +
                        std::to_string(response->sum);

    RCLCPP_INFO(this->get_logger(),
      "收到请求: a=%ld, b=%ld, 结果: sum=%ld",
      request->a, request->b, response->sum);
  }

  rclcpp::Service<ljq_pkg::srv::AddTwoInts>::SharedPtr service_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<AddTwoIntsServer>());
  rclcpp::shutdown();
  return 0;
}
