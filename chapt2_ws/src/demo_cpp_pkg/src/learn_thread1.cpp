#include <iostream>
#include <thread>
#include "cpp-httplib/httplib.h"
#include <chrono>
#include <functional>

class DownLoad
{
private:
public:
    DownLoad() = default;
    ~DownLoad() = default;

    void download(const std::string & host, const std::string & path, const std::function<void(const std::string &, const std::string &)> callback_word_count)
    {
        std::cout << "线程" << std::this_thread::get_id() << std::endl;
        httplib::Client client(host);
        auto response = client.Get(path.c_str());
        if(response && response->status == 200)
        {
            callback_word_count(path, response->body);
        }
    };

    void start_download(const std::string & host, const std::string & path, const std::function<void(const std::string &, const std::string &)> callback_word_count)
    {
        auto download_fun = std::bind(&DownLoad::download, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3);
        std::thread thread(download_fun, host, path, callback_word_count);
        thread.detach();
    };
};



int main(int argc, char *argv[])
{
    auto dl = DownLoad();

    auto work_count = [](const std::string & path, const std::string & result) -> void
    {
        std::cout << "下载完成：" << path << ", " << result.length() << "->" << result.substr(0, 9) << std::endl;
    };

    dl.start_download("http://0.0.0.0:8000", "/novel1.txt", work_count);
    dl.start_download("http://0.0.0.0:8000", "/novel2.txt", work_count);
    dl.start_download("http://0.0.0.0:8000", "/novel3.txt", work_count);

    std::this_thread::sleep_for(std::chrono::microseconds(10000 * 10));
    return 0;
}
