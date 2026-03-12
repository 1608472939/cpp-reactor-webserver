#include "EventLoop.h"
#include "Epoll.h"
#include "Channel.h"
#include <vector>

EventLoop::EventLoop() : ep_(nullptr), quit_(false) {
    ep_ = new Epoll(); // 组装一台 Epoll 主机
}

EventLoop::~EventLoop() {
    delete ep_;
}

void EventLoop::loop() {
    while (!quit_) {
        // 让 Epoll 死等，返回的不再是一堆 fd，而是一堆准备好的 Channel 对象！
        std::vector<Channel*> chs; 
        chs = ep_->poll(); 
        
        // 遍历所有拿到的通道，闭眼调用它们的 handleEvent()！
        // 你看！一个 if/else 都没有！这就是架构的魅力！
        for (auto ch : chs) {
            ch->handleEvent();
        }
    }
}

void EventLoop::updateChannel(Channel* ch) {
    ep_->updateChannel(ch); // 委托给 Epoll 去真正执行注册
}