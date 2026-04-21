#include "OpenGLViewer.h"
#include "Models/PhysicsCalculator.h"
#include <cmath>

Database* OpenGLViewer::currentDb = nullptr;
int OpenGLViewer::selectedSpacecraftId = -1;
double OpenGLViewer::cameraDistance = 15.0;
double OpenGLViewer::cameraAngleX = 30.0;
double OpenGLViewer::cameraAngleY = 45.0;

void OpenGLViewer::init(int argc, char** argv, Database& db) {
    currentDb = &db;

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(1024, 768);
    glutCreateWindow("3D Orbit Viewer - Space Mission Control");

    glClearColor(0.0f, 0.0f, 0.1f, 1.0f);
    glEnable(GL_DEPTH_TEST);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutTimerFunc(16, update, 0);
}

void OpenGLViewer::run() {
    glutMainLoop();
}

void OpenGLViewer::display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    // Камера
    double camX = cameraDistance * sin(cameraAngleY * M_PI / 180.0) * cos(cameraAngleX * M_PI / 180.0);
    double camY = cameraDistance * sin(cameraAngleX * M_PI / 180.0);
    double camZ = cameraDistance * cos(cameraAngleY * M_PI / 180.0) * cos(cameraAngleX * M_PI / 180.0);
    gluLookAt(camX, camY, camZ, 0, 0, 0, 0, 1, 0);

    drawEarth();

    if (currentDb) {
        auto spacecraft = currentDb->getAllSpacecraft();
        for (const auto& sc : spacecraft) {
            drawOrbit(sc.altitude);
        }

        double angle = glutGet(GLUT_ELAPSED_TIME) / 1000.0 * 10.0;
        for (const auto& sc : spacecraft) {
            drawSpacecraft(sc, angle);
        }
    }

    glutSwapBuffers();
}

void OpenGLViewer::reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (double)w / h, 0.1, 1000.0);
    glMatrixMode(GL_MODELVIEW);
}

void OpenGLViewer::keyboard(unsigned char key, int x, int y) {
    if (key == 'q' || key == 'Q') exit(0);
    glutPostRedisplay();
}

void OpenGLViewer::specialKeys(int key, int x, int y) {
    switch (key) {
    case GLUT_KEY_UP: cameraAngleX -= 5; break;
    case GLUT_KEY_DOWN: cameraAngleX += 5; break;
    case GLUT_KEY_LEFT: cameraAngleY -= 5; break;
    case GLUT_KEY_RIGHT: cameraAngleY += 5; break;
    case GLUT_KEY_PAGE_UP: cameraDistance -= 1; break;
    case GLUT_KEY_PAGE_DOWN: cameraDistance += 1; break;
    }
    glutPostRedisplay();
}

void OpenGLViewer::update(int value) {
    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

void OpenGLViewer::drawEarth() {
    glColor3f(0.2f, 0.4f, 0.8f);
    glutSolidSphere(1.0, 100, 100);
}

void OpenGLViewer::drawOrbit(double altitude) {
    glColor3f(0.5f, 0.5f, 0.5f);
    glBegin(GL_LINE_LOOP);
    double radius = 1.0 + altitude / 1000.0;
    for (int i = 0; i < 360; i += 10) {
        double rad = i * M_PI / 180.0;
        glVertex3d(radius * cos(rad), 0, radius * sin(rad));
    }
    glEnd();
}

void OpenGLViewer::drawSpacecraft(const Spacecraft& sc, double angle) {
    double radius = 1.0 + sc.altitude / 1000.0;
    double x = radius * cos(angle);
    double z = radius * sin(angle);

    glPushMatrix();
    glTranslatef(x, 0, z);

    TelemetryData tel = currentDb->getLatestTelemetry(sc.id);
    if (tel.id != -1 && (tel.battery < 30 || tel.fuel < 30)) {
        glColor3f(1.0f, 0.0f, 0.0f); // Красный - критический
    }
    else {
        glColor3f(0.0f, 1.0f, 0.0f); // Зеленый - норма
    }

    glutSolidSphere(0.08, 10, 10);
    glPopMatrix();
}

void OpenGLViewer::setSpacecraftId(int id) {
    selectedSpacecraftId = id;
}