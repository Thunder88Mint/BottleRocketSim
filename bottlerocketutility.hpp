#ifndef BOTTLEROCKETUTILITY_HPP
#define BOTTLEROCKETUTILITY_HPP



double calculate_water_volume_given_mass(const double& mass);
double compute_volume_given_mass(const double& mass, const double& density);
double compute_pressure_given_idealGasLaw(const double& volume, const double& mass, const double& gasConstant, const double temperature);
double compute_gage_pressure(double absolutePressure, double atmosphereicPressure);



#endif // BOTTLEROCKETUTILITY_HPP
