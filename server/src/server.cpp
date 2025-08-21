#include "server.hpp"
#include <iostream>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstring>
#include <signal.h>
#include <thread>

Server::Server(int port_, const std::string& map_file_, bool debug_)
    : server_socket(-1),
      running(false),
      port(port_),
      map_file(map_file_),
      debug_mode(debug_)
{}

Server::~Server() {
    if (server_socket != -1) {
        close(server_socket);
    }
}

void Server::start() {
    running = true;
    signal(SIGPIPE, SIG_IGN);

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Socket creation failed");
        return;
    }

    int yes = 1;
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));

    struct sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);

    if (bind(server_socket, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        return;
    }

    if (listen(server_socket, 3) < 0) {
        perror("Listen failed");
        close(server_socket);
        return;
    }

    if (debug_mode)
        std::cout << "[DEBUG] Listening on port " << port
                  << "  (map=" << map_file << ")" << std::endl;

    while (running) {
        int client_fd = accept(server_socket, nullptr, nullptr);
        if (client_fd < 0) {
            if (running) perror("Accept failed");
            continue;
        }
        if (debug_mode)
            std::cout << "[DEBUG] Client connected (fd=" << client_fd << ")"
                      << std::endl;

        std::thread(&Server::handleClient, this, client_fd).detach();
    }
}

void Server::stop() {
    running = false;
    if (server_socket != -1) {
        close(server_socket);
        server_socket = -1;
    }
    if (debug_mode)
        std::cout << "[DEBUG] Server stopped" << std::endl;
}

void Server::handleClient(int client_fd) {
    const char* welcome = "Welcome to Jetpack Game!";
    send(client_fd, welcome, strlen(welcome), 0);
    if (debug_mode)
        std::cout << "[DEBUG] Sent to client: " << welcome << std::endl;

    char buf[1024];
    int n = recv(client_fd, buf, sizeof(buf), 0);
    if (n > 0) {
        std::string msg(buf, n);
        if (debug_mode)
            std::cout << "[DEBUG] Received from client: " << msg << std::endl;
        std::cout << "Received from client: " << msg << std::endl;
    }
    close(client_fd);
}
