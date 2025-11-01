#ifndef SIMULATION_HPP
#define SIMULATION_HPP

#include "irocket.h"


class Simulation
{
public:
    Simulation(IRocket& rocket);

    void step(double dt);

    // Rocket& getRocket();
    // const Rocket& getRocket() const;



    // std::vector<double> runSimulation(Rocket& rocket, double dt = 0.01, double totalTime = 5.0);

    void reset();

private:

    IRocket& rocket;

};

#endif // SIMULATION_HPP
