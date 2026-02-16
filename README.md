# UDP Event Alert System

A C++ client-server application that sends and processes real-time event alerts over UDP using socket programming.

## Overview

This system demonstrates client-server architecture using UDP (User Datagram Protocol). The client sends structured event data to the server, and the server processes each event, evaluates conditions (date matching, time checks), and returns meaningful responses — not just echoed text. Both ends perform real work.

## Features

- **Birthday Alerts** — Send a name and date. Server checks if today is the birthday and triggers a celebration with ASCII confetti, or calculates days remaining.
- **Reminders** — Set a reminder with an hour and message. Server checks current time and alerts if the reminder is due.
- **Server Status** — Query the server for current time and system status with time-of-day awareness.
- **Countdown** — Track days until an upcoming event. Server triggers an alert if the event is today.
- **Graceful Shutdown** — Client can send a shutdown command to cleanly close the server.

## Tech

- **Language:** C++
- **Networking:** UDP sockets (Winsock2)
- **Platform:** Windows
- **Compiler:** GCC (MinGW-w64)

## Build
```bash
g++ -o server.exe server.cpp -lws2_32
g++ -o client.exe client.cpp -lws2_32
```

## Run

1. Open two terminal windows
2. In the first: `.\server.exe`
3. In the second: `.\client.exe`
4. Select an option from the client menu

## Concepts

- UDP socket programming (socket creation, binding, sendto/recvfrom)
- Client-server architecture
- Structured message parsing (EVENT_TYPE|DATA format)
- Real-time event processing with date/time evaluation
- Error handling and input validation
- Modular code design

## Author

Jessie Argueta