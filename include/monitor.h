
#ifndef MONITOR_H
#define MONITOR_H

#include <vector>

#include "detector.h"
#include "simulator.h"


class NetworkMonitor {
public:
    void displayDashboard(
        const std::vector<NetworkEvent>& events,
        const std::vector<SecurityAlert>& alerts
    );
};

#endif
