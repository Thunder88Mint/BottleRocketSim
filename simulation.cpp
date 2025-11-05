#include "simulation.hpp"
#include "irocket.h"

Simulation::Simulation(IRocket& rocket) : rocket(rocket) {}


void Simulation::step(double dt)
{
    rocket.step(dt);
}






// Simulation::Simulation(double dt) : dt(dt) {}
// Simulation::Simulation() {}








// const Rocket& Simulation::getRocket() const
// {
//     return rocket;
// }


// Rocket& Simulation::getRocket()
// {
//     return rocket;
// }


