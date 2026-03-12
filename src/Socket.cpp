#include "Socket.h"
#include <sys/socket.h>
#include <unistd.h>
#include <iostream>
#include <stdexcept> // 用于抛出异常

Socket::Socket() {
    // 1. 买电话
    fd_ = socket(AF_INET, SOCK_STREAM, 0);
    if (fd_ == -1) {
        throw std::runtime_error("Socket 创建失败！");
    }
    // 优化：允许端口复用（防止服务器重启时报“端口被占用”）
    int opt = 1;
    setsockopt(fd_, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
}

Socket::Socket(int fd) : fd_(fd) {
    // 用已有的 fd 初始化
}

Socket::~Socket() {
    // 自动挂断电话！这是 C++ RAII 机制的核心思想！
    if (fd_ != -1) {
        close(fd_);
        // std::cout << "[Debug] Socket " << fd_ << " 被安全销毁了！" << std::endl;
    }
}

void Socket::bind_and_listen(const std::string& ip, uint16_t port) {
    // 2. 绑号码
    struct sockaddr_in address;
    address.sin_family = AF_INET;
    // 把字符串 IP 转换成网络格式
    inet_pton(AF_INET, ip.c_str(), &address.sin_addr.s_addr);
    address.sin_port = htons(port);
    
    if (bind(fd_, (struct sockaddr*)&address, sizeof(address)) < 0) {
        throw std::runtime_error("Socket 绑定端口失败！可能端口被占用了。");
    }

    // 3. 监听
    if (listen(fd_, SOMAXCONN) < 0) {
        throw std::runtime_error("Socket 监听失败！");
    }
}

int Socket::accept_client() {
    int client_fd = accept(fd_, nullptr, nullptr);
    if (client_fd < 0) {
        std::cout << "接收客户连接失败！" << std::endl;
    }
    return client_fd;
}

int Socket::get_fd() const {
    return fd_;
}