#include "rclcpp/rclcpp.hpp"

class PersonNode : public rclcpp::Node
{
private:
    std::string name;
    int age;

public:
    PersonNode(const std::string &Node_name, const std::string &name, const int &age)
        : Node(Node_name)
    {
        this->name = name;
        this->age = age;
    };

    void eat(const std::string &food_name)
    {
        RCLCPP_INFO(this->get_logger(), "我是%s, %d岁, 爱吃%s!", this->name.c_str(), this->age, food_name.c_str());
    };
};

int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv);
    auto Node = std::make_shared<PersonNode>("person_node", "盖亚", 14156);
    RCLCPP_INFO(Node->get_logger(), "Hello, c++_node!");
    Node->eat("阿古茹");
    rclcpp::spin(Node);
    rclcpp::shutdown();
    return 0;
}
