#include <iostream>
#include "EventLoop.h"
#include "Server.h"

int main() {
    std::cout << "🌟 启动终极完全体：Muduo Reactor 架构！" << std::endl;
    
    // 1. 创造一个永动机
    EventLoop loop;
    
    // 2. 聘请大堂经理，把永动机交给他，让他去 8080 端口营业
    Server server(&loop, "127.0.0.1", 8080);
    
    // 3. 永动机，启动！(程序会在这里死循环运行，接管一切)
    loop.loop(); 

    return 0;
}