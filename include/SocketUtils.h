#ifndef SOCKET_UTILS_H
#define SOCKET_UTILS_H
#include "json.hpp"
#include <string>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
using NativeSocket = SOCKET;
constexpr NativeSocket INVALID_NATIVE_SOCKET = INVALID_SOCKET;
#else
#include <netinet/in.h>
#include <sys/socket.h>
using NativeSocket = int;
constexpr NativeSocket INVALID_NATIVE_SOCKET = -1;
#endif

class TcpSocket {
public:
    TcpSocket() noexcept = default;
    explicit TcpSocket(NativeSocket handle) noexcept;
    ~TcpSocket();
    TcpSocket(const TcpSocket&) = delete;
    TcpSocket& operator=(const TcpSocket&) = delete;
    TcpSocket(TcpSocket&& other) noexcept;
    TcpSocket& operator=(TcpSocket&& other) noexcept;
    bool valid() const noexcept;
    NativeSocket native_handle() const noexcept;
    void close() noexcept;
    void connect_ipv4(const std::string& address, int port);
    void send_json(const nlohmann::json& message);
    nlohmann::json receive_json();
private:
    NativeSocket handle_{INVALID_NATIVE_SOCKET};
    std::string receive_buffer_;
};

TcpSocket create_tcp_socket();
void set_socket_reuse_address(NativeSocket socket);
void bind_and_listen(NativeSocket socket, int port, int backlog);
TcpSocket accept_tcp_connection(NativeSocket server_socket);
#endif
