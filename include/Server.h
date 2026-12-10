#ifndef SERVER_H
#define SERVER_H
#include "Protocol.h"
#include "SocketUtils.h"

class Server {
public:
    explicit Server(int port);
    void start_Accept();
    void handle_Client(TcpSocket client);
private:
    TcpSocket server_socket_;
    DeviceRegistry device_registry_;
};
#endif
