#include "Server.h"
#include <iostream>
#include <utility>

Server::Server(const int port) {
    server_socket_ = create_tcp_socket();
    set_socket_reuse_address(server_socket_.native_handle());
    bind_and_listen(server_socket_.native_handle(), port, 16);
    std::cout << "Server listening on 0.0.0.0:" << port << ".\n";
}
void Server::start_Accept() {
    std::cout << "Waiting for clients. Press Ctrl+C to stop.\n";
    while (true) {
        TcpSocket client = accept_tcp_connection(server_socket_.native_handle());
        std::cout << "Client connected.\n";
        handle_Client(std::move(client));
    }
}
void Server::handle_Client(TcpSocket client) {
    while (client.valid()) {
        try {
            const auto request = client.receive_json();
            client.send_json(device_registry_.process_request(request));
        } catch (const nlohmann::json::exception& error) {
            try { client.send_json({{"ok", false}, {"error", "Invalid JSON request."}}); }
            catch (const std::exception&) {}
            std::cerr << "Malformed JSON: " << error.what() << '\n';
        } catch (const std::exception& error) {
            std::cout << "Client session ended: " << error.what() << '\n';
            break;
        }
    }
    client.close();
    std::cout << "Client disconnected.\n";
}
