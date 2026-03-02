#include <cstdint>
#include <optional>

#include "rclcpp/rclcpp.hpp"
#include "rclcpp_lifecycle/lifecycle_node.hpp"

#include <robif2b/functions/psyonic_ability.h>

#include "psyonic_ros/msg/ability_command.hpp"
#include "psyonic_ros/msg/ability_feedback.hpp"


namespace psyonic_ros {

using CallbackReturn = rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn;

class PsyonicAbilityNode : public rclcpp_lifecycle::LifecycleNode {
public:
    PsyonicAbilityNode();
    CallbackReturn on_configure(const rclcpp_lifecycle::State&) override;
    CallbackReturn on_activate(const rclcpp_lifecycle::State&) override;
    CallbackReturn on_deactivate(const rclcpp_lifecycle::State&) override;

private:
    void command_callback(const msg::AbilityCommand msg);

    std::optional<struct robif2b_psyonic_ability_nbx> mHand;
    robif2b_ability_cmd mHandCmd;
    float mCmd[ROBIF2B_ABILITY_NR_JOINTS];
    robif2b_ctrl_mode mCtrlMode;
    uint8_t mReplyMode;
    bool mSuccess;

    rclcpp::Subscription<psyonic_ros::msg::AbilityCommand>::SharedPtr mCommandSub;
    rclcpp_lifecycle::LifecyclePublisher<psyonic_ros::msg::AbilityFeedback>::SharedPtr mFeedbackPub;
};

} // namespace psyonic_ros
