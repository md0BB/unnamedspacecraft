#pragma once
#include "sqlite3.h"
#include <string>
#include <vector>

struct Spacecraft {
    int id = -1;
    std::string name;
    std::string type;
    double mass = 0.0;
    double altitude = 0.0;
    double velocity = 0.0;
    std::string launchDate;
    std::string orbit;
    std::string status = "ACTIVE";

    // Кэшированные данные
    mutable double orbitalPeriod = 0.0;
    mutable bool physicsCached = false;
};

struct TelemetryData {
    int id = -1;
    int spacecraftId = -1;
    std::string timestamp;
    double altitude = 0.0;
    double velocity = 0.0;
    double temperature = 0.0;
    double battery = 0.0;
    double fuel = 0.0;
};

class Database {
private:
    sqlite3* db = nullptr;
    std::string dbName;

    bool executeSQL(const std::string& sql);
    bool executePrepared(const std::string& sql, const std::vector<std::string>& params);

public:
    Database(const std::string& dbName = "space_control.db");
    ~Database();

    bool connect();
    bool createTables();
    void close();
    bool isOpen() const { return db != nullptr; }

    // Операции с аппаратами
    bool addSpacecraft(const Spacecraft& sc);
    bool updateSpacecraftAltitude(int id, double newAltitude, double newVelocity);
    bool updateSpacecraftStatus(int id, const std::string& newStatus);
    bool deleteSpacecraft(int id);
    Spacecraft getSpacecraft(int id) const;
    std::vector<Spacecraft> getAllSpacecraft() const;
    int getSpacecraftCount() const;
    std::vector<Spacecraft> getSpacecraftByType(const std::string& type) const;
    bool isSpacecraftExists(int id) const;

    // Операции с телеметрией
    bool addTelemetry(const TelemetryData& tel);
    TelemetryData getLatestTelemetry(int spacecraftId) const;
    std::vector<TelemetryData> getTelemetryRange(int spacecraftId, const std::string& fromDate, const std::string& toDate) const;
    std::vector<TelemetryData> getAllTelemetry(int spacecraftId) const;
    bool deleteTelemetryForSpacecraft(int spacecraftId);

    // Вспомогательные методы
    std::string getLastError() const;
    bool backup(const std::string& backupPath) const;
    int getLastInsertId() const;
};