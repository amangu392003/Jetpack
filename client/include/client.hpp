#ifndef CLIENT_HPP
#define CLIENT_HPP

#include <pthread.h>
#include <atomic>
#include <string>
#include "graphic.hpp"
#include "network.hpp"

class Client {
public:
    Client(const std::string& server_ip, int port, bool debug = false);
    ~Client();

    void start();
    void stop();

private:
    std::atomic<bool> running;
    pthread_t net_thread;
    pthread_t graphic_thread;

    std::string server_ip;
    int port;
    bool debug_mode;

    void* network_thread();
    static void* graphic_thread_func(void* arg);
};

#endif // CLIENT_HPP
