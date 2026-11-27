
#include "simulator.h"

#include <iostream>
#include <vector>

std::vector<NetworkEvent>
NetworkSimulator::generateEvents() {

    std::vector<NetworkEvent> events = {

        {"192.168.1.10", 443, 1, true},
        {"192.168.1.20", 80, 2, true},
        {"192.168.1.10", 443, 3, true},

        {"10.0.0.50", 22, 4, false},
        {"10.0.0.50", 22, 5, false},
        {"10.0.0.50", 22, 6, false},
        {"10.0.0.50", 22, 7, false},
        {"10.0.0.50", 22, 8, false},

        {"192.168.1.30", 443, 9, true},
        {"192.168.1.20", 80, 10, true}

    };

    return events;
}

void NetworkSimulator::displayEvents(
    const std::vector<NetworkEvent>& events
) {
    std::cout << "\n--- Network Event Log ---\n";

    for (const auto& event : events) {

        std::cout
            << "Time: " << event.timestamp << "s"
            << " | Source: " << event.sourceIP
            << " | Port: " << event.destinationPort
            << " | Result: "
            << (event.successful ? "Success" : "Failed")
            << '\n';
    }

    std::cout
        << "\nTotal Network Events: "
        << events.size()
        << '\n';
}
