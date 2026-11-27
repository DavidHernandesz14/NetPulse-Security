
# NetPulse Security

A C++ network security monitoring and anomaly detection application that analyzes simulated network events, identifies suspicious connection patterns, and stores event history using SQLite.

## Overview

NetPulse Security is a systems programming project developed in C++17.

The application generates simulated network traffic, analyzes connection attempts using a sliding-window detection algorithm, and produces security alerts when repeated failed connections exceed a configurable threshold.

A terminal-based dashboard displays network statistics, failed connection counts, and suspicious activity alerts.

## Features

- Network event simulation
- Source IP and destination port tracking
- Sliding-window anomaly detection
- Detection of repeated failed connections
- Configurable detection threshold and time window
- Terminal-based security monitoring dashboard
- Network event and alert history stored in SQLite
- CMake build system
- Automated C++ testing with CTest

## Technologies

- C++17
- Standard Template Library (STL)
- SQLite3 C API
- CMake
- Ninja
- GCC / G++
- GDB
- Git and GitHub

## Detection Algorithm

NetPulse uses a time-based sliding-window algorithm.

The detection engine groups failed connection attempts by source IP address using an unordered map.

Each IP address maintains a deque containing recent failure timestamps.

When an event arrives, the detector removes timestamps outside the configured time window and checks whether the failure count has reached the detection threshold.

Default detection settings:

- Failure threshold: 5 attempts
- Time window: 10 seconds

The detector generates an alert when an IP first reaches the threshold.

An alert indicates potentially suspicious behavior, not confirmation of a security intrusion.

## Data Structures

- std::vector: Stores network events and alerts
- std::unordered_map: Groups failures by source IP
- std::deque: Maintains sliding-window timestamps
- std::map: Counts failed connections for reporting
- std::set: Tracks unique source IP addresses

## SQLite Persistence

NetPulse stores network events and security alerts in SQLite.

The database is created automatically when the application runs.

Each execution appends another set of simulated network events and alerts to the existing history.

The local database file is excluded from Git using .gitignore.

## Project Structure

    NetPulse/
    ├── include/
    │   ├── database.h
    │   ├── detector.h
    │   ├── monitor.h
    │   └── simulator.h
    ├── src/
    │   ├── main.cpp
    │   ├── database.cpp
    │   ├── detector.cpp
    │   ├── monitor.cpp
    │   └── simulator.cpp
    ├── tests/
    │   ├── test_detector.cpp
    │   └── test_database.cpp
    ├── CMakeLists.txt
    ├── .gitignore
    └── README.md

## Requirements

- C++17-compatible compiler
- CMake
- Ninja or another supported CMake build tool
- SQLite3 development libraries

The project was developed on Windows using MSYS2 UCRT64 and Visual Studio Code.

## Build Instructions

Configure the project:

    cmake -S . -B build -G Ninja

Build:

    cmake --build build

Run the application on Windows:

    .\build\netpulse.exe

The executable analyzes simulated network events, displays results, and saves the history to SQLite.

## Automated Tests

Run all registered test suites:

    ctest --test-dir build --output-on-failure

The test suites cover:

- Normal network traffic
- Repeated failed connections
- Detection threshold behavior
- Sliding-window expiration
- Independent source IP tracking
- Chronological processing
- Database initialization
- Event and alert storage
- Database persistence
- Appending additional records

## Limitations

NetPulse currently analyzes simulated network events.

It does not capture live packets, monitor another device, or block network connections.

The detection engine uses a configurable rule rather than machine learning.

The current interface is terminal-based rather than graphical.

## Potential Future Improvements

- Passive monitoring of authorized local traffic
- Additional detection rules
- Real-time event streaming
- Expanded security reporting
- Improved alert management

## Author

David Hernandez

Computer Engineering Student
Cal Poly Pomona
