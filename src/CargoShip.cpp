#include "CargoShip.h"

// Author: Hussain Tafazzul

CargoShip::CargoShip()
    : Spacecraft("Cargo Ship", 2, 90, 3, 80, 2, 120, 2) {
}

std::string CargoShip::getTypeName() const { return "Cargo"; }
std::string CargoShip::getAbilityName() const { return "Field Repair"; }

std::string CargoShip::getAbilityDescription() const {
    return "Free hull repair (+25) using supplies on board (twice per mission).";
}

void CargoShip::useSpecialAbility() {
    spendAbilityUse();
    repair(25);
}

bool CargoShip::canUseAbility() const {
    return Spacecraft::canUseAbility() && getHull() < getMaxHull();
}
