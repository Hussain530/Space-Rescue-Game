#include "SystemMalfunction.h"
#include <cstdlib>

// Author: Ayesha Ghazi

SystemMalfunction::SystemMalfunction() : SpaceHazard("SYSTEM MALFUNCTION", 2) {
}

std::string SystemMalfunction::getBraceText() const {
    return "oxygen -6, fuel -6";
}

std::string SystemMalfunction::getDodgeText() const {
    return "hull -8, 50% chance of fuel -15";
}

std::string SystemMalfunction::brace(Spacecraft* ship) {
    ship->useOxygen(6);
    ship->useFuel(6);
    return "You rebooted the systems: oxygen -6, fuel -6.";
}

std::string SystemMalfunction::dodge(Spacecraft* ship) {
    ship->damageHull(8);
    if (rand() % 2 == 0) {
        return "You rerouted the power by hand: hull -8.";
    }
    ship->useFuel(15);
    return "A power surge hit the engines: hull -8, fuel -15.";
}
