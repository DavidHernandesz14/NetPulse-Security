
#include <cassert>
#include <iostream>
#include <vector>

#include "detector.h"
#include "simulator.h"


void test_normal_traffic() {
    IntrusionDetector detector(5, 10);

    std::vector<NetworkEvent> events = {
        {"192.168.1.10", 443, 1, true},
        {"192.168.1.20", 80, 2, true},
        {"192.168.1.30", 443, 3, true}
    };

    auto alerts = detector.analyze(events);

    assert(alerts.empty());

    std::cout << "[PASS] Normal traffic\n";
}


void test_repeated_failures() {
    IntrusionDetector detector(5, 10);

    std::vector<NetworkEvent> events = {
        {"10.0.0.50", 22, 1, false},
        {"10.0.0.50", 22, 2, false},
        {"10.0.0.50", 22, 3, false},
        {"10.0.0.50", 22, 4, false},
        {"10.0.0.50", 22, 5, false}
    };

    auto alerts = detector.analyze(events);

    assert(alerts.size() == 1);
    assert(alerts[0].sourceIP == "10.0.0.50");
    assert(alerts[0].failedAttempts == 5);

    std::cout << "[PASS] Repeated failures\n";
}


void test_below_threshold() {
    IntrusionDetector detector(5, 10);

    std::vector<NetworkEvent> events = {
        {"10.0.0.50", 22, 1, false},
        {"10.0.0.50", 22, 2, false},
        {"10.0.0.50", 22, 3, false},
        {"10.0.0.50", 22, 4, false}
    };

    auto alerts = detector.analyze(events);

    assert(alerts.empty());

    std::cout << "[PASS] Below threshold\n";
}


void test_failures_outside_window() {
    IntrusionDetector detector(5, 10);

    std::vector<NetworkEvent> events = {
        {"10.0.0.50", 22, 1, false},
        {"10.0.0.50", 22, 20, false},
        {"10.0.0.50", 22, 40, false},
        {"10.0.0.50", 22, 60, false},
        {"10.0.0.50", 22, 80, false}
    };

    auto alerts = detector.analyze(events);

    assert(alerts.empty());

    std::cout << "[PASS] Failures outside window\n";
}


void test_separate_source_ips() {
    IntrusionDetector detector(5, 10);

    std::vector<NetworkEvent> events = {
        {"10.0.0.10", 22, 1, false},
        {"10.0.0.20", 22, 2, false},
        {"10.0.0.10", 22, 3, false},
        {"10.0.0.20", 22, 4, false},
        {"10.0.0.10", 22, 5, false},
        {"10.0.0.20", 22, 6, false}
    };

    auto alerts = detector.analyze(events);

    assert(alerts.empty());

    std::cout << "[PASS] Separate source IPs\n";
}


void test_unsorted_events() {
    IntrusionDetector detector(5, 10);

    std::vector<NetworkEvent> events = {
        {"10.0.0.50", 22, 5, false},
        {"10.0.0.50", 22, 2, false},
        {"10.0.0.50", 22, 4, false},
        {"10.0.0.50", 22, 1, false},
        {"10.0.0.50", 22, 3, false}
    };

    auto alerts = detector.analyze(events);

    assert(alerts.size() == 1);
    assert(alerts[0].timestamp == 5);

    std::cout << "[PASS] Unsorted events\n";
}


int main() {
    std::cout << "============================\n";
    std::cout << "   NetPulse Detector Tests\n";
    std::cout << "============================\n\n";

    test_normal_traffic();
    test_repeated_failures();
    test_below_threshold();
    test_failures_outside_window();
    test_separate_source_ips();
    test_unsorted_events();

    std::cout << "\nAll 6 tests passed!\n";

    return 0;
}
