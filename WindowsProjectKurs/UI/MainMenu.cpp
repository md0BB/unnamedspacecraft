#include "MainMenu.h"
#include "UIHelper.h"
#include <iostream>
#include <iomanip>

using namespace std;

MainMenu::MainMenu(Database& database)
    : db(database),
    spacecraftManager(database),
    telemetrySimulator(),
    reportGenerator(database),
    commandProcessor(database) {
}

void MainMenu::run() {
    int choice = -1;
    do {
        UIHelper::clearScreen();
        UIHelper::printHeader("");
        showMainMenu();

        cout << "\n  Your choice: ";
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            choice = -1;
        }
        processMainChoice(choice);
    } while (choice != 0);
}

void MainMenu::showMainMenu() const {
    cout << "\n  MAIN MENU\n";
    UIHelper::printSeparator('-', 70);
    cout << "   1. Spacecraft Management" << endl;
    cout << "   2. Telemetry Monitoring" << endl;
    cout << "   3. Send Commands" << endl;
    cout << "   4. Update Telemetry" << endl;
    cout << "   5. Reports" << endl;
    cout << "   0. Exit" << endl;
    UIHelper::printSeparator('-', 70);
}

void MainMenu::spacecraftManagementMenu() {
    while (true) {
        UIHelper::clearScreen();
        UIHelper::printHeader("SPACECRAFT MANAGEMENT");
        cout << "\n   1. Show all spacecraft";
        cout << "\n   2. Add new spacecraft";
        cout << "\n   3. Delete spacecraft";
        cout << "\n   4. Spacecraft details" << endl;
        cout << "\n   0. Back\n";

        int choice;
        cout << "\n  Select action: ";
        cin >> choice;
        if (choice == 0) break;

        switch (choice) {
        case 1:
            UIHelper::clearScreen();
            UIHelper::printHeader("SPACECRAFT LIST");
            spacecraftManager.showAllSpacecraft();
            UIHelper::waitForEnter();
            break;
        case 2:
            UIHelper::clearScreen();
            UIHelper::printHeader("ADD SPACECRAFT");
            spacecraftManager.addNewSpacecraft();
            UIHelper::waitForEnter();
            break;
        case 3:
            UIHelper::clearScreen();
            UIHelper::printHeader("DELETE SPACECRAFT");
            spacecraftManager.deleteSpacecraft();
            UIHelper::waitForEnter();
            break;
        case 4: {
            UIHelper::clearScreen();
            UIHelper::printHeader("SPACECRAFT DETAILS");
            spacecraftManager.showAllSpacecraft();
            int id;
            cout << "\n  Enter spacecraft ID: ";
            cin >> id;
            spacecraftManager.showSpacecraftDetails(id);
            UIHelper::waitForEnter();
            break;
        }
        default:
            cout << "\n  [ERROR] Invalid choice!\n";
            UIHelper::waitForEnter();
        }
    }
}

void MainMenu::telemetryMonitoringMenu() {
    UIHelper::clearScreen();
    UIHelper::printHeader("TELEMETRY MONITORING");

    vector<Spacecraft> spacecraft = db.getAllSpacecraft();
    if (spacecraft.empty()) {
        cout << "\n  No spacecraft available.\n";
        UIHelper::waitForEnter();
        return;
    }

    spacecraftManager.showAllSpacecraft();

    int id;
    cout << "\n  Enter spacecraft ID: ";
    cin >> id;

    Spacecraft sc = db.getSpacecraft(id);
    if (sc.id == -1) {
        cout << "\n  [ERROR] Spacecraft not found!\n";
        UIHelper::waitForEnter();
        return;
    }

    TelemetryData tel = db.getLatestTelemetry(id);

    cout << "\n  TELEMETRY DATA (MSK)\n";
    UIHelper::printSeparator('-', 50);

    if (tel.id != -1) {
        cout << "  Timestamp: " << tel.timestamp << " MSK" << endl;
        cout << "  Temperature: " << fixed << setprecision(1) << tel.temperature << " C" << endl;
        cout << "  Battery: " << fixed << setprecision(0) << tel.battery << " %" << endl;
        cout << "  Fuel: " << fixed << setprecision(0) << tel.fuel << " %" << endl;
    }
    else {
        cout << "  No telemetry data for this spacecraft.\n";
        cout << "  Please update telemetry (menu option 4).\n";
    }

    cout << "\n  Current altitude: " << fixed << setprecision(2) << sc.altitude << " km" << endl;
    cout << "  Current velocity: " << fixed << setprecision(2) << sc.velocity << " km/s" << endl;

    PhysicsCalculator physics;
    double orbitalVelocity = physics.calculateOrbitalVelocity(sc.altitude);
    double period = physics.calculateOrbitalPeriod(sc.altitude);
    bool stable = physics.isOrbitStable(sc.altitude, sc.velocity);

    cout << "\n  ORBITAL PARAMETERS:" << endl;
    UIHelper::printSeparator('-', 50);
    cout << "  Theoretical velocity: " << fixed << setprecision(2) << orbitalVelocity << " km/s" << endl;
    cout << "  Orbital period: " << fixed << setprecision(2) << period << " minutes" << endl;
    cout << "  Orbit stability: " << (stable ? "STABLE" : "UNSTABLE") << endl;

    UIHelper::waitForEnter();
}

void MainMenu::commandMenu() {
    UIHelper::clearScreen();
    UIHelper::printHeader("SEND COMMANDS");

    vector<Spacecraft> spacecraft = db.getAllSpacecraft();
    if (spacecraft.empty()) {
        cout << "\n  No spacecraft available.\n";
        UIHelper::waitForEnter();
        return;
    }

    spacecraftManager.showAllSpacecraft();

    int id;
    cout << "\n  Enter spacecraft ID: ";
    cin >> id;

    commandProcessor.showAvailableCommands();

    int cmdChoice;
    cout << "\n  Select command (1-6): ";
    cin >> cmdChoice;

    commandProcessor.sendCommand(id, cmdChoice);
    UIHelper::waitForEnter();
}

void MainMenu::processMainChoice(int choice) {
    switch (choice) {
    case 1: spacecraftManagementMenu(); break;
    case 2: telemetryMonitoringMenu(); break;
    case 3: commandMenu(); break;
    case 4:
        UIHelper::clearScreen();
        UIHelper::printHeader("UPDATE TELEMETRY");
        cout << "\n  Updating telemetry...\n";
        cout << "  Time: " << UIHelper::getCurrentTimeMSK() << " MSK\n\n";
        if (telemetrySimulator.updateAllTelemetry(db)) {
            cout << "  [OK] Telemetry successfully updated!\n";
        }
        else {
            cout << "  [ERROR] No spacecraft to update!\n";
        }
        UIHelper::waitForEnter();
        break;
    case 5:
        UIHelper::clearScreen();
        reportGenerator.generateFullReport();
        UIHelper::waitForEnter();
        break;
    case 0:
        cout << "\n  Goodbye!\n";
        break;
    default:
        cout << "\n  [ERROR] Invalid choice!\n";
        UIHelper::waitForEnter();
    }
}