#include "simulation.hpp"
#include <cmath>

Simulation::Simulation() {}


std::vector<double> Simulation::runSimulation(Rocket& rocket, double dt, double totalTime)
{
    std::vector<double> altitudeHistory;
    rocket.reset();

    double gravityConstant = 9.81;

    for (double t = 0.0; t <= totalTime; t += dt)
    {
        double thrust = computeThrust(rocket);
        double accel = (thrust - gravityConstant * rocket.totalMass) / rocket.totalMass;

        // Euler's Formula
        rocket.velocity += accel * dt;
        rocket.altitude += rocket.velocity;

        altitudeHistory.push_back(rocket.altitude);
    }

    return altitudeHistory;
}


double Simulation::computeThrust(const Rocket& rocket)
{
    return rocket.airPressure * rocket.nozzleDiameter * std::sqrt(rocket.waterVolume);
}
