#include <rclcpp/rclcpp.hpp>
#include <chrono>
#include <geometry_msgs/msg/twist.hpp>

using namespace std::chrono_literals;

class turtle_circle_node:public rclcpp::Node
{
private:
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher;
    rclcpp::TimerBase::SharedPtr timer;
    int count = 0;
public:
    explicit turtle_circle_node(const std::string & node_name):Node(node_name)
    {
        std::cout << "启动！" << std::endl;
        publisher = this->create_publisher<geometry_msgs::msg::Twist>("/turtle1/cmd_vel", 10);
        timer = this->create_wall_timer(1000ms, std::bind(&turtle_circle_node::timer_callback, this));
    }

    void timer_callback()
    {
        count ++;
        std::cout << count << std::endl;
        auto msg = geometry_msgs::msg::Twist();
        msg.angular.z = 0.5;
        msg.linear.x = 1.0;
        publisher->publish(msg);
    }
};

int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<turtle_circle_node>("turtle_circle");
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
