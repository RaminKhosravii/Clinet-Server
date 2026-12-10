# Architecture

## System context

The project has two executable applications that share a small networking library:

- **Client** — collects user input, sends JSON requests, and displays server responses.
- **Server** — accepts a TCP connection, receives framed requests, dispatches them to the device registry, and sends JSON responses.
- **network_core** — owns socket transport and request-domain behavior.

## Request lifecycle

1. The client creates a TCP socket and connects to an IPv4 endpoint.
2. The client serializes a JSON object and appends a newline delimiter.
3. The transport sends all bytes, handling partial writes.
4. The server buffers incoming bytes until a complete newline-delimited frame is available.
5. The protocol layer validates the request and dispatches the requested device operation.
6. The server serializes the response and sends it using the same framing.
7. The client parses the response.

## Design decisions

### TCP framing

TCP is a byte stream. One send call does not correspond to one receive call. The implementation uses newline-delimited JSON frames and a bounded receive buffer. A frame larger than 1 MiB is rejected.

### Resource ownership

`TcpSocket` is a move-only RAII wrapper. Copying is disabled to prevent accidental duplicate ownership of a native socket handle. Destruction closes the owned socket.

### Platform boundary

Winsock2 is used on Windows and POSIX socket APIs are used on Unix-like systems. Platform-specific startup, shutdown, error reporting, and handle types are isolated in the transport implementation.

### Current concurrency model

The server accepts one client and handles that session before accepting another. This keeps the example small but means a slow or idle client can block other clients. Concurrent handling is a planned extension.

## Current non-goals

The current version does not implement TLS, authentication, authorization, persistence, a production connection pool, or production-grade deadlines. These must be designed and tested before deployment outside a trusted local development environment.
