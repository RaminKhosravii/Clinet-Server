# Client-Server

A cross-platform C++17 TCP client-server example. The client and server exchange newline-delimited JSON messages over TCP.

> **Status:** Educational reference implementation, not a production-ready network service.

## Features
- IPv4 TCP communication on Windows (Winsock2), Linux, and macOS.
- Newline-delimited JSON framing; TCP packet boundaries are never treated as message boundaries.
- Complete-send handling, bounded message reception (1 MiB), and RAII socket ownership.
- Device registration and status requests.
- CMake build and CTest protocol tests.

## Architecture

```text
Client CLI -> Client API -> TcpSocket <== TCP / JSON ==> TcpSocket -> Server -> DeviceRegistry
                         \___________ network_core ___________/
```

The server currently handles clients sequentially. TLS, authentication, persistent storage, and concurrent client handling are intentionally outside this version's scope.

## Requirements
- CMake 3.16+
- C++17 compiler (GCC, Clang, or Visual Studio)
- Windows, Linux, or macOS

The JSON single-header dependency is vendored at include/json.hpp; no network download is needed.

## Build

Linux / macOS:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

Windows PowerShell:
```powershell
cmake -S . -B build
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
```

## Run

Start the server:
```bash
./build/server
```
Default port: 12345. You may pass a custom port: ./build/server 15000.

Start the client in another terminal:
```bash
./build/client
```
Use 127.0.0.1 when both programs run on the same machine.

## Protocol
Each message is one UTF-8 JSON document followed by a newline. See [docs/protocol.md](docs/protocol.md).

Actions:
- create_device: registers a device name in the server's in-memory registry.
- get_device_status: returns the status of a registered device.

## Layout
- include/: public interfaces, socket abstraction, protocol, vendored JSON header
- src/: client, server, transport implementation, and entry points
- tests/: protocol unit tests
- docs/: wire protocol
- .github/workflows/: cross-platform CI

## Security
The protocol is plaintext and unauthenticated. Do not send secrets or expose the server to the public internet. Production use requires TLS, authentication, authorization, connection limits, timeouts, structured logging, and security-focused integration tests. See [SECURITY.md](SECURITY.md).

## Contributing
See [CONTRIBUTING.md](CONTRIBUTING.md). Add tests for behavior changes and run the CMake build and CTest suite before submitting a pull request.

## License
No project-level license has been selected. Until one is added, this repository has no explicit open-source license grant. The vendored JSON dependency retains its own license and notices.
