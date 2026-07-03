/**
 * @file msg_publisher.cpp
 * @brief 自定义消息发布者 - 定期发布学生信息消息
 */

#include <chrono>
#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "ljq_pkg/msg/my_message.hpp"

using namespace std::chrono_literals;

class MsgPublisher : public rclcpp::Node
{
public:
  MsgPublisher()
  : Node("msg_publisher"), count_(0)
  {
    publisher_ = this->create_publisher<ljq_pkg::msg::MyMessage>("student_info", 10);
    timer_ = this->create_wall_timer(
      1000ms, std::bind(&MsgPublisher::timer_callback, this));
    RCLCPP_INFO(this->get_logger(), "消息发布者已启动，每秒发布一条学生信息");
  }

private:
  void timer_callback()
  {
    auto message = ljq_pkg::msg::MyMessage();
    message.student_id = 2024001 + count_;
    message.name = "学生" + std::to_string(count_ + 1);
    message.score = 75.5 + count_ * 5.0;

    if (message.score >= 90.0) {
      message.grade = "A";
    } else if (message.score >= 80.0) {
      message.grade = "B";
    } else if (message.score >= 70.0) {
      message.grade = "C";
    } else {
      message.grade = "D";
    }

    RCLCPP_INFO(this->get_logger(),
      "发布消息: 姓名=%s, 学号=%d, 成绩=%.1f, 等级=%s",
      message.name.c_str(), message.student_id,
      message.score, message.grade.c_str());
    publisher_->publish(message);
    count_++;
  }

  rclcpp::Publisher<ljq_pkg::msg::MyMessage>::SharedPtr publisher_;
  rclcpp::TimerBase::SharedPtr timer_;
  size_t count_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<MsgPublisher>());
  rclcpp::shutdown();
  return 0;
}
