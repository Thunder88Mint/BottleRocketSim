#ifndef SIMULATION_HPP
#define SIMULATION_HPP

#include "irocket.h"


class Simulation
{
public:
    Simulation(IRocket& rocket);

    void step(double dt);

    void reset();

private:

    IRocket& rocket;

};

#endif // SIMULATION_HPP
