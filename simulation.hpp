#ifndef SIMULATION_HPP
#define SIMULATION_HPP

#include "rocket.hpp"
#include <vector>

class Simulation
{
public:
    Simulation();

    std::vector<double> runSimulation(Rocket& rocket, double dt = 0.01, double totalTime = 5.0);

private:

    double computeThrust(const Rocket& rocket);


};

#endif // SIMULATION_HPP
