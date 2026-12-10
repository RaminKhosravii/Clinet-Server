#ifndef CLIENT_H
#define CLIENT_H
#include "SocketUtils.h"
#include <string>

class Client {
public:
    Client() = default;
    void connect_Server(const std::string& server_address, int port);
    void close_Connection() noexcept;
    void send_Data(const nlohmann::json& data);
    nlohmann::json receive_Data();
    void show_Menu();
    void show_Send_Data_Menu();
    void create_device();
    void get_device_status();
private:
    TcpSocket socket_;
    bool is_connected_{false};
};
#endif
