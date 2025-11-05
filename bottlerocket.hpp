#ifndef BOTTLEROCKET_HPP
#define BOTTLEROCKET_HPP

#include "irocket.h"

class BottleRocket : public IRocket
{
public:
    BottleRocket();

    void initialize() override;
    void step(double dt) override;

    // Get States
    double get_mass() const override;
    double get_altitude() const override;
    double get_velocity() const override;
    double get_acceleration() const override;
    double get_water_mass() const;
    // double getWaterVolume() const;
    double get_gage_air_pressure() const;

    // Setters
    void set_air_pressure(double pressure);
    void set_water_volume(double volume);
    void set_pressurized_water(double waterVolume, double airGagePressure);
    void set_nozzle_diameter(double diameter);

    // Physics Functions
    double compute_water_volume() const;


protected:
    // // Inputs
    // double airGagePressure{0}; // Pa
    double nozzleDiameter{0}; // m

    // // Parameters
    const double bottleVolume{0.002}; // m3 (2 Liter Bottle)
    const double bottleMass{0.06}; // kg
    const double bottleDiameter{0.10668}; // m
    const double bottleLength{0.254}; // m
    double dragCoeff{0.9};

    // Constants
    const double waterDensity{998}; // kg/m^3
    const double airSpecificHeatRatio{1.4};
    const double gravitationalConstant{9.807};

    // // State Variables
    double altitude{0}; // m
    double velocity{0}; // m/s
    double acceleration{0}; // m/s^2
    double waterMass{0}; // kg
    double airMass{0}; // kg

    // void update_air_gage_pressure(double newAirMass);

    // Physics Functions
    double compute_air_volume() const;
    double compute_abs_air_pressure() const;
    // double compute_air_mass() const;
    double compute_air_gage_pressure() const;
    double compute_air_density() const;
    double compute_total_mass() const;
    double compute_water_velocity() const;
    double compute_water_mass_flow_rate() const;
    bool is_air_choked() const;
    double compute_choked_air_velocity() const;
    double compute_nozzle_area() const;
    double compute_choked_air_mass_flow_rate() const;
    double compute_thrust() const;
    double compute_bottle_crossSectional_area() const;
    double compute_drag() const;
    double compute_weight() const;


    // Temporary, environment parameters
    double atmosphereicPressure{84800}; // Pa
    double atmosphereicTemperature{280}; // K
    double gasConstant{287}; // J/kg K
    double compute_atmosphereic_density() const;
    // double airMass{0}

};

#endif // BOTTLEROCKET_HPP


double get_variable_sign(const double var);
