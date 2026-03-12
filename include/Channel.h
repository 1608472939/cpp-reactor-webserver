#pragma once
#include <sys/epoll.h>
#include <functional> // C++11 的神器，用来存函数（回调）

// 提前声明 EventLoop，因为 Channel 属于某个 EventLoop
class EventLoop; 

class Channel {
private:
    EventLoop* loop_; // 这个通道属于哪个永动机
    int fd_;          // 这个通道负责哪个电话机
    uint32_t events_; // 这个通道想要监听什么事件（比如来电 EPOLLIN）
    uint32_t revents_; // Epoll 实际返回了什么事件

    // 【核心黑科技】：存一个名叫 readCallback_ 的函数！
    std::function<void()> readCallback_; 

public:
    Channel(EventLoop* loop, int fd);
    ~Channel();

    // 当 Epoll 通知这个通道有动静时，调用这个函数来处理
    void handleEvent();

    // 绑定具体的函数进去
    void setReadCallback(std::function<void()> const &callback);

    // 告诉 EventLoop，把这个通道想要监听的事件注册到 Epoll 里
    void enableReading();

    // Getter 和 Setter
    int getFd() const;
    uint32_t getEvents() const;
    uint32_t getRevents() const;
    void setRevents(uint32_t ev);
};