#include "bottlerocket.hpp"
#include <cmath>
#include <numbers>

BottleRocket::BottleRocket()
{
    totalMass = bottleMass;
}

void BottleRocket::initialize()
{
    reset();
}

void BottleRocket::reset()
{
    altitude = 0;
    velocity = 0;
    acceleration = 0;
    totalMass = bottleMass;
}

void BottleRocket::setAirPressure(double pressure)
{
    airPressure = pressure;
}

void BottleRocket::setWaterVolume(double volumeInLiters)
{
    double litersInMeter3{1000};
    waterVolume = volumeInLiters / litersInMeter3;
    totalMass = bottleMass + waterDensity * waterVolume;
}

void BottleRocket::setNozzleDiameter(double diameter)
{
    nozzleDiameter = diameter;
}

void BottleRocket::step(double dt)
{
    double thrust = computeThrust();
    const double gravityConst = 9.81;
    acceleration = (thrust - totalMass * gravityConst) / totalMass;
    velocity += acceleration * dt;
    altitude += velocity * dt;
}

double BottleRocket::computeThrust() const
{
    double waterVelocity{std::sqrt(2 * airPressure / waterDensity)}; // m/s
    const double pi = std::numbers::pi;
    double nozzelArea{pi * nozzleDiameter * nozzleDiameter / 4}; // m2
    double massFlowRate{waterDensity * waterVelocity * nozzelArea}; // kg/s
    return massFlowRate * waterVelocity; // N
}

double BottleRocket::getWaterMass() const
{
    return waterVolume * waterDensity; // kg
}

double BottleRocket::getWaterVolume() const
{
    return waterVolume;
}

double BottleRocket::getAirPressure() const
{
    return airPressure;
}

double BottleRocket::getMass() const
{
    return totalMass;
}

double BottleRocket::getAltitude() const
{
    return altitude;
}

double BottleRocket::getVelocity() const
{
    return velocity;
}

double BottleRocket::getAcceleration() const
{
    return acceleration;
}






