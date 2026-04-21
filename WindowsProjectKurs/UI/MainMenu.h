#pragma once
#include "Database.h"
#include "SpacecraftManager.h"
#include "TelemetrySimulator.h"
#include "ReportGenerator.h"
#include "CommandProcessor.h"

class MainMenu {
private:
    Database& db;
    SpacecraftManager spacecraftManager;
    TelemetrySimulator telemetrySimulator;
    ReportGenerator reportGenerator;
    CommandProcessor commandProcessor;

public:
    MainMenu(Database& database);
    void run();
    void processMainChoice(int choice);

private:
    void showMainMenu() const;
    void spacecraftManagementMenu();
    void telemetryMonitoringMenu();
    void commandMenu();
};