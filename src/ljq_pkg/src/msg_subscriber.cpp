/**
 * @file msg_subscriber.cpp
 * @brief 自定义消息订阅者 - 接收并显示学生信息消息
 */

#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "ljq_pkg/msg/my_message.hpp"

class MsgSubscriber : public rclcpp::Node
{
public:
  MsgSubscriber()
  : Node("msg_subscriber")
  {
    subscription_ = this->create_subscription<ljq_pkg::msg::MyMessage>(
      "student_info", 10,
      std::bind(&MsgSubscriber::topic_callback, this, std::placeholders::_1));
    RCLCPP_INFO(this->get_logger(), "消息订阅者已启动，等待接收学生信息...");
  }

private:
  void topic_callback(const ljq_pkg::msg::MyMessage & msg) const
  {
    RCLCPP_INFO(this->get_logger(),
      "收到消息: | 姓名=%s | 学号=%d | 成绩=%.1f | 等级=%s |",
      msg.name.c_str(), msg.student_id,
      msg.score, msg.grade.c_str());

    // 模拟处理：判断成绩是否合格
    if (msg.score >= 60.0) {
      RCLCPP_INFO(this->get_logger(),
        "  ✅ %s的成绩合格 (%.1f分)", msg.name.c_str(), msg.score);
    } else {
      RCLCPP_INFO(this->get_logger(),
        "  ❌ %s的成绩不合格 (%.1f分)", msg.name.c_str(), msg.score);
    }
  }

  rclcpp::Subscription<ljq_pkg::msg::MyMessage>::SharedPtr subscription_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<MsgSubscriber>());
  rclcpp::shutdown();
  return 0;
}
