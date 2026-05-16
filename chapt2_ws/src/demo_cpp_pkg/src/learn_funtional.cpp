#include <iostream>
#include <algorithm>

void save_with_free_fun(const std::string & file_name)
{
    std::cout << "自由函数" << file_name << std::endl;
}

class FileSave
{
    private:
        /* data */
    public:
        FileSave(/* args */) = default;
        ~FileSave() = default;
        void save_with_member_fun(const std::string & flie_name)
        {
            std::cout << "成员函数" << flie_name << std::endl;
        }
};



int main()
{
    FileSave filesave;
    auto save_with_lamda_fun = [](const std::string & file_name) -> void{
        std::cout << "lamda函数" << file_name << std::endl;
    };

    std::function<void(const std::string &)> save1 = save_with_free_fun;
    std::function<void(const std::string &)> save2 = save_with_lamda_fun;
    std::function<void(const std::string &)> save3 = std::bind(&FileSave::save_with_member_fun, &filesave, std::placeholders::_1);


    save1("save_with_free_fun");
    save2("save_with_lamda_fun");
    save3("save_with_member_fun");
    return 0;
}
