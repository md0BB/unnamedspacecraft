#pragma once
#include "Database.h"
#include "PhysicsCalculator.h"
#include <string>

class CommandProcessor {
private:
    Database& db;
    PhysicsCalculator physics;

public:
    CommandProcessor(Database& database);
    void showAvailableCommands() const;
    bool sendCommand(int spacecraftId, int commandCode);
};