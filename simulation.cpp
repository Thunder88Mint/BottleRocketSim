#include "simulation.hpp"
#include <cmath>

// Simulation::Simulation(double dt) : dt(dt) {}
Simulation::Simulation() {}


void Simulation::reset()
{
    rocket.reset();
}


void Simulation::step(double dt)
{
    // double thrust = computeThrust(rocket);
    double acceleration = (thrust - rocket.totalMass * g) / rocket.totalMass;

    // Euler Integration
    rocket.acceleration = acceleration;
    rocket.velocity += acceleration * dt;
    rocket.altitude += rocket.velocity * dt;
}


const Rocket& Simulation::getRocket() const
{
    return rocket;
}

Rocket& Simulation::getRocket()
{
    return rocket;
}





// std::vector<double> Simulation::runSimulation(Rocket& rocket, double dt, double totalTime)
// {
//     std::vector<double> altitudeHistory;
//     rocket.reset();

//     double gravityConstant = 9.81;

//     for (double t = 0.0; t <= totalTime; t += dt)
//     {
//         double thrust = computeThrust(rocket);
//         double accel = (thrust - gravityConstant * rocket.totalMass) / rocket.totalMass;

//         // Euler's Formula
//         rocket.velocity += accel * dt;
//         rocket.altitude += rocket.velocity;

//         altitudeHistory.push_back(rocket.altitude);
//     }

//     return altitudeHistory;
// }





double Simulation::computeThrust(const Rocket& rocket)
{
    return rocket.airPressure * rocket.nozzleDiameter * std::sqrt(rocket.waterVolume);
}
