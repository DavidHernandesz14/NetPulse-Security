
#ifndef DATABASE_H
#define DATABASE_H

#include <string>
#include <vector>

#include <sqlite3.h>

#include "detector.h"
#include "simulator.h"


class Database {
public:
    explicit Database(
        const std::string& filename = "netpulse.db"
    );

    ~Database();

    // Prevent accidentally copying a database connection.
    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;

    void initialize();

    void saveEvents(
        const std::vector<NetworkEvent>& events
    );

    void saveAlerts(
        const std::vector<SecurityAlert>& alerts
    );

    int countEvents() const;
    int countAlerts() const;

private:
    sqlite3* connection = nullptr;

    void execute(const std::string& sql);
    int countRows(const std::string& table) const;
};

#endif
