
#include "monitor.h"

#include <iostream>
#include <map>
#include <set>
#include <string>


void NetworkMonitor::displayDashboard(
    const std::vector<NetworkEvent>& events,
    const std::vector<SecurityAlert>& alerts
) {
    int successfulConnections = 0;
    int failedConnections = 0;

    std::set<std::string> uniqueIPs;
    std::map<std::string, int> failuresByIP;

    // Calculate network traffic statistics.
    for (const auto& event : events) {
        uniqueIPs.insert(event.sourceIP);

        if (event.successful) {
            successfulConnections++;
        } else {
            failedConnections++;
            failuresByIP[event.sourceIP]++;
        }
    }

    std::cout << "\n";
    std::cout << "========================================\n";
    std::cout << "       NETPULSE SECURITY DASHBOARD      \n";
    std::cout << "========================================\n";

    std::cout << "\n[ NETWORK STATISTICS ]\n";
    std::cout << "----------------------------------------\n";

    std::cout << "Total Network Events: "
              << events.size() << "\n";

    std::cout << "Successful Connections: "
              << successfulConnections << "\n";

    std::cout << "Failed Connections: "
              << failedConnections << "\n";

    std::cout << "Unique Source IPs: "
              << uniqueIPs.size() << "\n";

    std::cout << "Security Alerts: "
              << alerts.size() << "\n";

    std::cout << "\n[ FAILED CONNECTIONS BY IP ]\n";
    std::cout << "----------------------------------------\n";

    if (failuresByIP.empty()) {
        std::cout << "No failed connections recorded.\n";
    } else {
        for (const auto& entry : failuresByIP) {
            std::cout << entry.first
                      << " -> "
                      << entry.second
                      << " failed attempts\n";
        }
    }

    std::cout << "\n[ SECURITY ALERTS ]\n";
    std::cout << "----------------------------------------\n";

    if (alerts.empty()) {
        std::cout << "No suspicious activity detected.\n";
    } else {
        for (const auto& alert : alerts) {
            std::cout
                << "[WARNING] " << alert.sourceIP
                << " | " << alert.failedAttempts
                << " failed attempts"
                << " | Time: " << alert.timestamp
                << "s\n";
        }
    }

    std::cout << "\n========================================\n";
    std::cout << "       NETWORK ANALYSIS COMPLETE        \n";
    std::cout << "========================================\n";
}
