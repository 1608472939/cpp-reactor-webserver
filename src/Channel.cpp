#include "Channel.h"
#include "EventLoop.h"

Channel::Channel(EventLoop* loop, int fd) 
    : loop_(loop), fd_(fd), events_(0), revents_(0) {}

Channel::~Channel() {}

// 最核心的执行机：谁也别管，直接执行自己绑定的函数！
void Channel::handleEvent() {
    if (revents_ & EPOLLIN) { // 如果是可读事件（来电了，或者有数据了）
        if (readCallback_) {
            readCallback_(); // 闭眼调用绑定的函数！不需要 if/else 判断是谁！
        }
    }
}

void Channel::setReadCallback(std::function<void()> const &callback) {
    readCallback_ = callback;
}

void Channel::enableReading() {
    events_ = EPOLLIN | EPOLLET; // EPOLLET 是边缘触发，大厂必备的高级模式
    // 通知自己所属的 EventLoop 去更新 Epoll
    loop_->updateChannel(this); 
}

int Channel::getFd() const { return fd_; }
uint32_t Channel::getEvents() const { return events_; }
uint32_t Channel::getRevents() const { return revents_; }
void Channel::setRevents(uint32_t ev) { revents_ = ev; }