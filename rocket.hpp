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
    double velocity; // m/s
    double mass; // kg

    void reset();

};

#endif // ROCKET_H
