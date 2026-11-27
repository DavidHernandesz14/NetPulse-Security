
#include <exception>
#include <iostream>
#include <vector>

#include "database.h"
#include "detector.h"
#include "monitor.h"
#include "simulator.h"


int main() {
    try {
        std::cout << "================================\n";
        std::cout << "       NetPulse Security\n";
        std::cout << "================================\n";

        std::cout << "Network Monitoring System\n";
        std::cout << "Language: C++\n";
        std::cout << "Status: Running\n";

        // Generate simulated network events.
        NetworkSimulator simulator;

        std::vector<NetworkEvent> events =
            simulator.generateEvents();

        simulator.displayEvents(events);

        // Analyze events with the sliding-window detector.
        IntrusionDetector detector(5, 10);

        std::vector<SecurityAlert> alerts =
            detector.analyze(events);

        // Save analysis results to SQLite.
        Database database("netpulse.db");

        database.initialize();
        database.saveEvents(events);
        database.saveAlerts(alerts);

        // Display the monitoring dashboard.
        NetworkMonitor monitor;

        monitor.displayDashboard(events, alerts);

        // Show persistent database record counts.
        std::cout << "\n[ DATABASE HISTORY ]\n";
        std::cout << "----------------------------------------\n";

        std::cout
            << "Total Saved Network Events: "
            << database.countEvents()
            << '\n';

        std::cout
            << "Total Saved Security Alerts: "
            << database.countAlerts()
            << '\n';

        std::cout
            << "\nDatabase saved successfully!\n";

        return 0;

    } catch (const std::exception& error) {
        std::cerr
            << "NetPulse error: "
            << error.what()
            << '\n';

        return 1;
    }
}
