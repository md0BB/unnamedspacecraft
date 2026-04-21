#include "Database.h"
#include <iostream>
#include <cstring>
#include <chrono>

#define SQLITE_ENABLE_COLUMN_METADATA 1

Database::Database(const std::string& dbName) : db(nullptr), dbName(dbName) {}

Database::~Database() {
    close();
}

bool Database::connect() {
    if (sqlite3_open(dbName.c_str(), &db) != SQLITE_OK) {
        std::cerr << "Ошибка открытия БД: " << sqlite3_errmsg(db) << std::endl;
        return false;
    }
    executeSQL("PRAGMA encoding = 'UTF-8';");
    executeSQL("PRAGMA foreign_keys = ON;");
    return true;
}

void Database::close() {
    if (db) {
        sqlite3_close(db);
        db = nullptr;
    }
}

bool Database::executeSQL(const std::string& sql) {
    char* errMsg = nullptr;
    if (sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &errMsg) != SQLITE_OK) {
        std::cerr << "SQL ошибка: " << errMsg << std::endl;
        sqlite3_free(errMsg);
        return false;
    }
    return true;
}

bool Database::executePrepared(const std::string& sql, const std::vector<std::string>& params) {
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        std::cerr << "Ошибка подготовки SQL: " << sqlite3_errmsg(db) << std::endl;
        return false;
    }

    int expectedParams = sqlite3_bind_parameter_count(stmt);
    if (static_cast<int>(params.size()) != expectedParams) {
        std::cerr << "Ошибка: неверное количество параметров! Ожидалось: "
            << expectedParams << ", получено: " << params.size() << std::endl;
        sqlite3_finalize(stmt);
        return false;
    }

    for (size_t i = 0; i < params.size(); ++i) {
        int paramIndex = static_cast<int>(i) + 1;
        if (params[i].empty() || params[i] == "NULL") {
            sqlite3_bind_null(stmt, paramIndex);
        }
        else {
            char* endptr = nullptr;
            double val = strtod(params[i].c_str(), &endptr);
            if (*endptr == '\0') {
                sqlite3_bind_double(stmt, paramIndex, val);
            }
            else {
                sqlite3_bind_text(stmt, paramIndex, params[i].c_str(), -1, SQLITE_TRANSIENT);
            }
        }
    }

    int rc = sqlite3_step(stmt);
    bool result = (rc == SQLITE_DONE || rc == SQLITE_OK);
    if (!result && rc != SQLITE_DONE && rc != SQLITE_OK) {
        std::cerr << "Ошибка выполнения запроса: " << sqlite3_errmsg(db) << std::endl;
    }

    sqlite3_finalize(stmt);
    return result;
}

bool Database::createTables() {
    std::string sqlSpacecraft = R"(
        CREATE TABLE IF NOT EXISTS spacecraft (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            name TEXT NOT NULL,
            type TEXT NOT NULL,
            mass REAL DEFAULT 0,
            altitude REAL DEFAULT 0,
            velocity REAL DEFAULT 0,
            launch_date TEXT,
            orbit TEXT,
            status TEXT DEFAULT 'ACTIVE'
        );
    )";

    std::string sqlTelemetry = R"(
        CREATE TABLE IF NOT EXISTS telemetry (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            spacecraft_id INTEGER NOT NULL,
            timestamp DATETIME DEFAULT CURRENT_TIMESTAMP,
            altitude REAL,
            velocity REAL,
            temperature REAL,
            battery REAL,
            fuel REAL,
            FOREIGN KEY (spacecraft_id) REFERENCES spacecraft(id) ON DELETE CASCADE
        );
    )";

    return executeSQL(sqlSpacecraft) && executeSQL(sqlTelemetry);
}

bool Database::addSpacecraft(const Spacecraft& sc) {
    std::string sql = "INSERT INTO spacecraft (name, type, mass, altitude, velocity, launch_date, orbit, status) "
        "VALUES (?, ?, ?, ?, ?, ?, ?, ?);";
    std::vector<std::string> params = {
        sc.name, sc.type,
        std::to_string(sc.mass),
        std::to_string(sc.altitude),
        std::to_string(sc.velocity),
        sc.launchDate, sc.orbit, sc.status
    };
    return executePrepared(sql, params);
}

bool Database::updateSpacecraftAltitude(int id, double newAltitude, double newVelocity) {
    std::string sql = "UPDATE spacecraft SET altitude = ?, velocity = ? WHERE id = ?;";
    std::vector<std::string> params = {
        std::to_string(newAltitude),
        std::to_string(newVelocity),
        std::to_string(id)
    };
    return executePrepared(sql, params);
}

bool Database::updateSpacecraftStatus(int id, const std::string& newStatus) {
    std::string sql = "UPDATE spacecraft SET status = ? WHERE id = ?;";
    std::vector<std::string> params = { newStatus, std::to_string(id) };
    return executePrepared(sql, params);
}

bool Database::deleteSpacecraft(int id) {
    return executePrepared("DELETE FROM spacecraft WHERE id = ?;", { std::to_string(id) });
}

