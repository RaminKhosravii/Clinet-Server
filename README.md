<div align="center">

<img src="assets/banner.svg" alt="Client Server — C++ networking project" width="100%">

# Client-Server

### A cross-platform TCP networking project built with modern C++17.

<p>
  <a href="https://github.com/RaminKhosravii/Clinet-Server/actions/workflows/ci.yml"><img src="https://img.shields.io/github/actions/workflow/status/RaminKhosravii/Clinet-Server/ci.yml?branch=refactor%2Fprofessional-client-server&style=for-the-badge&label=CI" alt="CI status"></a>
  <img src="https://img.shields.io/badge/C%2B%2B-17-7B61FF?style=for-the-badge&logo=c%2B%2B&logoColor=white" alt="C++17">
  <img src="https://img.shields.io/badge/Platform-Windows%20%7C%20Linux%20%7C%20macOS-25213A?style=for-the-badge" alt="Platforms">
  <img src="https://img.shields.io/badge/Build-CMake-7B61FF?style=for-the-badge&logo=cmake&logoColor=white" alt="CMake">
</p>

<p>
  <a href="#overview">Overview</a> · <a href="#features">Features</a> · <a href="#quick-start">Quick Start</a> · <a href="docs/architecture.md">Architecture</a> · <a href="docs/protocol.md">Protocol</a> · <a href="#contributing">Contributing</a>
</p>

**A clean foundation for learning and extending TCP client-server systems.**

</div>

---

## Overview

Client-Server is a compact C++17 networking project demonstrating how a TCP client and server communicate through a structured JSON protocol.

The repository is organized around a small networking core, explicit socket ownership, bounded message framing, and independently buildable client and server applications. It is designed as an educational engineering project that can be extended incrementally.

> **Project status:** Active development · Educational reference implementation  
> **Production note:** The current protocol is plaintext, unauthenticated, and the server processes clients sequentially. It is not intended for deployment on untrusted networks.

## Features

| Area | Capabilities |
|---|---|
| Networking | IPv4 TCP sockets on Windows, Linux, and macOS |
| Transport | Newline-delimited JSON framing over TCP |
| Reliability | Complete-send loop, buffered receive, bounded message size |
| Resource safety | RAII socket ownership and move semantics |
| Application | Device registration and status requests |
| Build | CMake, C++17, compiler warning flags |
| Quality | Protocol tests and cross-platform GitHub Actions workflow |

## Architecture

```mermaid
flowchart LR
    subgraph CLIENT["Client application"]
        CLI["CLI"] --> API["Client API"]
    end
    subgraph CORE["Networking core"]
        SOCKET_A["TCP Socket"]
        PROTOCOL["JSON Protocol"]
    end
    subgraph SERVER["Server application"]
        ACCEPT["TCP Listener"] --> HANDLER["Client Handler"]
        HANDLER --> REGISTRY["Device Registry"]
    end
    API --> SOCKET_A
    SOCKET_A <-->|"TCP · newline-delimited JSON"| HANDLER
    PROTOCOL --- SOCKET_A
```

The server currently accepts one client and handles that session before accepting another. See the [architecture notes](docs/architecture.md) for component responsibilities, constraints, and planned evolution.

## Technology Stack

- **Language:** C++17
- **Build system:** CMake 3.16+
- **Transport:** TCP / IPv4
- **Message format:** JSON (vendored nlohmann/json single-header distribution)
- **Platform APIs:** Winsock2 on Windows; POSIX sockets on Linux and macOS
- **Testing:** CTest

## Quick Start

### Requirements

- CMake 3.16 or newer
- A C++17 compiler: Visual Studio 2019+ (MSVC), GCC, Clang, or Apple Clang
- Git

The JSON dependency is included in the repository; no package download is required for it.

### 1. Clone

```bash
git clone https://github.com/RaminKhosravii/Clinet-Server.git
cd Clinet-Server
git switch refactor/professional-client-server
```

### 2. Configure and build

**Linux / macOS**

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

**Windows PowerShell**

```powershell
cmake -S . -B build
cmake --build build --config Release --parallel
```

### 3. Run the server

Linux / macOS:

```bash
./build/server
```

Windows (Visual Studio generator):

```powershell
.\build\Release\server.exe
```

The default listening port is `12345`. A custom port can be supplied:

```bash
./build/server 15000
```

### 4. Run the client

Open a second terminal:

Linux / macOS:

```bash
./build/client
```

Windows (Visual Studio generator):

```powershell
.\build\Release\client.exe
```

Connect to `127.0.0.1` when both applications run on the same computer. For another machine, use the server machine's reachable IPv4 address and ensure the port is allowed by its firewall.

## Available Operations

| Action | Request purpose |
|---|---|
| `create_device` | Register a device name in the server's in-memory registry |
| `get_device_status` | Retrieve the status of a registered device |

The wire format, request examples, validation rules, and error responses are documented in the [Protocol Reference](docs/protocol.md).

## Testing

Run the test suite after building:

```bash
ctest --test-dir build --output-on-failure
```

On Windows with a multi-configuration generator:

```powershell
ctest --test-dir build -C Release --output-on-failure
```

GitHub Actions is configured to build and run tests on Ubuntu, Windows, and macOS. Review results in the [Actions tab](https://github.com/RaminKhosravii/Clinet-Server/actions).

## Repository Structure

```text
.
├── .github/
│   ├── ISSUE_TEMPLATE/
│   ├── workflows/
│   └── pull_request_template.md
├── assets/
│   ├── banner.svg
│   └── logo.svg
├── docs/
│   ├── architecture.md
│   └── protocol.md
├── include/
│   ├── Client.h
│   ├── Protocol.h
│   ├── Server.h
│   ├── SocketUtils.h
│   └── nlohmann/
├── src/
├── tests/
├── CMakeLists.txt
├── CONTRIBUTING.md
├── README.md
└── SECURITY.md
```

## Security & Limitations

This project is a learning-oriented TCP example. The current implementation has important limitations:

- Traffic is not encrypted (no TLS).
- There is no client authentication or authorization.
- The server handles client sessions sequentially.
- Device data is stored in memory and is lost when the process exits.
- Connection and read operations do not yet implement production-grade timeout and resource policies.

Do not transmit credentials, personal data, or other secrets. Do not expose the service to untrusted networks. Review [SECURITY.md](SECURITY.md) before experimenting beyond localhost.

## Roadmap

- [x] Cross-platform TCP socket abstraction
- [x] RAII-based socket lifecycle
- [x] Newline-delimited JSON message framing
- [x] Basic device operations
- [x] CMake build and protocol tests
- [x] Cross-platform CI workflow
- [ ] Concurrent client handling
- [ ] Connection limits and configurable timeouts
- [ ] Graceful server shutdown
- [ ] Structured logging and configuration
- [ ] TLS and client authentication
- [ ] Integration and load testing

Roadmap items are planned work, not claims about current capabilities.

## Contributing

Contributions, bug reports, and focused improvements are welcome. Please read [CONTRIBUTING.md](CONTRIBUTING.md) before opening a pull request.

For security-sensitive reports, follow the private reporting guidance in [SECURITY.md](SECURITY.md).

## License

No project-level license has been selected yet. Until a license is added, no general permission to use, modify, or redistribute this repository should be assumed. The vendored nlohmann/json dependency retains its own license and notices.

---

<div align="center">

**Built with C++ · Designed for learning network engineering**

<sub>Maintained by <a href="https://github.com/RaminKhosravii">Ramin Khosravi</a></sub>

</div>
