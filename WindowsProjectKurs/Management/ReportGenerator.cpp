#include "ReportGenerator.h"
#include "UIHelper.h"
#include <iostream>
#include <iomanip>

using namespace std;

ReportGenerator::ReportGenerator(Database& database) : db(database) {}

void ReportGenerator::generateFullReport() const {
    vector<Spacecraft> spacecraft = db.getAllSpacecraft();

    cout << "\n" << string(70, '=') << endl;
    cout << "  SPACECRAFT GROUP STATUS REPORT" << endl;
    cout << string(70, '=') << endl;

    if (spacecraft.empty()) {
        cout << "\n  No registered spacecraft.\n";
    }
    else {
        for (const auto& sc : spacecraft) {
            cout << "\n  [" << sc.id << "] " << sc.name << " (" << sc.type << ")" << endl;
            cout << "     Altitude: " << fixed << setprecision(2) << sc.altitude << " km" << endl;
            cout << "     Velocity: " << fixed << setprecision(2) << sc.velocity << " km/s" << endl;
            cout << "     Status: " << sc.status << endl;

            TelemetryData tel = db.getLatestTelemetry(sc.id);
            if (tel.id != -1) {
                cout << "     Battery: " << tel.battery << "% | Fuel: " << tel.fuel << "%" << endl;
            }
        }
    }

    cout << "\n  Report generated: " << UIHelper::getCurrentTimeMSK() << " MSK" << endl;
    cout << string(70, '=') << endl;
}

void ReportGenerator::generateSpacecraftReport(int id) const {
    Spacecraft sc = db.getSpacecraft(id);
    if (sc.id == -1) {
        cout << "\n  [ERROR] Spacecraft not found!\n";
        return;
    }

    cout << "\n" << string(70, '=') << endl;
    cout << "  SPACECRAFT REPORT: " << sc.name << endl;
    cout << string(70, '=') << endl;

    cout << "  ID: " << sc.id << "\n  Type: " << sc.type << "\n  Mass: " << sc.mass << " kg\n";
    cout << "  Altitude: " << fixed << setprecision(2) << sc.altitude << " km\n";
    cout << "  Velocity: " << fixed << setprecision(2) << sc.velocity << " km/s\n";
    cout << "  Launch date: " << sc.launchDate << "\n  Status: " << sc.status << endl;
    cout << string(70, '=') << endl;
}