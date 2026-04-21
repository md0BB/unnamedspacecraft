#pragma once
#include "Database.h"
#include "PhysicsCalculator.h"
#include <string>
#include <vector>

class ReportGenerator {
private:
    Database& db;
    PhysicsCalculator physics;

public:
    ReportGenerator(Database& database);
    void generateFullReport() const;
    void generateSpacecraftReport(int id) const;
};