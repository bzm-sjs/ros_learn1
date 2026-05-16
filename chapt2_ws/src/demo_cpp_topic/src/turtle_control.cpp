#include "rclcpp/rclcpp.hpp"
#include "turtlesim/msg/pose.hpp"
#include "geometry_msgs/msg/twist.hpp"

class turtle_control_node:public rclcpp::Node
{
private:
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher;
    rclcpp::Subscription<turtlesim::msg::Pose>::SharedPtr subscription;
    double target_x = 1.0;
    double target_y = 1.0;
    double k = 1.5;
    double max_speed = 3.0;
public:
    turtle_control_node(const std::string & node_name):Node(node_name)
    {
        publisher = this->create_publisher<geometry_msgs::msg::Twist>("/turtle1/cmd_vel", 10);
        subscription = this->create_subscription<turtlesim::msg::Pose>("/turtle1/pose", 10, std::bind(&turtle_control_node::pose_received, this, std::placeholders::_1));
    }

    void pose_received(const turtlesim::msg::Pose::SharedPtr msg_pose)
    {
        auto current_x = msg_pose->x;
        auto current_y = msg_pose->y;
        RCLCPP_INFO(get_logger(), "当前位置：x = %f, y = %f", current_x, current_y);

        auto distance = std::sqrt(
            std::pow(target_x - current_x, 2) +
            std::pow(target_y - current_y, 2)
        );
        auto angle = std::atan2(target_y - current_y, target_x - current_x) - msg_pose->theta;

        auto msg_cmd_vel = geometry_msgs::msg::Twist();
        if(distance > 0.01){
            if(fabs(angle) > 0.05){
                msg_cmd_vel.angular.z = fabs(angle);
            }else{
                msg_cmd_vel.linear.x = distance * k;
            }
        }

        if(msg_cmd_vel.linear.x > max_speed)
            msg_cmd_vel.linear.x = max_speed;

        publisher->publish(msg_cmd_vel);
    }
};

int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<turtle_control_node>("turtle_control");
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
