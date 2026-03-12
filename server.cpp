#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cstring>
#include <sys/epoll.h> // 【新增】Epoll 核心神级头文件

#define MAX_EVENTS 10 // 服务员一次最多能处理几个同时响起的呼叫铃

int main() {
    // 1. 买总机电话
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);

    // 【新增一个小优化】：允许立刻重启服务器，防止报 "端口被占用" 的错误
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    // 2. 绑号码并监听
    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(8080);
    bind(server_fd, (struct sockaddr*)&address, sizeof(address));
    listen(server_fd, SOMAXCONN);

    std::cout << "🚀 服务器 4.0 (Epoll 单线程高并发版) 启动！监听 8080..." << std::endl;

    // ================== 核心魔法：Epoll 登场 ==================

    // 魔法 1：买个呼叫铃主机 (创建 epoll 实例)
    int epoll_fd = epoll_create1(0);

    // 魔法 2：把前台总机 (server_fd) 连到主机上，监听"来电话"事件
    struct epoll_event event;
    event.data.fd = server_fd; // 记录这是总机的线
    event.events = EPOLLIN;    // EPOLLIN 意思是"有数据进来(可读)"
    epoll_ctl(epoll_fd, EPOLL_CTL_ADD, server_fd, &event); // 接入主机

    // 准备一个数组，用来存放"响了的铃"
    struct epoll_event events[MAX_EVENTS];

    // 只有一个超级服务员的死循环
    while (true) {
        // 魔法 3：服务员坐在主机前死等，直到有铃响 (完全不浪费 CPU)
        // 返回值 num_events 代表这一瞬间有几个人同时按了铃
        int num_events = epoll_wait(epoll_fd, events, MAX_EVENTS, -1);
        
        // 依次处理这些响了的铃
        for (int i = 0; i < num_events; i++) {
            int triggered_fd = events[i].data.fd; // 拿到按铃人的编号

            if (triggered_fd == server_fd) {
                // 【情况 A】：前台总机的铃响了 -> 有新客户打进来了！
                int new_socket = accept(server_fd, nullptr, nullptr);
                std::cout << "✨ [Epoll] 新客户连入！分配专属座位号: " << new_socket << std::endl;

                // 赶紧给新客户桌上也配一个铃，连到主机上
                struct epoll_event client_event;
                client_event.data.fd = new_socket;
                client_event.events = EPOLLIN; // 关注客户"发HTTP请求"的事件
                epoll_ctl(epoll_fd, EPOLL_CTL_ADD, new_socket, &client_event);

            } else {
                // 【情况 B】：某个老客户桌上的铃响了 -> 他发请求过来了，去服务他！
                char buffer[1024] = {0};
                int bytes_read = read(triggered_fd, buffer, 1024);

                if (bytes_read <= 0) {
                    // 客户挂电话了
                    std::cout << "❌ [Epoll] 客户 " << triggered_fd << " 断开了连接。" << std::endl;
                    close(triggered_fd); // 关掉 Socket，操作系统会自动把它从 epoll 主机上拔掉
                } else {
                    // 正常读取请求并回复
                    std::cout << "💬 [Epoll] 收到客户 " << triggered_fd << " 的数据，立刻秒回！" << std::endl;
                    const char* response = "HTTP/1.1 200 OK\r\n"
                                           "Content-Type: text/html; charset=UTF-8\r\n\r\n"
                                           "<h1>Wow! Epoll Server 4.0!</h1><p>纯单线程，性能怪兽诞生！</p>";
                    write(triggered_fd, response, strlen(response));
                    close(triggered_fd); 
                }
            }
        }
    }
 
    close(server_fd);
    return 0;
}
