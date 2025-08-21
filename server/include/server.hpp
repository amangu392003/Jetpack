#ifndef SERVER_HPP
#define SERVER_HPP

#include <string>
#include <atomic>

class Server {
public:
    Server(int port, const std::string& map_file, bool debug = false);
    ~Server();

    void start();
    void stop();

private:
    int server_socket;
    std::atomic<bool> running;

    int port;
    std::string map_file;
    bool debug_mode;

    void handleClient(int client_socket);
};

#endif // SERVER_HPP
