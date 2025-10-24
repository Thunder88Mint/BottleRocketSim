#ifndef ROCKET_H
#define ROCKET_H

class Rocket
{
public:
    Rocket();

    // Input Parameters
    double airPressure; // Pa
    double waterVolume; // m^3
    double nozzleDiameter; // m

    // State Variables
    double altitude; // m
    double acceleration; // m/s^2
    double velocity; // m/s
    double totalMass; // kg

    // Parameters
    const double volume{0.002}; // m^3 (for a 2 liter bottle
    const double bottleMass{0.06}; // kg

    void reset();

};

#endif // ROCKET_H
