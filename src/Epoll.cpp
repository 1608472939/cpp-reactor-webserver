#include "Epoll.h"
#include "Channel.h"
#include <unistd.h>
#include <stdexcept>
#include <cstring>

Epoll::Epoll() {
    epfd_ = epoll_create1(0);
    events_ = new epoll_event[MAX_EVENTS];
    memset(events_, 0, sizeof(epoll_event) * MAX_EVENTS);
}

Epoll::~Epoll() {
    if (epfd_ != -1) close(epfd_);
    delete[] events_;
}

void Epoll::updateChannel(Channel* ch) {
    int fd = ch->getFd();
    struct epoll_event ev;
    memset(&ev, 0, sizeof(ev));
    
    // 【终极魔法】：把 Channel 对象的内存地址，偷偷藏进 Epoll 里！
    ev.data.ptr = ch; 
    ev.events = ch->getEvents();
    
    epoll_ctl(epfd_, EPOLL_CTL_ADD, fd, &ev);
}

std::vector<Channel*> Epoll::poll(int timeout) {
    std::vector<Channel*> activeChannels;
    int nfds = epoll_wait(epfd_, events_, MAX_EVENTS, timeout);
    
    for (int i = 0; i < nfds; ++i) {
        // 【见证奇迹】：铃响了，我们直接把藏好的 Channel 指针强转回来！
        Channel* ch = (Channel*)events_[i].data.ptr;
        ch->setRevents(events_[i].events); // 记录到底发生了什么事件
        activeChannels.push_back(ch);      // 装进盒子里交差
    }
    return activeChannels;
}