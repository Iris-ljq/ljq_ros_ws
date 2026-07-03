/**
 * @file fibonacci_action_server.cpp
 * @brief 动作服务端 - 计算斐波那契数列，提供进度反馈
 */

#include <memory>
#include <thread>
#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "ljq_pkg/action/fibonacci.hpp"

class FibonacciActionServer : public rclcpp::Node
{
public:
  using Fibonacci = ljq_pkg::action::Fibonacci;
  using GoalHandleFibonacci = rclcpp_action::ServerGoalHandle<Fibonacci>;

  explicit FibonacciActionServer(const rclcpp::NodeOptions & options = rclcpp::NodeOptions())
  : Node("fibonacci_action_server", options)
  {
    action_server_ = rclcpp_action::create_server<Fibonacci>(
      this,
      "fibonacci",
      std::bind(&FibonacciActionServer::handle_goal, this,
        std::placeholders::_1, std::placeholders::_2),
      std::bind(&FibonacciActionServer::handle_cancel, this,
        std::placeholders::_1),
      std::bind(&FibonacciActionServer::handle_accepted, this,
        std::placeholders::_1));
    RCLCPP_INFO(this->get_logger(), "斐波那契动作服务端已启动");
  }

private:
  rclcpp_action::Server<Fibonacci>::SharedPtr action_server_;

  rclcpp_action::GoalResponse handle_goal(
    const rclcpp_action::GoalUUID & uuid,
    std::shared_ptr<const Fibonacci::Goal> goal)
  {
    RCLCPP_INFO(this->get_logger(), "收到目标: 计算前 %d 项斐波那契数列", goal->order);
    (void)uuid;
    // 拒绝 order <= 0 的请求
    if (goal->order <= 0) {
      RCLCPP_WARN(this->get_logger(), "拒绝无效请求: order=%d", goal->order);
      return rclcpp_action::GoalResponse::REJECT;
    }
    return rclcpp_action::GoalResponse::ACCEPT_AND_EXECUTE;
  }

  rclcpp_action::CancelResponse handle_cancel(
    const std::shared_ptr<GoalHandleFibonacci> goal_handle)
  {
    RCLCPP_INFO(this->get_logger(), "收到取消请求");
    (void)goal_handle;
    return rclcpp_action::CancelResponse::ACCEPT;
  }

  void handle_accepted(const std::shared_ptr<GoalHandleFibonacci> goal_handle)
  {
    // 在新线程中执行，避免阻塞
    std::thread{std::bind(&FibonacciActionServer::execute, this, std::placeholders::_1),
      goal_handle}.detach();
  }

  void execute(const std::shared_ptr<GoalHandleFibonacci> goal_handle)
  {
    RCLCPP_INFO(this->get_logger(), "开始计算斐波那契数列...");
    rclcpp::Rate loop_rate(1);  // 1Hz，每秒计算一项
    const auto goal = goal_handle->get_goal();
    auto feedback = std::make_shared<Fibonacci::Feedback>();
    auto result = std::make_shared<Fibonacci::Result>();
    auto & sequence = feedback->partial_sequence;
    sequence.push_back(0);  // F(0) = 0
    sequence.push_back(1);  // F(1) = 1

    for (int i = 2; i <= goal->order && rclcpp::ok(); ++i) {
      // 检查是否收到取消请求
      if (goal_handle->is_canceling()) {
        result->sequence = sequence;
        goal_handle->canceled(result);
        RCLCPP_INFO(this->get_logger(), "计算已被取消");
        return;
      }

      // 计算下一项
      sequence.push_back(sequence[i-1] + sequence[i-2]);

      // 更新反馈
      feedback->progress = static_cast<float>(i) / goal->order * 100.0;
      goal_handle->publish_feedback(feedback);
      RCLCPP_INFO(this->get_logger(),
        "进度: %.1f%%, 当前数列: [%s]",
        feedback->progress,
        sequence_to_string(sequence).c_str());

      loop_rate.sleep();
    }

    // 计算完成
    result->sequence = sequence;
    goal_handle->succeed(result);
    RCLCPP_INFO(this->get_logger(),
      "计算完成! 最终数列: [%s]",
      sequence_to_string(result->sequence).c_str());
  }

  std::string sequence_to_string(const std::vector<int32_t> & seq)
  {
    std::string s;
    for (size_t i = 0; i < seq.size(); ++i) {
      s += std::to_string(seq[i]);
      if (i < seq.size() - 1) s += ", ";
    }
    return s;
  }
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<FibonacciActionServer>());
  rclcpp::shutdown();
  return 0;
}
