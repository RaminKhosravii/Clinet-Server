#include "SocketUtils.h"
#include <array>
#include <cerrno>
#include <cstring>
#include <stdexcept>
#include <utility>

#ifdef _WIN32
namespace {
class SocketRuntime {
public:
    SocketRuntime() {
        WSADATA data{};
        const int result = WSAStartup(MAKEWORD(2, 2), &data);
        if (result != 0) throw std::runtime_error("WSAStartup failed: " + std::to_string(result));
    }
    ~SocketRuntime() { WSACleanup(); }
};
void ensure_socket_runtime() { static SocketRuntime runtime; (void)runtime; }
std::string socket_error_message(const std::string& op) {
    return op + " failed with Winsock error " + std::to_string(WSAGetLastError());
}
} // namespace
#else
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <unistd.h>
namespace {
void ensure_socket_runtime() {}
std::string socket_error_message(const std::string& op) {
    return op + " failed: " + std::string(std::strerror(errno));
}
} // namespace
#endif

namespace {
constexpr std::size_t MAX_MESSAGE_SIZE = 1024U * 1024U;
void throw_socket_error(const std::string& op) { throw std::runtime_error(socket_error_message(op)); }
void suppress_sigpipe(const NativeSocket socket) {
#ifdef SO_NOSIGPIPE
    const int enabled = 1;
    if (::setsockopt(socket, SOL_SOCKET, SO_NOSIGPIPE, &enabled, sizeof(enabled)) != 0)
        throw_socket_error("setsockopt(SO_NOSIGPIPE)");
#else
    (void)socket;
#endif
}
}

TcpSocket::TcpSocket(const NativeSocket handle) noexcept : handle_(handle) {}
TcpSocket::~TcpSocket() { close(); }
TcpSocket::TcpSocket(TcpSocket&& other) noexcept
    : handle_(other.handle_), receive_buffer_(std::move(other.receive_buffer_)) {
    other.handle_ = INVALID_NATIVE_SOCKET;
}
TcpSocket& TcpSocket::operator=(TcpSocket&& other) noexcept {
    if (this != &other) {
        close();
        handle_ = other.handle_;
        receive_buffer_ = std::move(other.receive_buffer_);
        other.handle_ = INVALID_NATIVE_SOCKET;
    }
    return *this;
}
bool TcpSocket::valid() const noexcept { return handle_ != INVALID_NATIVE_SOCKET; }
NativeSocket TcpSocket::native_handle() const noexcept { return handle_; }

void TcpSocket::close() noexcept {
    if (!valid()) return;
#ifdef _WIN32
    ::shutdown(handle_, SD_BOTH);
    ::closesocket(handle_);
#else
    ::shutdown(handle_, SHUT_RDWR);
    ::close(handle_);
#endif
    handle_ = INVALID_NATIVE_SOCKET;
    receive_buffer_.clear();
}

TcpSocket create_tcp_socket() {
    ensure_socket_runtime();
    const NativeSocket handle = ::socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (handle == INVALID_NATIVE_SOCKET) throw_socket_error("socket");
    try {
        suppress_sigpipe(handle);
    } catch (...) {
#ifdef _WIN32
        ::closesocket(handle);
#else
        ::close(handle);
#endif
        throw;
    }
    return TcpSocket(handle);
}

void set_socket_reuse_address(const NativeSocket socket) {
    const int enabled = 1;
#ifdef _WIN32
    const int result = ::setsockopt(socket, SOL_SOCKET, SO_REUSEADDR,
        reinterpret_cast<const char*>(&enabled), sizeof(enabled));
#else
    const int result = ::setsockopt(socket, SOL_SOCKET, SO_REUSEADDR, &enabled, sizeof(enabled));
#endif
    if (result != 0) throw_socket_error("setsockopt");
}

void bind_and_listen(const NativeSocket socket, const int port, const int backlog) {
    if (port < 1 || port > 65535) throw std::invalid_argument("Port must be between 1 and 65535.");
    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_ANY);
    address.sin_port = htons(static_cast<unsigned short>(port));
    if (::bind(socket, reinterpret_cast<const sockaddr*>(&address), sizeof(address)) != 0)
        throw_socket_error("bind");
    if (::listen(socket, backlog) != 0) throw_socket_error("listen");
}

