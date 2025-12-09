#ifndef ENVIRONMENT_HPP
#define ENVIRONMENT_HPP

class environment
{
public:
    environment(double pressure, double temperature);

    // Getters
    double get_pressure();
    double get_temperature();

private:
    double pressure{0}; // Pa
    double temperature{0}; // K

    double gasConstant{287}; // J/kg K

    double compute_atmosphereic_density() const;
};

double calculate_density_idealGasLaw(const double& pressure, const double& temperature, const double& gasConstant);

#endif // ENVIRONMENT_HPP

