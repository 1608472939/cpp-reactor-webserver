#pragma once
#include <sys/epoll.h>
#include <vector>

class Channel; // 提前声明，不包含头文件，防止循环依赖

class Epoll {
private:
    int epfd_;
    struct epoll_event *events_;
    static const int MAX_EVENTS = 1000;

public:
    Epoll();
    ~Epoll();

    // 以前是 addFd，现在直接塞一整个 Channel 进去！
    void updateChannel(Channel* ch);

    // 返回的不再是系统底层结构体，而是我们自己封装的 Channel 指针！
    std::vector<Channel*> poll(int timeout = -1);
};