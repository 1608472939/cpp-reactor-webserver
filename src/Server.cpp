#include "Server.h"
#include "EventLoop.h"
#include "Socket.h"
#include "Channel.h"
#include <iostream>
#include <unistd.h>
#include <cstring>

Server::Server(EventLoop* loop, const char* ip, int port) : loop_(loop) {
    // 1. 买总机
    acceptor_ = new Socket();
    acceptor_->bind_and_listen(ip, port);

    // 2. 给总机配一个专属通道
    acceptChannel_ = new Channel(loop_, acceptor_->get_fd());

    // 3. 【核心 C++11 特性：Lambda 表达式】
    // 告诉通道：如果总机铃响了，就执行我的 handleNewConnection 函数！
    acceptChannel_->setReadCallback([this]() { this->handleNewConnection(); });
    
    // 4. 把通道丢进 Epoll 监控
    acceptChannel_->enableReading();
}

Server::~Server() {
    delete acceptor_;
    delete acceptChannel_;
}

// 规矩 1：接客
void Server::handleNewConnection() {
    int client_fd = acceptor_->accept_client();
    std::cout << "✨ [大堂经理] 新客户连入！专属座位号: " << client_fd << std::endl;

    // 给新客户也配一个通道
    Channel* clientChannel = new Channel(loop_, client_fd);
    
    // 告诉新通道：如果你响了，就执行 handleReadEvent
    clientChannel->setReadCallback([this, client_fd]() { this->handleReadEvent(client_fd); });
    clientChannel->enableReading();
}

// 规矩 2：聊天
void Server::handleReadEvent(int client_fd) {
    char buffer[1024] = {0};
    int bytes_read = read(client_fd, buffer, sizeof(buffer));
    
    if (bytes_read > 0) {
        std::cout << "💬 [大堂经理] 收到客户 " << client_fd << " 的消息！" << std::endl;
        const char* response = "HTTP/1.1 200 OK\r\n"
                               "Content-Type: text/html; charset=UTF-8\r\n\r\n"
                               "<h1>Final Reactor!</h1><p>史上最强 C++ 面向对象高并发架构诞生！</p>";
        write(client_fd, response, strlen(response));
        close(client_fd); // 聊完挂电话
    } else {
        std::cout << "❌ 客户 " << client_fd << " 离开。" << std::endl;
        close(client_fd);
    }
}