#include "DebrisStorm.h"
#include <cstdlib>

// Author: Ayesha Ghazi

DebrisStorm::DebrisStorm() : SpaceHazard("DEBRIS STORM", 3) {
}

std::string DebrisStorm::getBraceText() const {
    return "hull -30";
}

std::string DebrisStorm::getDodgeText() const {
    return "fuel -15, 50% chance of hull -15";
}

std::string DebrisStorm::brace(Spacecraft* ship) {
    ship->damageHull(30);
    return "You braced. Debris hammers the ship: hull -30.";
}

std::string DebrisStorm::dodge(Spacecraft* ship) {
    ship->useFuel(15);
    if (rand() % 2 == 0) {
        return "You slipped through the debris! Fuel -15.";
    }
    ship->damageHull(15);
    return "Debris clipped the ship: fuel -15, hull -15.";
}
