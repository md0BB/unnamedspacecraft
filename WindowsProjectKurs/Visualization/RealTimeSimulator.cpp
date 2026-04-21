#include "Visualization/RealTimeSimulator.h"
#include "UI/UIHelper.h"
#include "Models/PhysicsCalculator.h"
#include <iomanip>
#include <conio.h>
#include <cmath>

using namespace std;

RealTimeSimulator::RealTimeSimulator()
    : running(false), timeScale(1.0), currentTime(0) {
}

string RealTimeSimulator::getFormattedTime() const {
    int hours = (int)(currentTime / 3600);
    int minutes = (int)(fmod(currentTime, 3600) / 60);
    int seconds = (int)fmod(currentTime, 60);

    char buffer[20];
    sprintf_s(buffer, "%02d:%02d:%02d", hours, minutes, seconds);
    return string(buffer);
}

void RealTimeSimulator::setTimeScale(double scale) {
    if (scale >= 0.25 && scale <= 64.0) {
        timeScale = scale;
    }
}

void RealTimeSimulator::displayHUD(const vector<Spacecraft>& spacecraft, Database& db) {
    // Заголовки с фиксированной шириной
    cout << "\n  " << left
        << setw(5) << "ID"
        << setw(20) << "NAME"
        << setw(10) << "ALT"
        << setw(10) << "VEL"
        << setw(8) << "TEMP"
        << setw(8) << "BAT"
        << setw(8) << "FUEL"
        << setw(12) << "STATUS" << endl;

    cout << "  " << string(81, '-') << endl;

    for (const auto& sc : spacecraft) {
        TelemetryData tel = db.getLatestTelemetry(sc.id);

        // Форматируем каждую колонку
        cout << "  " << right
            << setw(5) << sc.id
            << " " << left
            << setw(20) << (sc.name.length() > 18 ? sc.name.substr(0, 15) + "..." : sc.name)
            << right
            << setw(10) << fixed << setprecision(0) << sc.altitude
            << setw(10) << fixed << setprecision(2) << sc.velocity
            << setw(8) << (tel.id != -1 ? to_string((int)tel.temperature) : "N/A")
            << setw(8) << (tel.id != -1 ? to_string((int)tel.battery) : "N/A")
            << setw(8) << (tel.id != -1 ? to_string((int)tel.fuel) : "N/A")
            << " " << left
            << setw(12) << sc.status << endl;
    }
}

void RealTimeSimulator::startSimulation(Database& db) {
    running = true;
    currentTime = 0;
    timeScale = 1.0;

    while (running) {
        UIHelper::clearScreen();

        cout << "  REAL-TIME MISSION CONTROL\n";
        UIHelper::printSeparator('=', 70);
        cout << "  Time: " << getFormattedTime() << " | Speed: x" << timeScale << endl;
        UIHelper::printSeparator('-', 70);

        vector<Spacecraft> spacecraft = db.getAllSpacecraft();

        // HUD для каждого аппарата
        displayHUD(spacecraft, db);

        // Орбитальная карта для первого аппарата
        if (!spacecraft.empty()) {
            PhysicsCalculator physics;
            double period = physics.calculateOrbitalPeriod(spacecraft[0].altitude);
            double angle = fmod(currentTime / period * 360.0, 360.0);

            cout << "\n  ORBIT VISUALIZATION:\n";
            UIHelper::printSeparator('-', 50);

            // Простая ASCII орбита
            int width = 40;
            int height = 15;
            int centerX = width / 2;
            int centerY = height / 2;
            double orbitRadius = min(width, height) / 2.5;

            // Создаем карту
            vector<string> map(height, string(width, ' '));
            if (centerY >= 0 && centerY < height && centerX >= 0 && centerX < width) {
                map[centerY][centerX] = 'O';
            }

            // Рисуем орбиту
            for (int i = 0; i < 360; i += 15) {
                double rad = i * M_PI / 180.0;
                int x = centerX + (int)(orbitRadius * cos(rad));
                int y = centerY + (int)(orbitRadius * sin(rad));
                if (x >= 0 && x < width && y >= 0 && y < height) {
                    map[y][x] = '.';
                }
            }

            // Позиция спутника
            double rad = angle * M_PI / 180.0;
            int satX = centerX + (int)(orbitRadius * cos(rad));
            int satY = centerY + (int)(orbitRadius * sin(rad));
            if (satX >= 0 && satX < width && satY >= 0 && satY < height) {
                map[satY][satX] = '*';
            }

            // Выводим карту
            for (int y = 0; y < height; y++) {
                cout << "  " << map[y] << endl;
            }

            cout << "\n  O - Earth | . - Orbit | * - " << spacecraft[0].name << endl;
        }

        cout << "\n  CONTROLS: [F] Faster | [S] Slower | [Q] Quit\n";

        // Управление
        if (_kbhit()) {
            char key = tolower(_getch());
            if (key == 'f') setTimeScale(timeScale * 2);
            if (key == 's') setTimeScale(timeScale / 2);
            if (key == 'q') running = false;
        }

        // Обновление
        currentTime += 0.1 * timeScale;
        this_thread::sleep_for(chrono::milliseconds(100));
    }
}

void RealTimeSimulator::stopSimulation() {
    running = false;
}

void RealTimeSimulator::updateTelemetry(Database& db) {
    // Опционально: автоматическое обновление телеметрии
}

void RealTimeSimulator::updateSpacecraftPosition(Spacecraft& sc, double deltaTime) {
    // Опционально: обновление позиции
}