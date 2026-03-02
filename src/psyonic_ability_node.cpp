#include <cstring>

#include "rclcpp/rclcpp.hpp"
#include "rclcpp/executors/single_threaded_executor.hpp"

#include "psyonic_ros/psyonic_ability_node.hpp"


#define CMD_SIZE ROBIF2B_ABILITY_NR_JOINTS*sizeof(float)
#define FSR_SIZE ROBIF2B_ABILITY_NR_FSR*sizeof(uint16_t)


namespace psyonic_ros {

PsyonicAbilityNode::PsyonicAbilityNode() :
    LifecycleNode("psyonic_ability_node"),
    mReplyMode(0),    
    mSuccess(false)
{
    mHandCmd.cmd = mCmd;
    mHandCmd.ctrl_mode = &mCtrlMode;
    mHandCmd.reply_mode = &mReplyMode;
}

void PsyonicAbilityNode::command_callback(const msg::AbilityCommand msg) {
    std::copy(msg.cmd.begin(), msg.cmd.end(), mCmd);
    switch (msg.ctrl_mode) {
    case msg::AbilityCommand::POSITION:
        mCtrlMode = ROBIF2B_CTRL_MODE_POSITION;
        break;
    case msg::AbilityCommand::VELOCITY:
        mCtrlMode = ROBIF2B_CTRL_MODE_VELOCITY;
        break;
    case msg::AbilityCommand::FORCE:
        mCtrlMode = ROBIF2B_CTRL_MODE_FORCE;
        break;
    default:
        RCLCPP_ERROR(this->get_logger(), "Received invalid control mode.");
        return;
    }

    robif2b_psyonic_ability_update(&mHand.value());

    auto feedback = msg::AbilityFeedback();
    std::memcpy(feedback.pos.data(), mHand->pos, CMD_SIZE);
    std::memcpy(feedback.vel.data(), mHand->vel, CMD_SIZE);
    std::memcpy(feedback.cur.data(), mHand->cur, CMD_SIZE);
    std::memcpy(feedback.fsr.data(), mHand->fsr, FSR_SIZE);
    mFeedbackPub->publish(feedback);
}

CallbackReturn PsyonicAbilityNode::on_configure(const rclcpp_lifecycle::State&) {
    struct robif2b_psyonic_ability_nbx hand = {
        {
            0x50,
            921600,
            "",
        }, // conf
        &mHandCmd,
        // the nullptrs are set automatically at configure and start
        nullptr, // pos
        nullptr, // vel
        nullptr, // cur
        nullptr, // fsr
        &mSuccess,
        nullptr, // ah_wrapper
    };
    robif2b_psyonic_ability_configure(&hand);
    if (!mSuccess) {
        RCLCPP_ERROR(get_logger(), "Error during robif2b configure.");
        return CallbackReturn::FAILURE;
    }
    mHand.emplace(hand);

    mFeedbackPub = this->create_publisher<psyonic_ros::msg::AbilityFeedback>(
        "ability_feedback", 10
    );

    return CallbackReturn::SUCCESS;
}

CallbackReturn PsyonicAbilityNode::on_activate(const rclcpp_lifecycle::State&) {
    robif2b_psyonic_ability_start(&mHand.value());
    if (!mSuccess) {
        RCLCPP_ERROR(get_logger(), "Error during robif2b start.");
        return CallbackReturn::FAILURE;
    }

    mFeedbackPub->on_activate();
    mCommandSub = this->create_subscription<psyonic_ros::msg::AbilityCommand>(
        "ability_command",
        10,
        std::bind(&PsyonicAbilityNode::command_callback,
                  this, std::placeholders::_1)
    );

    return CallbackReturn::SUCCESS;
}

CallbackReturn PsyonicAbilityNode::on_deactivate(const rclcpp_lifecycle::State&) {
    mFeedbackPub->on_deactivate();
    mCommandSub.reset();

    robif2b_psyonic_ability_shutdown(&mHand.value());

    return CallbackReturn::SUCCESS;
}

} // namespace psyonic_ros


int main(int argc, char* argv[]) {
    rclcpp::init(argc, argv);

    auto node = std::make_shared<psyonic_ros::PsyonicAbilityNode>();

    rclcpp::executors::SingleThreadedExecutor executor;
    executor.add_node(node->get_node_base_interface());
    executor.spin();

    rclcpp::shutdown();
    return 0;
}
