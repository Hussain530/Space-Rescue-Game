#include "AsteroidField.h"
#include <cstdlib>

// Author: Ayesha Ghazi

AsteroidField::AsteroidField() : SpaceHazard("ASTEROID FIELD", 2) {
}

std::string AsteroidField::getBraceText() const {
    return "hull -20";
}

std::string AsteroidField::getDodgeText() const {
    return "fuel -12, 50% chance of hull -10";
}

std::string AsteroidField::brace(Spacecraft* ship) {
    ship->damageHull(20);
    return "You braced. Rocks hit the hull: hull -20.";
}

std::string AsteroidField::dodge(Spacecraft* ship) {
    ship->useFuel(12);
    if (rand() % 2 == 0) {
        return "You dodged the rocks! Fuel -12.";
    }
    ship->damageHull(10);
    return "A rock grazed the hull: fuel -12, hull -10.";
}
