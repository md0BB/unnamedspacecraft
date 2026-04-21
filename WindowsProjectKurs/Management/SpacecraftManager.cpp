#include "SpacecraftManager.h"
#include "UIHelper.h"
#include <iostream>
#include <iomanip>
#include <regex>

using namespace std;

SpacecraftManager::SpacecraftManager(Database& database)
    : db(database), spacecraftCache(), cacheValid(false),
    physicsCalculator(make_unique<PhysicsCalculator>()) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
}

Spacecraft SpacecraftManager::inputSpacecraftData() {
    Spacecraft sc;
    cin.ignore();

    cout << "\n  ENTER SPACECRAFT DATA:\n";
    cout << "  Name: ";
    getline(cin, sc.name);
    cout << "  Type: ";
    getline(cin, sc.type);
    cout << "  Mass (kg): ";
    cin >> sc.mass;
    cout << "  Altitude (km): ";
    cin >> sc.altitude;

    if (sc.altitude <= 0) throw invalid_argument("Altitude must be positive!");
    if (sc.mass <= 0) throw invalid_argument("Mass must be positive!");

    sc.velocity = physicsCalculator->calculateOrbitalVelocity(sc.altitude);
    sc.orbitalPeriod = physicsCalculator->calculateOrbitalPeriod(sc.altitude);

    cout << "  Calculated velocity: " << fixed << setprecision(2) << sc.velocity << " km/s\n";

    cout << "  Launch Date (YYYY-MM-DD): ";
    cin >> sc.launchDate;

    if (!isValidDate(sc.launchDate)) {
        throw invalid_argument("Invalid date format! Use YYYY-MM-DD");
    }

    int orbitType = determineOrbitType(sc.altitude);
    sc.orbit = (orbitType == 0) ? "LEO" : (orbitType == 1) ? "MEO" : "GEO";
    sc.status = "ACTIVE";

    return sc;
}

bool SpacecraftManager::addNewSpacecraft() {
    try {
        Spacecraft sc = inputSpacecraftData();
        if (db.addSpacecraft(sc)) {
            cout << "\n  [OK] Spacecraft successfully added!\n";
            cacheValid = false;
            return true;
        }
        return false;
    }
    catch (const exception& e) {
        cout << "\n  [ERROR] " << e.what() << '\n';
        return false;
    }
}

bool SpacecraftManager::deleteSpacecraft() {
    ensureCacheValid();
    if (spacecraftCache.empty()) {
        cout << "\n  No spacecraft to delete.\n";
        return false;
    }

    showAllSpacecraft();
    int id;
    cout << "\n  Enter spacecraft ID to delete: ";
    cin >> id;

    Spacecraft sc = db.getSpacecraft(id);
    if (sc.id == -1) {
        cout << "\n  [ERROR] Spacecraft ID " << id << " not found!\n";
        return false;
    }

    cout << "\n  Are you sure you want to delete \"" << sc.name << "\"? (1-Yes, 0-No): ";
    int confirm;
    cin >> confirm;

    if (confirm == 1 && db.deleteSpacecraft(id)) {
        cout << "\n  [OK] Spacecraft \"" << sc.name << "\" successfully deleted!\n";
        cacheValid = false;
        return true;
    }
    return false;
}

void SpacecraftManager::showAllSpacecraft() const {
    vector<Spacecraft> spacecraft = db.getAllSpacecraft();
    if (spacecraft.empty()) {
        cout << "\n  No spacecraft registered.\n";
        return;
    }

    cout << "\n";
    for (const auto& sc : spacecraft) {
        cout << "  ID: " << sc.id
            << " | Name: " << sc.name
            << " | Type: " << sc.type
            << " | Mass: " << sc.mass << " kg"
            << " | Alt: " << fixed << setprecision(2) << sc.altitude << " km"
            << " | Vel: " << fixed << setprecision(2) << sc.velocity << " km/s"
            << " | Status: " << sc.status << endl;
    }
    cout << endl;
}

void SpacecraftManager::showSpacecraftDetails(int id) const {
    Spacecraft sc = db.getSpacecraft(id);
    if (sc.id == -1) {
        cout << "\n  [ERROR] Spacecraft not found!\n";
        return;
    }

    cout << "\n  SPACECRAFT DETAILS\n";
    cout << "  -----------------\n";
    cout << "  ID: " << sc.id << '\n';
    cout << "  Name: " << sc.name << '\n';
    cout << "  Type: " << sc.type << '\n';
    cout << "  Mass: " << sc.mass << " kg\n";
    cout << "  Altitude: " << fixed << setprecision(2) << sc.altitude << " km\n";
    cout << "  Velocity: " << fixed << setprecision(2) << sc.velocity << " km/s\n";
    cout << "  Launch date: " << sc.launchDate << '\n';
    cout << "  Status: " << sc.status << '\n';
}

bool SpacecraftManager::updateSpacecraftOrbit(int id, double newAltitude) {
    if (newAltitude <= 0) return false;
    Spacecraft sc = db.getSpacecraft(id);
    if (sc.id == -1) return false;

    double newVelocity = physicsCalculator->calculateOrbitalVelocity(newAltitude);
    if (db.updateSpacecraftAltitude(id, newAltitude, newVelocity)) {
        cacheValid = false;
        return true;
    }
    return false;
}

int SpacecraftManager::getSpacecraftCount() const {
    ensureCacheValid();
    return static_cast<int>(spacecraftCache.size());
}

void SpacecraftManager::refreshSpacecraftList() {
    spacecraftCache = db.getAllSpacecraft();
    cacheValid = true;
}

int SpacecraftManager::determineOrbitType(double altitude) const {
    if (altitude < 2000) return 0;
    if (altitude < 35786) return 1;
    return 2;
}

bool SpacecraftManager::isValidDate(const string& date) const {
    return regex_match(date, regex(R"(\d{4}-\d{2}-\d{2})"));
}

void SpacecraftManager::ensureCacheValid() const {
    if (!cacheValid) {
        const_cast<SpacecraftManager*>(this)->refreshSpacecraftList();
    }
}