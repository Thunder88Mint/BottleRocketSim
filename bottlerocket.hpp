#ifndef BOTTLEROCKET_HPP
#define BOTTLEROCKET_HPP

#include "irocket.h"

class BottleRocket : public IRocket
{
public:
    BottleRocket();

    void initialize() override;
    void step(double dt) override;
    void reset() override;

    double getMass() const override;
    double getAltitude() const override;
    double getVelocity() const override;
    double getAcceleration() const override;

    double getWaterMass() const;
    double getWaterVolume() const;
    double getAirPressure() const;

    void setAirPressure(double pressure);
    void setWaterVolume(double volume);
    void setNozzleDiameter(double diameter);

protected:
    // Inputs
    double airPressure{0}; // Pa
    double waterVolume{0}; // m^3
    double nozzleDiameter{0}; // m

    // Parameters
    const double bottleMass{0.06}; // kg
    const double bottleVolume{0.002}; // m^3 (2 L bottle)
    const double waterDensity{998}; // kg/m^3

    // State Variables
    double altitude{0}; // m
    double velocity{0}; // m/s
    double acceleration{0}; // m/s^2
    double totalMass{0}; // kg

    // Helper Physics Functions
    double computeThrust() const;
    double computeDrag() const;
    double computeMassFlowRate() const;
    void updateMass(double dt);

};

#endif // BOTTLEROCKET_HPP
