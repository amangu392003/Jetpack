#include <iostream>
#include <thread>
#include <atomic>
#include <chrono>
#include <unistd.h>
#include <cstdlib>
#include "include/client.hpp"

static void print_usage(const char* prog) {
    std::cerr << "Usage: " << prog
              << " -h <server_ip> -p <port> [-d]" << std::endl;
}

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;
    std::string server_ip;
    int port = 0;
    bool debug = false;
    int opt;

    while ((opt = getopt(argc, argv, "h:p:d")) != -1) {
        switch (opt) {
            case 'h': server_ip = optarg; break;
            case 'p': port = std::atoi(optarg); break;
            case 'd': debug = true; break;
            default:
                print_usage(argv[0]);
                return EXIT_FAILURE;
        }
    }

    if (server_ip.empty() || port <= 0) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    std::atomic<bool> running(true);

    std::cout << "Welcome to Jetpack Game!" << std::endl;
    std::cout << "Initializing game ("
              << server_ip << ":" << port
              << (debug ? ", debug ON" : "")
              << ")..." << std::endl;

    Client client(server_ip, port, debug);

    std::thread client_thread([&]() {
        client.start();
    });

    std::string user_input;
    while (running) {
        std::cout << "Type 'exit' to quit the game: ";
        std::getline(std::cin, user_input);
        if (user_input == "exit") {
            running = false;
            std::cout << "Shutting down the game..." << std::endl;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    client.stop();
    client_thread.join();

    std::cout << "Game stopped. Thank you for playing!" << std::endl;
    return EXIT_SUCCESS;
}
