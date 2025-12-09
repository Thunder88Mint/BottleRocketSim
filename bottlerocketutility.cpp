#include "bottlerocketutility.hpp"


double calculate_water_volume_given_mass(const double& mass)
{
    double waterDensity{998}; // kg/m^3
    return mass / waterDensity;
}

double compute_pressure_given_idealGasLaw(const double& volume, const double& mass, const double& gasConstant, const double temperature)
{
    return mass * gasConstant * temperature / volume;
}

double compute_gage_pressure(double absolutePressure, double atmosphereicPressure)
{
    return absolutePressure - atmosphereicPressure;
}
