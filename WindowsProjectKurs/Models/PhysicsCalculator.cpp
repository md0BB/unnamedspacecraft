#include "PhysicsCalculator.h"
#include <cmath>

double PhysicsCalculator::calculateOrbitalVelocity(double altitudeKm) const {
    if (altitudeKm < 0) altitudeKm = 0;
    double r = (R + altitudeKm) * 1000;
    return sqrt(G * M / r) / 1000.0;
}

double PhysicsCalculator::calculateOrbitalPeriod(double altitudeKm) const {
    if (altitudeKm < 0) altitudeKm = 0;
    double r = (R + altitudeKm) * 1000;
    return (2 * M_PI * sqrt(pow(r, 3) / (G * M))) / 60.0;
}

double PhysicsCalculator::calculateDeltaV(double currentAltitude, double targetAltitude) const {
    double r1 = (R + currentAltitude) * 1000;
    double r2 = (R + targetAltitude) * 1000;
    return fabs(sqrt(G * M / r2) - sqrt(G * M / r1)) / 1000.0;
}

bool PhysicsCalculator::isOrbitStable(double altitude, double velocity) const {
    double requiredV = calculateOrbitalVelocity(altitude);
    return fabs(velocity - requiredV) < 0.1;
}

double PhysicsCalculator::calculateTimeToReentry(double altitude) const {
    if (altitude < 200) return (altitude / 0.5) * 24;
    return -1;
}