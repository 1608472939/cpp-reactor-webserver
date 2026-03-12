#pragma once

class Epoll;   // 提前声明
class Channel; // 提前声明

class EventLoop {
private:
    Epoll* ep_;  // 永动机的核心：一个 Epoll 主机指针
    bool quit_;  // 是否停止运转

public:
    EventLoop();
    ~EventLoop();

    void loop(); // 那个包含 while(true) 的 007 死循环

    // 给 Channel 用的接口：让 Channel 能把自己注册进 Epoll
    void updateChannel(Channel* ch); 
};