#pragma once

class EventLoop;
class Socket;
class Channel;

class Server {
private:
    EventLoop* loop_;       // 雇佣的永动机
    Socket* acceptor_;      // 总机电话
    Channel* acceptChannel_;// 总机对应的专属通道

public:
    Server(EventLoop* loop, const char* ip, int port);
    ~Server();

    // 规矩 1：如果是新客户打进总机，执行这个
    void handleNewConnection(); 

    // 规矩 2：如果是老客户发来消息，执行这个
    void handleReadEvent(int client_fd); 
};