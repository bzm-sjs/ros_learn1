#include <espeak-ng/speak_lib.h>
#include "rclcpp/rclcpp.hpp"
#include <queue>
#include "example_interfaces/msg/string.hpp"
#include <thread>
#include <string>
#include <mutex>

class novel_sub_node: public rclcpp::Node
{
private:
    std::queue<std::string> queue;
    rclcpp::Subscription<example_interfaces::msg::String>::SharedPtr subscription;
    std::thread thread_novsub;
    std::mutex queue_mutex;

public:
    novel_sub_node(const std::string & node_name) : Node(node_name)
    {
        RCLCPP_INFO(get_logger(), "%s, 启动！", node_name.c_str());

        subscription = this->create_subscription<example_interfaces::msg::String>(
            "/novel", 10,
            std::bind(&novel_sub_node::novel_sub_callback, this, std::placeholders::_1));

        thread_novsub = std::thread(&novel_sub_node::speak_thread, this);

        // 初始化 eSpeak
        int init_result = espeak_Initialize(AUDIO_OUTPUT_PLAYBACK, 0, NULL, 0);
        if (init_result == EE_INTERNAL_ERROR) {
            RCLCPP_ERROR(get_logger(), "eSpeak 初始化失败");
        } else {
            espeak_SetVoiceByName("cmn");   // 使用 VoiceName 列表中的确切名称
            espeak_VOICE *v = espeak_GetCurrentVoice();
            if (v && v->name) {
                RCLCPP_INFO(get_logger(), "当前语音: %s, 语言: %s", v->name, v->languages);
            } else {
                RCLCPP_ERROR(get_logger(), "未能设置有效语音！请检查语音数据安装");
            }
        }
    }

    void novel_sub_callback(const example_interfaces::msg::String msg)
    {
        std::lock_guard<std::mutex> lock(queue_mutex);
        queue.push(msg.data);
    }

    void speak_thread()
    {
        while(rclcpp::ok())
        {
            std::string text;

            {
                std::lock_guard<std::mutex> lock(queue_mutex);
                if(!queue.empty())
                {
                    text = queue.front();
                    queue.pop();
                }
            }

            if(!text.empty())
            {
                RCLCPP_INFO(get_logger(), "朗读: %s", text.c_str());
                int ret = espeak_Synth(text.c_str(), 0, 0, POS_CHARACTER, 0,
                       espeakCHARS_UTF8, NULL, NULL);
                RCLCPP_INFO(get_logger(), "espeak_Synth 返回: %d", ret);
                espeak_Synchronize();
            }
            else
                std::this_thread::sleep_for(std::chrono::seconds(1));
        }
    }
};

int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<novel_sub_node>("novel_sub_node");
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
