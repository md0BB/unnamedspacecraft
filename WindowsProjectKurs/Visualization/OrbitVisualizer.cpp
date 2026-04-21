#include "Visualization/OrbitVisualizer.h"
#include "UI/UIHelper.h"
#include "Models/PhysicsCalculator.h"
#include <thread>
#include <chrono>
#include <cmath>

using namespace std;

void OrbitVisualizer::drawEarthOrbit(double altitude, double inclination, double currentAngle) {
    cout << "\n  ORBIT VISUALIZATION (Top View)\n";
    UIHelper::printSeparator('-', 50);

    // Размер сетки
    int size = 25;
    double orbitRadius = 10.0;  // Условный радиус орбиты

    // Создаем сетку
    vector<string> grid(size, string(size, ' '));

    // Центр Земли
    int centerX = size / 2;
    int centerY = size / 2;
    grid[centerY][centerX] = 'O';

    // Рисуем орбиту
    for (int i = 0; i < 360; i += 10) {
        double rad = i * M_PI / 180.0;
        int x = centerX + (int)(orbitRadius * cos(rad));
        int y = centerY + (int)(orbitRadius * sin(rad));
        if (x >= 0 && x < size && y >= 0 && y < size) {
            if (grid[y][x] == ' ') grid[y][x] = '.';
        }
    }

    // Текущая позиция спутника
    double rad = currentAngle * M_PI / 180.0;
    int satX = centerX + (int)(orbitRadius * cos(rad));
    int satY = centerY + (int)(orbitRadius * sin(rad));
    if (satX >= 0 && satX < size && satY >= 0 && satY < size) {
        grid[satY][satX] = '*';
    }

    // Выводим карту
    for (int y = 0; y < size; y++) {
        cout << "  ";
        for (int x = 0; x < size; x++) {
            cout << grid[y][x];
        }
        cout << endl;
    }

    cout << "  Legend: O - Earth | . - Orbit | * - Spacecraft" << endl;
}

void OrbitVisualizer::animateOrbit(int spacecraftId, Database& db) {
    Spacecraft sc = db.getSpacecraft(spacecraftId);
    if (sc.id == -1) {
        cout << "Spacecraft not found!\n";
        return;
    }

    PhysicsCalculator physics;
    double period = physics.calculateOrbitalPeriod(sc.altitude);

    cout << "\n  LIVE ORBIT ANIMATION\n";
    cout << "  Spacecraft: " << sc.name << endl;
    cout << "  Altitude: " << sc.altitude << " km" << endl;
    cout << "  Period: " << period << " minutes" << endl;
    cout << "  Press Ctrl+C to stop\n\n";

    double angle = 0;
    double timeStep = 5.0; // 5 градусов за шаг

    while (true) {
        UIHelper::clearScreen();
        drawEarthOrbit(sc.altitude, 0, angle);

        // Орбитальная информация
        cout << "\n  ORBITAL DATA:\n";
        UIHelper::printSeparator('-', 50);
        cout << "  Angle: " << angle << "°" << endl;
        cout << "  Altitude: " << sc.altitude << " km" << endl;
        cout << "  Velocity: " << sc.velocity << " km/s" << endl;

        // Получаем телеметрию
        TelemetryData tel = db.getLatestTelemetry(spacecraftId);
        if (tel.id != -1) {
            cout << "  Battery: " << tel.battery << "%" << endl;
            cout << "  Fuel: " << tel.fuel << "%" << endl;
        }

        angle += timeStep;
        if (angle >= 360) angle -= 360;

        this_thread::sleep_for(chrono::milliseconds(200));
    }
}