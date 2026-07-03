/**
 * @file fibonacci_action_client.cpp
 * @brief 动作客户端 - 请求计算斐波那契数列并接收进度反馈
 */

#include <memory>
#include <chrono>
#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "ljq_pkg/action/fibonacci.hpp"

using namespace std::chrono_literals;

class FibonacciActionClient : public rclcpp::Node
{
public:
  using Fibonacci = ljq_pkg::action::Fibonacci;
  using GoalHandleFibonacci = rclcpp_action::ClientGoalHandle<Fibonacci>;

  explicit FibonacciActionClient(const rclcpp::NodeOptions & options = rclcpp::NodeOptions())
  : Node("fibonacci_action_client", options)
  {
    client_ = rclcpp_action::create_client<Fibonacci>(this, "fibonacci");
    RCLCPP_INFO(this->get_logger(), "斐波那契动作客户端已启动");
  }

  void send_goal(int32_t order)
  {
    // 等待动作服务端上线
    if (!client_->wait_for_action_server(5s)) {
      RCLCPP_ERROR(this->get_logger(), "动作服务端未上线，超时退出");
      return;
    }

    RCLCPP_INFO(this->get_logger(), "发送目标: 计算前 %d 项斐波那契数列", order);

    auto goal_msg = Fibonacci::Goal();
    goal_msg.order = order;

    auto send_goal_options = rclcpp_action::Client<Fibonacci>::SendGoalOptions();
    send_goal_options.goal_response_callback =
      std::bind(&FibonacciActionClient::goal_response_callback, this, std::placeholders::_1);
    send_goal_options.feedback_callback =
      std::bind(&FibonacciActionClient::feedback_callback, this,
        std::placeholders::_1, std::placeholders::_2);
    send_goal_options.result_callback =
      std::bind(&FibonacciActionClient::result_callback, this, std::placeholders::_1);

    client_->async_send_goal(goal_msg, send_goal_options);
  }

private:
  rclcpp_action::Client<Fibonacci>::SharedPtr client_;

  void goal_response_callback(const GoalHandleFibonacci::SharedPtr & goal_handle)
  {
    if (!goal_handle) {
      RCLCPP_ERROR(this->get_logger(), "目标被服务端拒绝");
    } else {
      RCLCPP_INFO(this->get_logger(), "目标已被接受，等待结果...");
    }
  }

  void feedback_callback(
    GoalHandleFibonacci::SharedPtr,
    const std::shared_ptr<const Fibonacci::Feedback> feedback)
  {
    RCLCPP_INFO(this->get_logger(),
      "接收反馈 - 进度: %.1f%%", feedback->progress);

    // 格式化输出部分数列
    std::string seq_str;
    for (size_t i = 0; i < feedback->partial_sequence.size(); ++i) {
      seq_str += std::to_string(feedback->partial_sequence[i]);
      if (i < feedback->partial_sequence.size() - 1) seq_str += ", ";
    }
    RCLCPP_INFO(this->get_logger(),
      "  部分结果: [%s]", seq_str.c_str());
  }

  void result_callback(const GoalHandleFibonacci::WrappedResult & result)
  {
    switch (result.code) {
      case rclcpp_action::ResultCode::SUCCEEDED:
        RCLCPP_INFO(this->get_logger(), "动作成功完成!");
        break;
      case rclcpp_action::ResultCode::ABORTED:
        RCLCPP_ERROR(this->get_logger(), "动作被中止");
        return;
      case rclcpp_action::ResultCode::CANCELED:
        RCLCPP_ERROR(this->get_logger(), "动作被取消");
        return;
      default:
        RCLCPP_ERROR(this->get_logger(), "未知结果代码");
        return;
    }

    // 输出最终结果
    std::string final_seq;
    for (size_t i = 0; i < result.result->sequence.size(); ++i) {
      final_seq += std::to_string(result.result->sequence[i]);
      if (i < result.result->sequence.size() - 1) final_seq += ", ";
    }
    RCLCPP_INFO(this->get_logger(),
      "最终斐波那契数列: [%s]", final_seq.c_str());
  }
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  auto client = std::make_shared<FibonacciActionClient>();

  // 请求计算前10项斐波那契数列
  client->send_goal(10);

  // 给足够时间接收结果
  rclcpp::spin(client);
  rclcpp::shutdown();
  return 0;
}