TcpSocket accept_tcp_connection(const NativeSocket server_socket) {
    sockaddr_in peer{};
#ifdef _WIN32
    int length = sizeof(peer);
#else
    socklen_t length = sizeof(peer);
#endif
    const NativeSocket accepted = ::accept(server_socket, reinterpret_cast<sockaddr*>(&peer), &length);
    if (accepted == INVALID_NATIVE_SOCKET) throw_socket_error("accept");
    try {
        suppress_sigpipe(accepted);
    } catch (...) {
#ifdef _WIN32
        ::closesocket(accepted);
#else
        ::close(accepted);
#endif
        throw;
    }
    return TcpSocket(accepted);
}

void TcpSocket::connect_ipv4(const std::string& address, const int port) {
    if (!valid()) throw std::logic_error("Socket is closed.");
    if (port < 1 || port > 65535) throw std::invalid_argument("Port must be between 1 and 65535.");
    sockaddr_in endpoint{};
    endpoint.sin_family = AF_INET;
    endpoint.sin_port = htons(static_cast<unsigned short>(port));
    if (::inet_pton(AF_INET, address.c_str(), &endpoint.sin_addr) != 1)
        throw std::invalid_argument("Invalid IPv4 address: " + address);
    if (::connect(handle_, reinterpret_cast<const sockaddr*>(&endpoint), sizeof(endpoint)) != 0)
        throw_socket_error("connect");
}

void TcpSocket::send_json(const nlohmann::json& message) {
    if (!valid()) throw std::logic_error("Socket is not connected.");
    const std::string payload = message.dump() + "\n";
    std::size_t sent_total = 0;
    while (sent_total < payload.size()) {
#ifdef _WIN32
        const int sent = ::send(handle_, payload.data() + sent_total,
            static_cast<int>(payload.size() - sent_total), 0);
#else
        const auto sent = ::send(handle_, payload.data() + sent_total, payload.size() - sent_total,
#ifdef MSG_NOSIGNAL
            MSG_NOSIGNAL
#else
            0
#endif
        );
#endif
        if (sent < 0) {
#ifndef _WIN32
            if (errno == EINTR) continue;
#endif
            throw_socket_error("send");
        }
        if (sent == 0) throw std::runtime_error("Peer closed while sending.");
        sent_total += static_cast<std::size_t>(sent);
    }
}

nlohmann::json TcpSocket::receive_json() {
    if (!valid()) throw std::logic_error("Socket is not connected.");
    std::array<char, 4096> chunk{};
    while (true) {
        const auto newline = receive_buffer_.find('\n');
        if (newline != std::string::npos) {
            const std::string line = receive_buffer_.substr(0, newline);
            receive_buffer_.erase(0, newline + 1);
            if (line.empty()) throw std::runtime_error("Empty protocol message.");
            return nlohmann::json::parse(line);
        }
        if (receive_buffer_.size() >= MAX_MESSAGE_SIZE)
            throw std::runtime_error("Incoming message exceeds 1 MiB.");
#ifdef _WIN32
        const int received = ::recv(handle_, chunk.data(), static_cast<int>(chunk.size()), 0);
#else
        const auto received = ::recv(handle_, chunk.data(), chunk.size(), 0);
#endif
        if (received < 0) {
#ifndef _WIN32
            if (errno == EINTR) continue;
#endif
            throw_socket_error("recv");
        }
        if (received == 0) throw std::runtime_error("Peer closed the connection.");
        receive_buffer_.append(chunk.data(), static_cast<std::size_t>(received));
        const auto frame_end = receive_buffer_.find('\n');
        if ((frame_end == std::string::npos && receive_buffer_.size() > MAX_MESSAGE_SIZE) ||
            (frame_end != std::string::npos && frame_end > MAX_MESSAGE_SIZE)) {
            throw std::runtime_error("Incoming message exceeds 1 MiB.");
        }
    }
}
