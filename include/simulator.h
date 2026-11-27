
#ifndef SIMULATOR_H
#define SIMULATOR_H

#include <string>
#include <vector>

// Represents one simulated network connection.
struct NetworkEvent {
    std::string sourceIP;
    int destinationPort;
    int timestamp;
    bool successful;
};

class NetworkSimulator {
public:
    std::vector<NetworkEvent> generateEvents();

    void displayEvents(
        const std::vector<NetworkEvent>& events
    );
};

#endif
