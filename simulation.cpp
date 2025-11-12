#include "simulation.hpp"
#include "irocket.h"

Simulation::Simulation(IRocket& rocket) : rocket(rocket)
{
    timeStep = 0.01;
}

Simulation::Simulation(IRocket& rocket, double timeStep) : rocket(rocket), timeStep(timeStep) {}


void Simulation::step(double dt)
{
    rocket.step(dt);
}

void Simulation::step()
{
    rocket.step(timeStep);
}

double Simulation::get_run_time() const
{
    return runTime;
}

double Simulation::get_time_step() const
{
    return timeStep;
}

