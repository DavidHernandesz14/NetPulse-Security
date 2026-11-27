
#ifndef DETECTOR_H
#define DETECTOR_H

#include <string>
#include <vector>

#include "simulator.h"

struct SecurityAlert {
    std::string sourceIP;
    int timestamp;
    int failedAttempts;
    std::string description;
};

class IntrusionDetector {
public:
    IntrusionDetector(
        int threshold = 5,
        int windowSeconds = 10
    );

    std::vector<SecurityAlert> analyze(
        const std::vector<NetworkEvent>& events
    );

    void displayAlerts(
        const std::vector<SecurityAlert>& alerts
    );

private:
    int threshold;
    int windowSeconds;
};

#endif
