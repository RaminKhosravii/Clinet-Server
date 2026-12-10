# Security Policy

## Scope
This is an educational TCP/JSON example. It does not provide TLS, authentication, authorization, or protection against network eavesdropping. Do not transmit sensitive data or expose it to untrusted networks. The server handles clients sequentially and keeps device state in memory.

## Reporting
Do not publish exploit details in a public issue. Use GitHub's private vulnerability reporting feature if enabled. Include the affected commit, impact, reproduction steps, and a suggested mitigation.

## Production hardening
A production deployment needs encrypted and authenticated transport, authorization, connection and request limits, timeouts, structured audit logging, graceful shutdown, and security-focused integration tests.
