#pragma once
#include <iostream>
#include <vector>
#include <cmath>
#include "Database.h"

class OrbitVisualizer {
private:
    static const int MAP_WIDTH = 70;
    static const int MAP_HEIGHT = 20;

public:
    // ASCII карта Земли с орбитой спутника
    static void drawEarthOrbit(double altitude, double inclination, double currentAngle);

    // Покрытие Земли (зона видимости)
    static void drawGroundCoverage(double altitude, double groundStationLat, double groundStationLon);

    // Трасса полета на карте мира
    static void drawGroundTrack(const std::vector<std::pair<double, double>>& track);

    // Реальное время - анимация
    static void animateOrbit(int spacecraftId, Database& db);

private:
    static char getEarthChar(double lat, double lon);
    static void drawSimpleMap();
};