#include <array>

#include "rclcpp/rclcpp.hpp"

#include "psyonic_ros/msg/ability_command.hpp"


namespace psyonic_ros {

class AbilityDemoNode : public rclcpp::Node {
public:
    AbilityDemoNode();

private:
    void timer_callback();

    rclcpp::TimerBase::SharedPtr mTimer;
    rclcpp::Publisher<msg::AbilityCommand>::SharedPtr mCommandPub;
};
    
} // namespace psyonic_ros
