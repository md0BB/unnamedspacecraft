#pragma once
#include <iostream>
#include <thread>
#include <chrono>
#include <atomic>
#include <vector>
#include <string>
#include "Core/Database.h"

class RealTimeSimulator {
private:
    std::atomic<bool> running;
    std::atomic<double> timeScale;
    double currentTime;

public:
    RealTimeSimulator();

    void startSimulation(Database& db);
    void stopSimulation();
    void setTimeScale(double scale);
    void updateTelemetry(Database& db);
    void displayHUD(const std::vector<Spacecraft>& spacecraft, Database& db);

    // Объявляем метод getFormattedTime
    std::string getFormattedTime() const;

private:
    void updateSpacecraftPosition(Spacecraft& sc, double deltaTime);
};