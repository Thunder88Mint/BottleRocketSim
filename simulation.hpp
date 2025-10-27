#ifndef SIMULATION_HPP
#define SIMULATION_HPP

#include "rocket.hpp"
#include <vector>



class Simulation
{
public:
    Simulation();

    void step(double dt);

    Rocket& getRocket();
    const Rocket& getRocket() const;



    std::vector<double> runSimulation(Rocket& rocket, double dt = 0.01, double totalTime = 5.0);

    void reset();

private:

    Rocket rocket;

    double thrust = 15;
    const double g = 9.81;




    double computeThrust(const Rocket& rocket);


};

#endif // SIMULATION_HPP
