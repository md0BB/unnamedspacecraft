#pragma once
#include <windows.h>
#include "lib/freeglut/include/GL/freeglut.h"  // ← относительный путь от проекта
#include "Core/Database.h"

class OpenGLViewer {
public:
    static void init(int argc, char** argv, Database& db);
    static void run();
    static void setSpacecraftId(int id);

private:
    static Database* currentDb;
    static int selectedSpacecraftId;
    static double cameraDistance;
    static double cameraAngleX;
    static double cameraAngleY;

    static void display();
    static void reshape(int w, int h);
    static void keyboard(unsigned char key, int x, int y);
    static void specialKeys(int key, int x, int y);
    static void update(int value);

    static void drawEarth();
    static void drawOrbit(double altitude);
    static void drawSpacecraft(const Spacecraft& sc, double angle);
};