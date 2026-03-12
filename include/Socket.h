#pragma once // 防止头文件被重复包含
#include <arpa/inet.h>
#include <string>

// 这个类的作用：把冷冰冰的文件描述符 fd，包装成一个有血有肉的对象
class Socket {
private:
    int fd_; // 这个 Socket 底层真正的编号（买到的电话机编号）

public:
    // 构造函数：默认创建一个全新的电话机
    Socket();
    
    // 另一种构造函数：直接用一个已经存在的编号来创建（比如 accept 接到的新电话）
    explicit Socket(int fd);
    
    // 析构函数：对象销毁时，自动挂断电话（防止内存/文件描述符泄漏，极其重要！）
    ~Socket();

    // 把之前的 bind 和 listen 封装成一个好用的方法
    void bind_and_listen(const std::string& ip, uint16_t port);

    // 把接电话封装起来，返回新客户的 fd
    int accept_client();

    // 留一个接口，让外面能拿到真正的编号（以后给 Epoll 注册用）
    int get_fd() const;
    
    // 禁用拷贝构造和拷贝赋值（一个电话机不能被强行复制成两个，否则析构时会关错电话！）
    // 面试极其爱考的 C++11 特性！
    Socket(const Socket&) = delete;
    Socket& operator=(const Socket&) = delete;
};