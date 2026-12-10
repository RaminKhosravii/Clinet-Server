#include "Server.h"
#include <exception>
#include <iostream>
#include <string>
#include <stdexcept>
int main(int argc, char* argv[]) {
    int port = 12345;
    if (argc > 2) { std::cerr << "Usage: server [port]\n"; return 2; }
    if (argc == 2) {
        try {
            std::size_t used = 0;
            port = std::stoi(argv[1], &used);
            if (used != std::string(argv[1]).size()) throw std::invalid_argument("port");
        } catch (const std::exception&) {
            std::cerr << "Port must be an integer between 1 and 65535.\n";
            return 2;
        }
    }
    try { Server server(port); server.start_Accept(); }
    catch (const std::exception& error) {
        std::cerr << "Fatal server error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
