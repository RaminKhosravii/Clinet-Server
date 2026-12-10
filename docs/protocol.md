# JSON protocol

Transport: IPv4 TCP. TCP is a byte stream, so every JSON document ends with one line-feed byte (\\n). Receivers buffer until a complete line arrives. Messages are limited to 1 MiB.

## Create device
Request:
```json
{"action":"create_device","device_name":"sensor-01"}
```
Success:
```json
{"ok":true,"message":"Device created successfully.","device_name":"sensor-01"}
```

## Get device status
Request:
```json
{"action":"get_device_status","device_name":"sensor-01"}
```
Success:
```json
{"ok":true,"device_name":"sensor-01","status":"operational"}
```

## Errors
```json
{"ok":false,"error":"Device not found."}
```
Device names must contain 1-64 printable bytes. Device state is held in memory and is lost when the server exits.
