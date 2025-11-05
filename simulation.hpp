#ifndef SIMULATION_HPP
#define SIMULATION_HPP

#include "irocket.h"


class Simulation
{
public:
    Simulation(IRocket& rocket);

    void step(double dt);

private:

    IRocket& rocket;
    // Add runTime

};

#endif // SIMULATION_HPP
