#include "ExplorerShip.h"

// Author: Hussain Tafazzul

ExplorerShip::ExplorerShip()
    : Spacecraft("Explorer Ship", 3, 75, 3, 60, 3, 90, 2), scanCharged(false) {
}

void ExplorerShip::resetForMission() {
    Spacecraft::resetForMission();
    scanCharged = false;
}

std::string ExplorerShip::getTypeName() const { return "Explorer"; }
std::string ExplorerShip::getAbilityName() const { return "Deep Scan"; }

std::string ExplorerShip::getAbilityDescription() const {
    return "Scans the next 3 sectors and shows their hazards (twice per mission).";
}

void ExplorerShip::useSpecialAbility() {
    spendAbilityUse();
    scanCharged = true;
}

bool ExplorerShip::canUseAbility() const {
    return Spacecraft::canUseAbility() && !scanCharged;
}

bool ExplorerShip::isScanCharged() const {
    return scanCharged;
}

void ExplorerShip::clearScan() {
    scanCharged = false;
}
