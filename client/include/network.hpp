#ifndef NETWORK_HPP
#define NETWORK_HPP

#include <string>
#include <sys/socket.h>
#include <arpa/inet.h>

class Network {
public:
    Network();
    ~Network();
    void connectToServer(const std::string& ip, int port);
    void sendData(const std::string& data);
    std::string receiveData();

private:
    int sockfd;
    struct sockaddr_in server_addr;
};

#endif // NETWORK_HPP
