
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "database.h"
#include "detector.h"
#include "simulator.h"


void verify(bool condition, const std::string& message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}


int main() {
    const std::string filename = "netpulse_test.db";

    try {
        // Always begin with a fresh test database.
        std::filesystem::remove(filename);

        // Test 1: Database initialization.
        {
            Database db(filename);
            db.initialize();

            verify(
                db.countEvents() == 0,
                "New database should have zero events"
            );

            verify(
                db.countAlerts() == 0,
                "New database should have zero alerts"
            );

            std::cout
                << "[PASS] Database initialization\n";
        }

        // Test 2: Save network events and security alerts.
        {
            Database db(filename);
            db.initialize();

            std::vector<NetworkEvent> events = {
                {"192.168.1.10", 443, 1, true},
                {"10.0.0.50", 22, 2, false}
            };

            std::vector<SecurityAlert> alerts = {
                {
                    "10.0.0.50",
                    2,
                    5,
                    "Repeated failed connection attempts"
                }
            };

            db.saveEvents(events);
            db.saveAlerts(alerts);

            verify(
                db.countEvents() == 2,
                "Expected two saved events"
            );

            verify(
                db.countAlerts() == 1,
                "Expected one saved alert"
            );

            std::cout
                << "[PASS] Event and alert storage\n";
        }

        // Test 3: Data must survive closing the database.
        {
            Database db(filename);
            db.initialize();

            verify(
                db.countEvents() == 2,
                "Events did not persist"
            );

            verify(
                db.countAlerts() == 1,
                "Alerts did not persist"
            );

            std::cout
                << "[PASS] Database persistence\n";
        }

        // Test 4: New records should be appended.
        {
            Database db(filename);
            db.initialize();

            std::vector<NetworkEvent> moreEvents = {
                {"192.168.1.20", 80, 3, true}
            };

            db.saveEvents(moreEvents);

            verify(
                db.countEvents() == 3,
                "Expected three total events"
            );

            std::cout
                << "[PASS] Additional event storage\n";
        }

        // Remove the test database.
        std::filesystem::remove(filename);

        std::cout
            << "\nAll 4 database tests passed!\n";

        return 0;

    } catch (const std::exception& error) {
        std::cerr
            << "[FAIL] " << error.what()
            << '\n';

        return 1;
    }
}