Spacecraft Database::getSpacecraft(int id) const {
    std::string sql = "SELECT id, name, type, mass, altitude, velocity, launch_date, orbit, status "
        "FROM spacecraft WHERE id = ?;";
    sqlite3_stmt* stmt = nullptr;
    Spacecraft result;
    result.id = -1;

    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
        sqlite3_bind_int(stmt, 1, id);
        if (sqlite3_step(stmt) == SQLITE_ROW) {
            result.id = sqlite3_column_int(stmt, 0);
            result.name = (const char*)sqlite3_column_text(stmt, 1);
            result.type = (const char*)sqlite3_column_text(stmt, 2);
            result.mass = sqlite3_column_double(stmt, 3);
            result.altitude = sqlite3_column_double(stmt, 4);
            result.velocity = sqlite3_column_double(stmt, 5);
            result.launchDate = (const char*)sqlite3_column_text(stmt, 6);
            result.orbit = (const char*)sqlite3_column_text(stmt, 7);
            result.status = (const char*)sqlite3_column_text(stmt, 8);
        }
    }
    sqlite3_finalize(stmt);
    return result;
}

std::vector<Spacecraft> Database::getAllSpacecraft() const {
    std::vector<Spacecraft> result;
    std::string sql = "SELECT id, name, type, mass, altitude, velocity, launch_date, orbit, status "
        "FROM spacecraft ORDER BY id;";
    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            Spacecraft sc;
            sc.id = sqlite3_column_int(stmt, 0);
            sc.name = (const char*)sqlite3_column_text(stmt, 1);
            sc.type = (const char*)sqlite3_column_text(stmt, 2);
            sc.mass = sqlite3_column_double(stmt, 3);
            sc.altitude = sqlite3_column_double(stmt, 4);
            sc.velocity = sqlite3_column_double(stmt, 5);
            sc.launchDate = (const char*)sqlite3_column_text(stmt, 6);
            sc.orbit = (const char*)sqlite3_column_text(stmt, 7);
            sc.status = (const char*)sqlite3_column_text(stmt, 8);
            result.push_back(sc);
        }
    }
    sqlite3_finalize(stmt);
    return result;
}

int Database::getSpacecraftCount() const {
    std::string sql = "SELECT COUNT(*) FROM spacecraft;";
    sqlite3_stmt* stmt = nullptr;
    int count = 0;

    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
        if (sqlite3_step(stmt) == SQLITE_ROW) {
            count = sqlite3_column_int(stmt, 0);
        }
    }
    sqlite3_finalize(stmt);
    return count;
}

bool Database::addTelemetry(const TelemetryData& tel) {
    std::string sql = "INSERT INTO telemetry (spacecraft_id, altitude, velocity, temperature, battery, fuel) "
        "VALUES (?, ?, ?, ?, ?, ?);";
    std::vector<std::string> params = {
        std::to_string(tel.spacecraftId),
        std::to_string(tel.altitude),
        std::to_string(tel.velocity),
        std::to_string(tel.temperature),
        std::to_string(tel.battery),
        std::to_string(tel.fuel)
    };
    return executePrepared(sql, params);
}

TelemetryData Database::getLatestTelemetry(int spacecraftId) const {
    std::string sql = "SELECT id, spacecraft_id, timestamp, altitude, velocity, temperature, battery, fuel "
        "FROM telemetry WHERE spacecraft_id = ? ORDER BY timestamp DESC LIMIT 1;";
    sqlite3_stmt* stmt = nullptr;
    TelemetryData result;
    result.id = -1;

    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
        sqlite3_bind_int(stmt, 1, spacecraftId);
        if (sqlite3_step(stmt) == SQLITE_ROW) {
            result.id = sqlite3_column_int(stmt, 0);
            result.spacecraftId = sqlite3_column_int(stmt, 1);
            result.timestamp = (const char*)sqlite3_column_text(stmt, 2);
            result.altitude = sqlite3_column_double(stmt, 3);
            result.velocity = sqlite3_column_double(stmt, 4);
            result.temperature = sqlite3_column_double(stmt, 5);
            result.battery = sqlite3_column_double(stmt, 6);
            result.fuel = sqlite3_column_double(stmt, 7);
        }
    }
    sqlite3_finalize(stmt);
    return result;
}

bool Database::isSpacecraftExists(int id) const {
    std::string sql = "SELECT COUNT(*) FROM spacecraft WHERE id = ?;";
    sqlite3_stmt* stmt = nullptr;
    bool exists = false;

    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
        sqlite3_bind_int(stmt, 1, id);
        if (sqlite3_step(stmt) == SQLITE_ROW) {
            exists = (sqlite3_column_int(stmt, 0) > 0);
        }
    }
    sqlite3_finalize(stmt);
    return exists;
}

std::string Database::getLastError() const {
    return db ? sqlite3_errmsg(db) : "Database not connected";
}

int Database::getLastInsertId() const {
    return db ? static_cast<int>(sqlite3_last_insert_rowid(db)) : -1;
}

bool Database::backup(const std::string& backupPath) const {
    sqlite3* backupDb = nullptr;
    if (sqlite3_open(backupPath.c_str(), &backupDb) != SQLITE_OK) return false;
    sqlite3_backup* backup = sqlite3_backup_init(backupDb, "main", db, "main");
    if (backup) {
        sqlite3_backup_step(backup, -1);
        sqlite3_backup_finish(backup);
    }
    sqlite3_close(backupDb);
    return backup != nullptr;
}