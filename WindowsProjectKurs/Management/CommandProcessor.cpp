#include "CommandProcessor.h"
#include "UIHelper.h"
#include <iostream>
#include <iomanip>

using namespace std;

CommandProcessor::CommandProcessor(Database& database) : db(database) {}

void CommandProcessor::showAvailableCommands() const {
    cout << "\n  Available commands:\n";
    cout << "    1. Deploy solar panels\n";
    cout << "    2. Enable thermal control\n";
    cout << "    3. Power saving mode\n";
    cout << "    4. Take photo\n";
    cout << "    5. System check\n";
    cout << "    6. Orbit correction\n";
}

bool CommandProcessor::sendCommand(int spacecraftId, int commandCode) {
    Spacecraft sc = db.getSpacecraft(spacecraftId);
    if (sc.id == -1) {
        cout << "\n  [ERROR] Spacecraft not found!\n";
        return false;
    }

    if (commandCode == 6) {
        double newAltitude;
        cout << "\n  Enter new orbit altitude (km): ";
        cin >> newAltitude;
        double newVelocity = physics.calculateOrbitalVelocity(newAltitude);
        if (db.updateSpacecraftAltitude(spacecraftId, newAltitude, newVelocity)) {
            cout << "\n  [OK] Orbit corrected!\n";
            return true;
        }
        return false;
    }

    const char* names[] = { "", "Deploy solar panels", "Enable thermal control",
                           "Power saving mode", "Take photo", "System check" };
    cout << "\n  [OK] Command '" << names[commandCode] << "' sent to " << sc.name << endl;
    cout << "  Time: " << UIHelper::getCurrentTimeMSK() << " MSK" << endl;
    return true;
}