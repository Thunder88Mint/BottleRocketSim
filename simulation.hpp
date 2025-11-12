#ifndef SIMULATION_HPP
#define SIMULATION_HPP

#include "irocket.h"


class Simulation
{
public:
    Simulation(IRocket& rocket);
    Simulation(IRocket& rocket, double timeStep);

    void step(double dt);
    void step();

    double get_run_time() const;
    double get_time_step() const;

private:

    IRocket& rocket;

    double timeStep{0};
    double runTime{0};

};

#endif // SIMULATION_HPP
