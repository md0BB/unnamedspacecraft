#pragma once
#include "Database.h"
#include <random>

class TelemetrySimulator {
private:
    std::mt19937 gen;
    std::uniform_real_distribution<> tempDist;
    std::uniform_real_distribution<> batteryDist;
    std::uniform_real_distribution<> fuelDist;

public:
    TelemetrySimulator();
    TelemetryData generateTelemetry(const Spacecraft& sc);
    bool updateAllTelemetry(Database& db);
};