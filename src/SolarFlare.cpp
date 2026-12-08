#include "SolarFlare.h"
#include <cstdlib>

// Author: Ayesha Ghazi

SolarFlare::SolarFlare() : SpaceHazard("SOLAR FLARE", 1) {
}

std::string SolarFlare::getBraceText() const {
    return "oxygen -8";
}

std::string SolarFlare::getDodgeText() const {
    return "fuel -8, 50% chance of oxygen -4";
}

std::string SolarFlare::brace(Spacecraft* ship) {
    ship->useOxygen(8);
    return "You braced. The flare burns the air tanks: oxygen -8.";
}

std::string SolarFlare::dodge(Spacecraft* ship) {
    ship->useFuel(8);
    if (rand() % 2 == 0) {
        return "You flew out of the flare! Fuel -8.";
    }
    ship->useOxygen(4);
    return "The flare caught you: fuel -8, oxygen -4.";
}
