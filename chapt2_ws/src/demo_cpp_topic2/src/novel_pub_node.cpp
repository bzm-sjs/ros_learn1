#include <iostream>
#include <rclcpp/rclcpp.hpp>
#include "cpp-httplib/httplib.h"
#include <chrono>
#include <queue>
#include "example_interfaces/msg/string.hpp"
#include <sstream>
#include <string>

using namespace std::chrono_literals;

class novel_pub_node:public rclcpp::Node
{
private:
    std::queue<std::string> queue;
    rclcpp::Publisher<example_interfaces::msg::String>::SharedPtr publisher;
    rclcpp::TimerBase::SharedPtr timer;
public:
    novel_pub_node(const std::string & node_name):Node(node_name)
    {
        RCLCPP_INFO(get_logger(), "%s 启动！", node_name.c_str());
        publisher = this->create_publisher<example_interfaces::msg::String>("/novel", 10);
        timer = this->create_wall_timer(5s, std::bind(&novel_pub_node::time_callback, this));
    }

    void time_callback()
    {
        if(queue.size() > 0)
        {
            std::string str1 = queue.front();
            auto msg = example_interfaces::msg::String();
            msg.data = str1;
            queue.pop();
            publisher->publish(msg);
            RCLCPP_INFO(get_logger(), "发布了%s", msg.data.c_str());
        }
    }

    void download(const std::string & host, const std::string & path)
    {
        httplib::Client client(host);
        auto response = client.Get(path.c_str());
        if(response && response->status == 200)
        {
            auto text = response->body;
            RCLCPP_INFO(get_logger(), "下载%s, %ld", path.c_str(), text.length());
            std::string line;
            std::istringstream stream(text);
            while(std::getline(stream, line))
            {
                queue.push(line);
            }
        }
    }
};

int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<novel_pub_node>("novel_pub_node");
    node->download("http://0.0.0.0:8000", "/novel1.txt");
    node->download("http://0.0.0.0:8000", "/novel2.txt");
    node->download("http://0.0.0.0:8000", "/novel3.txt");
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
