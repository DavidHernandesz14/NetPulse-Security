
#include "detector.h"

#include <algorithm>
#include <deque>
#include <iostream>
#include <unordered_map>
#include <vector>

IntrusionDetector::IntrusionDetector(
    int threshold,
    int windowSeconds
)
    : threshold(threshold),
      windowSeconds(windowSeconds) {}


std::vector<SecurityAlert> IntrusionDetector::analyze(
    const std::vector<NetworkEvent>& events
) {
    std::vector<SecurityAlert> alerts;

    // Keep failed-connection timestamps per source IP.
    std::unordered_map<std::string, std::deque<int>>
        failedAttempts;

    // Process events in chronological order.
    std::vector<NetworkEvent> sortedEvents = events;

    std::sort(
        sortedEvents.begin(),
        sortedEvents.end(),
        [](const NetworkEvent& a, const NetworkEvent& b) {
            return a.timestamp < b.timestamp;
        }
    );

    for (const auto& event : sortedEvents) {

        if (event.successful) {
            continue;
        }

        auto& timestamps =
            failedAttempts[event.sourceIP];

        timestamps.push_back(event.timestamp);

        // Remove failed attempts outside the time window.
        while (
            !timestamps.empty()
            && event.timestamp - timestamps.front()
                > windowSeconds
        ) {
            timestamps.pop_front();
        }

        if (
            static_cast<int>(timestamps.size())
            == threshold
        ) {
            SecurityAlert alert;

            alert.sourceIP = event.sourceIP;
            alert.timestamp = event.timestamp;
            alert.failedAttempts =
                static_cast<int>(timestamps.size());

            alert.description =
                "Repeated failed connection attempts";

            alerts.push_back(alert);
        }
    }

    return alerts;
}


void IntrusionDetector::displayAlerts(
    const std::vector<SecurityAlert>& alerts
) {
    std::cout << "\n--- Security Alerts ---\n";

    if (alerts.empty()) {
        std::cout << "No suspicious activity detected.\n";
        return;
    }

    for (const auto& alert : alerts) {
        std::cout
            << "\n[WARNING] Suspicious activity detected!\n"
            << "Source IP: " << alert.sourceIP << '\n'
            << "Time: " << alert.timestamp << "s\n"
            << "Failed Attempts: "
            << alert.failedAttempts << '\n'
            << "Reason: " << alert.description << '\n';
    }

    std::cout
        << "\nTotal Security Alerts: "
        << alerts.size() << '\n';
}
