#include "Client.h"
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>

namespace {
int read_integer(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string input;
        if (!std::getline(std::cin, input)) throw std::runtime_error("Input stream closed.");
        try {
            std::size_t used = 0;
            const int value = std::stoi(input, &used);
            if (used == input.size()) return value;
        } catch (const std::exception&) {}
        std::cout << "Enter a valid integer.\n";
    }
}
}

void Client::connect_Server(const std::string& address, const int port) {
    if (is_connected_) { std::cout << "Already connected.\n"; return; }
    TcpSocket candidate = create_tcp_socket();
    candidate.connect_ipv4(address, port);
    socket_ = std::move(candidate);
    is_connected_ = true;
    std::cout << "Connected to " << address << ':' << port << ".\n";
}
void Client::close_Connection() noexcept {
    if (is_connected_) { socket_.close(); is_connected_ = false; std::cout << "Connection closed.\n"; }
}
void Client::send_Data(const nlohmann::json& data) {
    if (!is_connected_) throw std::logic_error("Connect to a server first.");
    socket_.send_json(data);
}
nlohmann::json Client::receive_Data() {
    if (!is_connected_) throw std::logic_error("Connect to a server first.");
    return socket_.receive_json();
}
void Client::show_Menu() {
    while (true) {
        std::cout << "\n=== Client Menu ===\n1. Connect\n2. Close connection\n3. Device operations\n4. Exit\n";
        int choice = 0;
        try { choice = read_integer("Choose: "); }
        catch (const std::exception&) { close_Connection(); return; }
        try {
            switch (choice) {
                case 1: {
                    std::string address;
                    std::cout << "Server IPv4 address: ";
                    if (!std::getline(std::cin, address)) return;
                    connect_Server(address, read_integer("Server port: "));
                    break;
                }
                case 2: close_Connection(); break;
                case 3: show_Send_Data_Menu(); break;
                case 4: close_Connection(); return;
                default: std::cout << "Invalid option.\n";
            }
        } catch (const std::exception& error) {
            std::cerr << "Error: " << error.what() << '\n';
            close_Connection();
        }
    }
}
void Client::show_Send_Data_Menu() {
    while (true) {
        std::cout << "\n=== Device Operations ===\n1. Create device\n2. Get device status\n3. Back\n";
        int choice = 0;
        try { choice = read_integer("Choose: "); }
        catch (const std::exception&) { return; }
        try {
            switch (choice) {
                case 1: create_device(); break;
                case 2: get_device_status(); break;
                case 3: return;
                default: std::cout << "Invalid option.\n";
            }
        } catch (const std::exception& error) {
            std::cerr << "Request failed: " << error.what() << '\n';
            close_Connection();
            return;
        }
    }
}
void Client::create_device() {
    std::string name;
    std::cout << "Device name: ";
    if (!std::getline(std::cin, name)) throw std::runtime_error("Unable to read device name.");
    send_Data({{"action", "create_device"}, {"device_name", name}});
    std::cout << receive_Data().dump(2) << '\n';
}
void Client::get_device_status() {
    std::string name;
    std::cout << "Device name: ";
    if (!std::getline(std::cin, name)) throw std::runtime_error("Unable to read device name.");
    send_Data({{"action", "get_device_status"}, {"device_name", name}});
    std::cout << receive_Data().dump(2) << '\n';
}
