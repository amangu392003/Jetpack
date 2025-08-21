#include "client.hpp"
#include <iostream>
#include <unistd.h>
#include <string.h>

Client::Client(const std::string& server_ip_, int port_, bool debug_)
: running(false),
  server_ip(server_ip_),
  port(port_),
  debug_mode(debug_)
{}

Client::~Client() {
    stop();
}

void* Client::network_thread() {
    Network network;
    if (debug_mode)
        std::cout << "[DEBUG] Connecting to " 
                  << server_ip << ":" << port << std::endl;

    network.connectToServer(server_ip, port);
    while (running) {
        std::string out = "Player1: Move";
        if (debug_mode)
            std::cout << "[DEBUG] Sending: " << out << std::endl;
        network.sendData(out);

        std::string data = network.receiveData();
        if (!data.empty()) {
            if (debug_mode)
                std::cout << "[DEBUG] Received: " << data << std::endl;
            std::cout << "Received from server: " << data << std::endl;
        }

        usleep(100000);
    }
    return nullptr;
}

void* Client::graphic_thread_func(void* arg) {
    (void)arg;
    Graphic graphic;
    graphic.run();
    return nullptr;
}

void Client::start() {
    running = true;

    pthread_create(&net_thread, nullptr, [](void* obj)->void* {
        return static_cast<Client*>(obj)->network_thread();
    }, this);

    pthread_create(&graphic_thread, nullptr, &Client::graphic_thread_func, this);
}

void Client::stop() {
    running = false;
    pthread_join(net_thread, nullptr);
    pthread_join(graphic_thread, nullptr);
}
