#pragma once
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

class PhysicsCalculator {
private:
    const double G = 6.67430e-11;
    const double M = 5.972e24;
    const double R = 6371.0;

public:
    double calculateOrbitalVelocity(double altitudeKm) const;
    double calculateOrbitalPeriod(double altitudeKm) const;
    double calculateDeltaV(double currentAltitude, double targetAltitude) const;
    bool isOrbitStable(double altitude, double velocity) const;
    double calculateTimeToReentry(double altitude) const;
};