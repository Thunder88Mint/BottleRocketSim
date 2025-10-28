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



















double Simulation::computeThrust(const Rocket& rocket)
{
    return rocket.airPressure * rocket.nozzleDiameter * std::sqrt(rocket.waterVolume);
}
