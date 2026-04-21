#pragma once
#include "Database.h"
#include "PhysicsCalculator.h"
#include <memory>
#include <vector>

class SpacecraftManager {
private:
    Database& db;
    mutable std::vector<Spacecraft> spacecraftCache;
    mutable bool cacheValid;
    std::unique_ptr<PhysicsCalculator> physicsCalculator;

    void refreshSpacecraftList();
    void ensureCacheValid() const;
    Spacecraft inputSpacecraftData();
    int determineOrbitType(double altitude) const;
    bool isValidDate(const std::string& date) const;

public:
    SpacecraftManager(Database& database);

    bool addNewSpacecraft();
    bool deleteSpacecraft();
    void showAllSpacecraft() const;
    void showSpacecraftDetails(int id) const;
    bool updateSpacecraftOrbit(int id, double newAltitude);
    int getSpacecraftCount() const;
};