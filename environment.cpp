#include "environment.hpp"

environment::environment(double pressure, double temperature) : pressure(pressure), temperature(temperature ){};

double environment::get_pressure()
{
    return pressure;
}

double environment::get_temperature()
{
    return temperature;
}

double calculate_density_idealGasLaw(const double& pressure, const double& temperature, const double& gasConstant)
{
    return pressure / (gasConstant * temperature);
}

double environment::compute_atmosphereic_density() const
{
    return calculate_density_idealGasLaw(pressure, temperature, gasConstant);
}

