#include "TelemetrySimulator.h"

TelemetrySimulator::TelemetrySimulator()
    : gen(std::random_device{}()),
    tempDist(-50, 50),
    batteryDist(60, 100),
    fuelDist(40, 100) {
}

TelemetryData TelemetrySimulator::generateTelemetry(const Spacecraft& sc) {
    TelemetryData tel;
    tel.spacecraftId = sc.id;
    tel.altitude = sc.altitude;
    tel.velocity = sc.velocity;
    tel.temperature = tempDist(gen);
    tel.battery = batteryDist(gen);
    tel.fuel = fuelDist(gen);
    return tel;
}

bool TelemetrySimulator::updateAllTelemetry(Database& db) {
    std::vector<Spacecraft> spacecraft = db.getAllSpacecraft();
    if (spacecraft.empty()) return false;
    for (const auto& sc : spacecraft) {
        db.addTelemetry(generateTelemetry(sc));
    }
    return true;
}