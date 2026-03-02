#include "psyonic_ros/ability_demo_node.hpp"


namespace psyonic_ros {

using namespace std::chrono_literals;

AbilityDemoNode::AbilityDemoNode() : Node("ability_demo_node") {
    mCommandPub = this->create_publisher<msg::AbilityCommand>("ability_command", 10);
    mTimer = this->create_wall_timer(1ms, std::bind(&AbilityDemoNode::timer_callback, this));
}

void AbilityDemoNode::timer_callback() {
    msg::AbilityCommand msg;
    msg.ctrl_mode = msg::AbilityCommand::POSITION;

    std::array<float, 6> cmd {30.0, 30.0, 30.0, 30.0, 30.0, -30.0};

    auto now = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration<double>(now.time_since_epoch());
    for (size_t j = 0; j < cmd.size(); ++j) {
      double ft = static_cast<double>(duration.count()) * 3.0 +
                  j * (2.0 * 3.14159265359 / 12.0);
      cmd[j] = (0.5 * std::sin(ft) + 0.5) * 45.0 + 15.0;
    }
    cmd[5] = -cmd[5];
    msg.cmd = cmd;

    mCommandPub->publish(msg);
}

} // namespace psyonic_ros


int main(int argc, char* argv[]) {
    rclcpp::init(argc, argv);

    auto node = std::make_shared<psyonic_ros::AbilityDemoNode>();
    rclcpp::spin(node);

    rclcpp::shutdown();

    return 0;
}
