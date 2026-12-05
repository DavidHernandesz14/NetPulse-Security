
# NetPulse Security — Network Monitoring & Anomaly Detection System

![C++](https://img.shields.io/badge/C++-17-00599C?style=flat-square&logo=cplusplus&logoColor=white)
![SQLite](https://img.shields.io/badge/SQLite-003B57?style=flat-square&logo=sqlite&logoColor=white)
![CMake](https://img.shields.io/badge/CMake-064F8C?style=flat-square&logo=cmake&logoColor=white)
![Cybersecurity](https://img.shields.io/badge/Cybersecurity-Network_Monitoring-CC0000?style=flat-square)
![Testing](https://img.shields.io/badge/CTest-100%25_Passed-success?style=flat-square)
![Status](https://img.shields.io/badge/Status-Locally_Implemented-success?style=flat-square)

## Project Overview

NetPulse Security is a C++ network security monitoring and anomaly detection application designed to demonstrate practical applications of systems programming, cybersecurity, algorithm design, and database management.

The application analyzes simulated network connection events, identifies potentially suspicious activity using a time-based sliding-window detection algorithm, and generates security alerts when repeated failed connections reach a configurable threshold.

A terminal-based monitoring dashboard presents network statistics, connection activity, failed connection counts, and security alerts. Network events and generated alerts are stored in a persistent SQLite database for historical record keeping.

The project follows a modular C++ architecture that separates network event simulation, anomaly detection, monitoring, and database operations.

## Project Objectives

- Develop a modular network security monitoring application using C++17.
- Implement time-based sliding-window anomaly detection.
- Identify potentially suspicious repeated connection failures.
- Utilize efficient C++ Standard Template Library data structures.
- Implement persistent storage using the SQLite3 C API.
- Develop a terminal-based security monitoring dashboard.
- Verify detection logic and database functionality through automated testing.
- Establish a foundation for future live network monitoring applications.

## Key Features

- Simulated network connection events
- Source IP address tracking
- Destination port tracking
- Successful and failed connection classification
- Sliding-window anomaly detection
- Configurable detection threshold
- Configurable detection time window
- Independent source IP tracking
- Chronological event processing
- Automated security alert generation
- Terminal-based monitoring dashboard
- Network traffic statistics
- SQLite database persistence
- Historical event and alert record counts
- Automated C++ testing with CTest
- Cross-platform CMake build configuration

## System Architecture

NetPulse follows a modular systems architecture in which individual components are responsible for network simulation, event analysis, monitoring, and persistent storage.

```text
              Network Simulator
                      |
               Network Events
                      |
                      v
             Intrusion Detector
          Sliding-Window Algorithm
                      |
              Security Alerts
                      |
          +-----------+-----------+
          |                       |
          v                       v
    Network Monitor          SQLite Database
    Terminal Dashboard       Persistent Storage
          |                       |
          v                       v
   Network Statistics       Historical Records
   Security Alerts          Events and Alerts
```

### System Workflow

1. The network simulator generates a collection of simulated connection events.
2. Each event contains a source IP address, destination port, timestamp, and connection result.
3. The intrusion detector sorts events into chronological order.
4. Failed connection attempts are grouped by source IP address.
5. The sliding-window algorithm evaluates recent failed connection attempts.
6. Security alerts are generated when the configured threshold is reached.
7. Network events and alerts are saved to the SQLite database.
8. The monitoring dashboard displays network statistics and security alerts.
9. Historical database record counts are displayed.

## Network Event Simulation

The network simulator generates a predefined collection of network connection events representing successful and failed connections.

Each network event contains the following information:

| Field | Description |
|---|---|
| Source IP | IP address associated with the connection attempt |
| Destination Port | Destination network service port |
| Timestamp | Simulated event time in seconds |
| Connection Result | Successful or failed connection attempt |

The simulation provides a controlled environment for testing detection algorithms without requiring access to live network traffic.

## Sliding-Window Anomaly Detection

The intrusion detection engine implements a time-based sliding-window algorithm.

Failed connection attempts are grouped by source IP address using an unordered map. Each source IP maintains a deque containing recent failure timestamps.

### Default Detection Configuration

| Parameter | Default Value |
|---|---|
| Failed Connection Threshold | 5 attempts |
| Detection Window | 10 seconds |
| Detection Method | Rule-based anomaly detection |
| Event Processing | Chronological order |
| Tracking Method | Independent source IP tracking |

The threshold and time window are configurable through the IntrusionDetector constructor.

### Detection Algorithm

For every failed connection event:

1. Identify the source IP address.
2. Retrieve the corresponding timestamp deque.
3. Append the current failed connection timestamp.
4. Remove timestamps outside the configured time window.
5. Evaluate the number of remaining failed attempts.
6. Generate a security alert when the count equals the configured threshold.

Successful connection events are excluded from the failed-attempt detection logic.

### Algorithm Pseudocode

```text
Sort network events chronologically

For each network event:

    If the connection was successful:
        Continue to the next event

    Retrieve failure history for the source IP

    Append the current timestamp

    Remove expired timestamps

    If failure count equals the threshold:
        Generate a security alert
```

The algorithm evaluates each source IP independently, preventing unrelated connection failures from being combined into a single detection count.

A generated security alert indicates potentially suspicious activity rather than confirmation of an actual security intrusion.

## Data Structures

NetPulse utilizes several C++ Standard Template Library data structures.

| Data Structure | Application |
|---|---|
| std::vector | Stores network events and generated security alerts |
| std::unordered_map | Associates source IP addresses with failure histories |
| std::deque | Maintains recent failed connection timestamps |
| std::map | Organizes failed connection statistics by IP address |
| std::set | Tracks unique source IP addresses |
| std::string | Stores IP addresses and alert descriptions |

The combination of unordered maps and deques supports efficient lookup and expiration of historical connection timestamps.

## Algorithm Complexity

For N network events:

| Operation | Time Complexity |
|---|---|
| Chronological event sorting | O(N log N) |
| Average source IP lookup | O(1) |
| Timestamp insertion | O(1) |
| Timestamp expiration | O(1) amortized |
| Detection processing after sorting | O(N) expected |
| Overall detection complexity | O(N log N) expected |

Each failed timestamp is inserted into and removed from its corresponding deque at most once during processing.

The initial chronological sorting operation determines the overall expected time complexity.

## Terminal Monitoring Dashboard

The monitoring component provides a structured command-line interface for reviewing network activity.

### Dashboard Information

- Total network events
- Successful connections
- Failed connections
- Unique source IP addresses
- Number of generated security alerts
- Failed connection counts grouped by IP address
- Security alert timestamps
- Persistent database record counts

### Example Application Output

```text
========================================
       NETPULSE SECURITY DASHBOARD
========================================

[ NETWORK STATISTICS ]
----------------------------------------
Total Network Events: 10
Successful Connections: 5
Failed Connections: 5
Unique Source IPs: 4
Security Alerts: 1

[ FAILED CONNECTIONS BY IP ]
----------------------------------------
10.0.0.50 -> 5 failed attempts

[ SECURITY ALERTS ]
----------------------------------------
[WARNING] 10.0.0.50 | 5 failed attempts | Time: 8s

========================================
       NETWORK ANALYSIS COMPLETE
========================================

[ DATABASE HISTORY ]
----------------------------------------
Total Saved Network Events: 10
Total Saved Security Alerts: 1

Database saved successfully!
```

The example output was obtained from executing the application using its predefined simulated network dataset and a new database.

## SQLite Database Persistence

NetPulse integrates SQLite through the native SQLite3 C API.

The database is automatically initialized when the application runs.

### Stored Information

#### Network Events

- Source IP address
- Destination port
- Event timestamp
- Connection result

#### Security Alerts

- Source IP address
- Alert timestamp
- Failed connection count
- Alert description

### Database Functionality

- Automatic database initialization
- Network event insertion
- Security alert insertion
- Persistent historical storage
- Database record counting
- Appending additional records across application executions

The application creates a local database file named:

```text
netpulse.db
```

Each execution appends additional simulated network events and security alerts to the existing database.

The generated database file is excluded from version control through the repository's existing Git ignore rules.

## Functional Verification

The application was compiled and executed successfully using its existing CMake configuration.

### Observed Simulation Results

| Metric | Result |
|---|---:|
| Total Network Events | 10 |
| Successful Connections | 5 |
| Failed Connections | 5 |
| Unique Source IPs | 4 |
| Generated Security Alerts | 1 |
| Stored Network Events | 10 |
| Stored Security Alerts | 1 |

The detector successfully identified repeated failed connections associated with the simulated source IP address 10.0.0.50.

The alert was generated at a simulated timestamp of 8 seconds when the fifth failed connection occurred.

### Functional Test Results

| Verification | Result |
|---|---|
| CMake configuration | Passed |
| C++ compilation | Passed |
| Network event simulation | Passed |
| Sliding-window detection | Passed |
| Security alert generation | Passed |
| Terminal dashboard output | Passed |
| SQLite initialization | Passed |
| Event and alert storage | Passed |

## Automated Testing

NetPulse includes automated C++ tests integrated into the CMake and CTest build system.

### Detector Test Coverage

- Normal connection activity
- Repeated failed connections
- Detection threshold behavior
- Sliding-window expiration
- Independent source IP tracking
- Chronological event processing

### Database Test Coverage

- Database initialization
- Network event storage
- Security alert storage
- Database persistence
- Appending additional records

### Automated Test Results

| Registered Test Suite | Result |
|---|---|
| DetectorTests | Passed |
| DatabaseTests | Passed |
| Total | 2/2 suites passed |

Both registered CTest suites passed successfully during project verification.

Run the automated tests using:

```bash
ctest --test-dir build --output-on-failure
```

## Technologies Used

### Systems Programming

- C++17
- C++ Standard Template Library
- Object-oriented programming
- Modular software architecture
- Exception handling

### Cybersecurity

- Network connection analysis
- Rule-based anomaly detection
- Sliding-window algorithms
- Failed connection monitoring
- Source IP tracking
- Security alert generation

### Database

- SQLite3
- Native SQLite C API
- Persistent data storage
- Database initialization and queries

### Development Tools

- Visual Studio Code
- MSYS2 UCRT64
- GCC / G++
- GDB
- CMake
- Ninja
- CTest
- Git
- GitHub

## Repository Structure

```text
NetPulse-Security/
│
├── include/
│   ├── database.h
│   ├── detector.h
│   ├── monitor.h
│   └── simulator.h
│
├── src/
│   ├── main.cpp
│   ├── database.cpp
│   ├── detector.cpp
│   ├── monitor.cpp
│   └── simulator.cpp
│
├── tests/
│   ├── test_detector.cpp
│   └── test_database.cpp
│
├── CMakeLists.txt
├── .gitignore
└── README.MD
```

### Source Code Components

| File | Responsibility |
|---|---|
| main.cpp | Coordinates application execution and module integration |
| simulator.cpp | Generates and displays simulated network events |
| detector.cpp | Implements sliding-window anomaly detection |
| monitor.cpp | Calculates statistics and displays the terminal dashboard |
| database.cpp | Handles SQLite initialization, storage, and queries |

### Header Files

The include directory contains class declarations, shared data structures, and component interfaces.

Separating header files from source implementations supports modular development and maintainability.

## Getting Started

### Requirements

- C++17-compatible compiler
- CMake 3.16 or newer
- Ninja or another supported CMake build tool
- SQLite3 development libraries
- Git (optional when downloading the repository directly)

The project was originally developed on Windows using MSYS2 UCRT64 and Visual Studio Code.

### 1. Clone the Repository

```bash
git clone https://github.com/DavidHernandesz14/NetPulse-Security.git
cd NetPulse-Security
```

Alternatively, download the repository as a ZIP file and extract its contents.

### 2. Configure the Project

```bash
cmake -S . -B build -G Ninja
```

If Ninja is unavailable, use a supported default CMake generator:

```bash
cmake -S . -B build
```

### 3. Compile the Application

```bash
cmake --build build
```

### 4. Run NetPulse Security

On Windows:

```powershell
.\build\netpulse.exe
```

On Linux or macOS:

```bash
./build/netpulse
```

The executable generates simulated network events, performs anomaly detection, displays the monitoring dashboard, and stores the results in SQLite.

Executable locations may vary when using a multi-configuration build generator.

### 5. Run Automated Tests

```bash
ctest --test-dir build --output-on-failure
```

## Application Hosting

NetPulse Security is currently implemented as a standalone, locally executed C++ application.

Unlike a traditional web-based monitoring system, the current implementation does not require a backend server, web browser, or internet connection to perform its analysis.

All network event processing, anomaly detection, database operations, and monitoring output are handled locally.

A future client-server implementation could expose security statistics through an API and provide a browser-based monitoring dashboard.

Public server hosting and web-based monitoring are not currently implemented.

## Engineering Skills Demonstrated

- C++ systems programming
- Object-oriented software design
- Modular application architecture
- Algorithm development and analysis
- Sliding-window algorithms
- Efficient data structure utilization
- Cybersecurity monitoring concepts
- Rule-based anomaly detection
- Network event processing
- SQLite database integration
- Native C API integration
- Persistent data management
- Exception handling
- CMake build configuration
- Automated software testing
- Technical documentation

## Current Limitations

- Network events are simulated rather than captured from live network traffic.
- The application processes a predefined collection of events rather than a continuous network stream.
- Detection is limited to repeated failed connection attempts.
- The detection algorithm is rule-based rather than machine-learning-based.
- Generated alerts indicate suspicious patterns but do not confirm malicious activity.
- The application does not block network connections or implement firewall rules.
- The monitoring dashboard is terminal-based rather than graphical.
- Public server deployment and REST API integration are not implemented.
- Repeated executions append the same simulated dataset unless the simulator is modified.

## Future Improvements

- Passive monitoring of authorized local network traffic
- Continuous network event streaming
- Additional configurable anomaly detection rules
- Expanded network traffic analysis
- Improved security alert management
- Historical database queries and reporting
- Graphical desktop monitoring dashboard
- REST API integration
- Browser-based security monitoring dashboard
- Configurable event simulation
- Additional automated testing
- Optional client-server architecture and cloud deployment

## Author

**David Hernandez**

Computer Engineering Student

California State Polytechnic University, Pomona

[GitHub Profile](https://github.com/DavidHernandesz14) | [LinkedIn](https://www.linkedin.com/in/david-hernandez-238b4025a/)

---

*Demonstrating practical cybersecurity concepts through C++ systems programming, algorithm design, network event analysis, and persistent data management.*
