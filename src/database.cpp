
#include "database.h"

#include <memory>
#include <stdexcept>
#include <string>


namespace {

using Statement = std::unique_ptr<
    sqlite3_stmt,
    decltype(&sqlite3_finalize)
>;

Statement prepare(
    sqlite3* connection,
    const char* sql
) {
    sqlite3_stmt* rawStatement = nullptr;

    if (sqlite3_prepare_v2(
            connection,
            sql,
            -1,
            &rawStatement,
            nullptr
        ) != SQLITE_OK) {
        throw std::runtime_error(
            sqlite3_errmsg(connection)
        );
    }

    return Statement(rawStatement, sqlite3_finalize);
}

void checkResult(
    sqlite3* connection,
    int result
) {
    if (result != SQLITE_DONE) {
        throw std::runtime_error(
            sqlite3_errmsg(connection)
        );
    }
}

} // namespace


Database::Database(const std::string& filename) {
    if (sqlite3_open(
            filename.c_str(),
            &connection
        ) != SQLITE_OK) {

        std::string error = sqlite3_errmsg(connection);
        sqlite3_close(connection);
        connection = nullptr;

        throw std::runtime_error(
            "Cannot open database: " + error
        );
    }
}


Database::~Database() {
    if (connection != nullptr) {
        sqlite3_close(connection);
    }
}


void Database::execute(const std::string& sql) {
    char* errorMessage = nullptr;

    int result = sqlite3_exec(
        connection,
        sql.c_str(),
        nullptr,
        nullptr,
        &errorMessage
    );

    if (result != SQLITE_OK) {
        std::string error = errorMessage
            ? errorMessage
            : "Unknown SQLite error";

        sqlite3_free(errorMessage);

        throw std::runtime_error(error);
    }
}


void Database::initialize() {
    execute(R"(
        CREATE TABLE IF NOT EXISTS network_events (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            source_ip TEXT NOT NULL,
            destination_port INTEGER NOT NULL,
            event_timestamp INTEGER NOT NULL,
            successful INTEGER NOT NULL
        );
    )");

    execute(R"(
        CREATE TABLE IF NOT EXISTS security_alerts (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            source_ip TEXT NOT NULL,
            alert_timestamp INTEGER NOT NULL,
            failed_attempts INTEGER NOT NULL,
            description TEXT NOT NULL
        );
    )");
}


void Database::saveEvents(
    const std::vector<NetworkEvent>& events
) {
    const char* sql = R"(
        INSERT INTO network_events (
            source_ip,
            destination_port,
            event_timestamp,
            successful
        )
        VALUES (?, ?, ?, ?);
    )";

    auto statement = prepare(connection, sql);

    execute("BEGIN TRANSACTION;");

    try {
        for (const auto& event : events) {
            sqlite3_reset(statement.get());
            sqlite3_clear_bindings(statement.get());

            sqlite3_bind_text(
                statement.get(),
                1,
                event.sourceIP.c_str(),
                -1,
                SQLITE_TRANSIENT
            );

            sqlite3_bind_int(
                statement.get(),
                2,
                event.destinationPort
            );

            sqlite3_bind_int(
                statement.get(),
                3,
                event.timestamp
            );

            sqlite3_bind_int(
                statement.get(),
                4,
                event.successful ? 1 : 0
            );

            checkResult(
                connection,
                sqlite3_step(statement.get())
            );
        }

        execute("COMMIT;");

    } catch (...) {
        execute("ROLLBACK;");
        throw;
    }
}


void Database::saveAlerts(
    const std::vector<SecurityAlert>& alerts
) {
    const char* sql = R"(
        INSERT INTO security_alerts (
            source_ip,
            alert_timestamp,
            failed_attempts,
            description
        )
        VALUES (?, ?, ?, ?);
    )";

    auto statement = prepare(connection, sql);

    execute("BEGIN TRANSACTION;");

    try {
        for (const auto& alert : alerts) {
            sqlite3_reset(statement.get());
            sqlite3_clear_bindings(statement.get());

            sqlite3_bind_text(
                statement.get(),
                1,
                alert.sourceIP.c_str(),
                -1,
                SQLITE_TRANSIENT
            );

            sqlite3_bind_int(
                statement.get(),
                2,
                alert.timestamp
            );

            sqlite3_bind_int(
                statement.get(),
                3,
                alert.failedAttempts
            );

            sqlite3_bind_text(
                statement.get(),
                4,
                alert.description.c_str(),
                -1,
                SQLITE_TRANSIENT
            );

            checkResult(
                connection,
                sqlite3_step(statement.get())
            );
        }

        execute("COMMIT;");

    } catch (...) {
        execute("ROLLBACK;");
        throw;
    }
}


int Database::countRows(
    const std::string& table
) const {
    // Only use internal, fixed table names.
    if (
        table != "network_events"
        && table != "security_alerts"
    ) {
        throw std::invalid_argument(
            "Invalid database table"
        );
    }

    const std::string sql =
        "SELECT COUNT(*) FROM " + table + ";";

    auto statement = prepare(
        connection,
        sql.c_str()
    );

    if (sqlite3_step(statement.get()) != SQLITE_ROW) {
        throw std::runtime_error(
            sqlite3_errmsg(connection)
        );
    }

    return sqlite3_column_int(
        statement.get(),
        0
    );
}


int Database::countEvents() const {
    return countRows("network_events");
}


int Database::countAlerts() const {
    return countRows("security_alerts");
}
