#include <iostream>
#include <unistd.h>
#include <cstdlib>
#include <signal.h>
#include "include/server.hpp"

static Server* g_server = nullptr;
static void on_sigint(int) {
    if (g_server) g_server->stop();
    std::exit(EXIT_SUCCESS);
}

static void print_usage(const char* prog) {
    std::cerr << "Usage: " << prog
              << " -p <port> -m <map_file> [-d]" << std::endl;
}

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;
    int port = 0;
    std::string map_file;
    bool debug = false;
    int opt;

    while ((opt = getopt(argc, argv, "p:m:d")) != -1) {
        switch (opt) {
            case 'p': port = std::atoi(optarg); break;
            case 'm': map_file = optarg;          break;
            case 'd': debug = true;               break;
            default:
                print_usage(argv[0]);
                return EXIT_FAILURE;
        }
    }

    if (port <= 0 || map_file.empty()) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    Server server(port, map_file, debug);
    g_server = &server;

    signal(SIGINT, on_sigint);

    std::cout << "Starting server on port " << port
              << " with map '" << map_file << "'"
              << (debug ? " [DEBUG]" : "") << std::endl;

    server.start();
    return EXIT_SUCCESS;
}
