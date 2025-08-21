#include "../include/network.hpp"
#include <iostream>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

Network::Network() : sockfd(-1) {}

Network::~Network() {
    if (sockfd != -1) {
        close(sockfd);
    }
}

void Network::connectToServer(const std::string& ip, int port) {
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("Socket creation failed");
        return;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr(ip.c_str());

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        close(sockfd);
        sockfd = -1;
    }
}

void Network::sendData(const std::string& data) {
    if (sockfd != -1) {
        send(sockfd, data.c_str(), data.length(), 0);
    }
}

std::string Network::receiveData() {
    if (sockfd != -1) {
        char buffer[1024] = {0};
        int bytes_received = recv(sockfd, buffer, sizeof(buffer), 0);
        if (bytes_received > 0) {
            return std::string(buffer, bytes_received);
        }
    }
    return "";
}
