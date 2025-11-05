#include "bottlerocket.hpp"
#include <cmath>
#include <numbers>

#include <stdexcept>


BottleRocket::BottleRocket()
{
    airMass = atmosphereicPressure * bottleVolume / (gasConstant * atmosphereicTemperature);
}

double compute_absolute_pressure(double gagePressure, double atmosphereicPressure)
{
    return atmosphereicPressure + gagePressure;
}

void BottleRocket::set_air_pressure(double pressure)
{
    if (pressure <= 0)
    {
        throw std::invalid_argument("Air pressure must be positive.");
    }
    double absolutePressure{compute_absolute_pressure(pressure, atmosphereicPressure)};
    airMass = absolutePressure * compute_air_volume() / (gasConstant * atmosphereicTemperature);
}

void BottleRocket::set_water_volume(double waterVolume)
{
    if ((waterVolume > bottleVolume) || (waterVolume < 0))
    {
        throw std::invalid_argument("Water volume must be greater than 0 and less then the max volume of bottle");
    }
    waterMass = waterDensity * waterVolume;
}

void BottleRocket::set_pressurized_water(double waterVolume, double airGagePressure)
{
    set_water_volume(waterVolume);
    set_air_pressure(airGagePressure);
}

void BottleRocket::set_nozzle_diameter(double diameter)
{
    if (diameter < 0)
    {
        throw std::invalid_argument("Nozzel diameter cannot be negative.");
    }
    nozzleDiameter = diameter;
}

double BottleRocket::compute_water_volume() const
{
    return waterMass / waterDensity;
}

double BottleRocket::compute_air_volume() const
{
    return bottleVolume - compute_water_volume();
}

double BottleRocket::compute_air_gage_pressure() const
{
    return airMass * gasConstant * atmosphereicTemperature / compute_air_volume() - atmosphereicPressure;
}

double BottleRocket::compute_abs_air_pressure() const
{
    return compute_absolute_pressure(compute_air_gage_pressure(), atmosphereicPressure);
}

double BottleRocket::compute_air_density() const
{
    return compute_abs_air_pressure() / ( gasConstant * atmosphereicTemperature );
}

double BottleRocket::compute_total_mass() const
{
    return bottleMass + waterMass + airMass;
}

double BottleRocket::compute_water_velocity() const
{
    if (waterMass > 0)
    {
        return std::sqrt(2*compute_air_gage_pressure() / waterDensity);
    }
    else
    {
        return 0;
    }
}

double compute_area_circle(double diameter)
{
    return std::numbers::pi * diameter * diameter / 4;
}

double BottleRocket::compute_water_mass_flow_rate() const
{
    double nozzleOpenArea = compute_area_circle(nozzleDiameter);
    return waterDensity * compute_water_velocity() * nozzleOpenArea;
}

bool BottleRocket::is_air_choked() const
{
    double chokeCutOff = 0.52828;
    double pressureRatio = atmosphereicPressure / compute_abs_air_pressure();
    if ((waterMass <= 0) && (pressureRatio < chokeCutOff))
    {
        return true;
    }
    else
    {
        return false;
    }
}

double BottleRocket::compute_choked_air_velocity() const
{
    if (waterMass > 0)
    {
        return 0;
    }
    else if (is_air_choked())
    {
        return std::sqrt(airSpecificHeatRatio * gasConstant * atmosphereicTemperature);
    }
    else
    {
        return 0;
    }
}

double BottleRocket::compute_nozzle_area() const
{
    return compute_area_circle(nozzleDiameter);
}

double BottleRocket::compute_choked_air_mass_flow_rate() const
{
    if (waterMass > 0)
    {
        return 0;
    }
    else if (is_air_choked())
    {
        return 0.685 * compute_abs_air_pressure() * compute_nozzle_area() / (std::sqrt(gasConstant * atmosphereicTemperature));
    }
    else
    {
        return 0;
    }
}

double BottleRocket::compute_thrust() const
{
    if (waterMass>0)
    {
        return compute_water_mass_flow_rate() * compute_water_velocity(); // N
    }
    else
    {
        return compute_choked_air_mass_flow_rate() * compute_choked_air_velocity(); // N
    }
}

double get_variable_sign(const double var)
{
    return (var > 0) - (var < 0);
}

double BottleRocket::compute_bottle_crossSectional_area() const
{
    return compute_area_circle(bottleDiameter);
}

double BottleRocket::compute_drag() const
{
    return - get_variable_sign(velocity) * 0.5 * dragCoeff * compute_air_density() * (velocity*velocity) * compute_bottle_crossSectional_area();
}

double BottleRocket::compute_weight() const
{
    return - gravitationalConstant * compute_total_mass();
}

void BottleRocket::step(double dt)
{
    double thrust = compute_thrust();
    double dragForce = compute_drag();
    double weight = compute_weight();

    // Previous Step Data
    // double previousAirMass{compute_air_mass()};
    // double previousAirMassFlowRate{compute_choked_air_mass_flow_rate()};

    // Step States
    acceleration = (thrust + dragForce + weight) / compute_total_mass();
    velocity += acceleration * dt;
    altitude += velocity * dt;
    waterMass -= compute_water_mass_flow_rate() * dt;
    // double airMass{previousAirMass - previousAirMassFlowRate * dt};

    // update_air_gage_pressure(airMass);
}

// void BottleRocket::update_air_gage_pressure(double newAirMass)
// {
//     if (waterMass > 0)
//     {
//         double pressure1 = compute_abs_air_pressure();
//         double volume1 = compute_water_volume();
//         double volume2 =
//         airGagePressure = pressure1 * volume1 / compute_water_volume();
//     }
// }
















void BottleRocket::initialize()
{
    altitude = 0;
    velocity = 0;
    acceleration = 0;
}




double BottleRocket::get_water_mass() const
{
    return waterMass; // kg
}

// double BottleRocket::getWaterVolume() const
// {
//     return waterVolume;
// }

double BottleRocket::get_gage_air_pressure() const
{
    return compute_air_gage_pressure();
}

double BottleRocket::get_mass() const
{
    return compute_total_mass();
}

double BottleRocket::get_altitude() const
{
    return altitude;
}

double BottleRocket::get_velocity() const
{
    return velocity;
}

double BottleRocket::get_acceleration() const
{
    return acceleration;
}






