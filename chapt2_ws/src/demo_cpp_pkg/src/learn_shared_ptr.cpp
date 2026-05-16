#include <iostream>
#include <memory>

int main()
{
    auto p1 = std::make_shared<std::string>("a mi nuo si!");
    std::cout << "p1的引用计数：" << p1.use_count() << "，指向的存储位置：" << p1.get() << std::endl;

    auto p2 = p1;
    std::cout << "p1的引用计数：" << p1.use_count() << "，指向的存储位置：" << p1.get() << std::endl;
    std::cout << "p2的引用计数：" << p2.use_count() << "，指向的存储位置：" << p2.get() << std::endl;

    p2.reset();
    std::cout << "p1的引用计数：" << p1.use_count() << "，指向的存储位置：" << p1.get() << std::endl;
    std::cout << "p2的引用计数：" << p2.use_count() << "，指向的存储位置：" << p2.get() << std::endl;

    std::cout << p1->c_str() << std::endl;
    return 0;
}
