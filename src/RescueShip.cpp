#include "RescueShip.h"

// Author: Hussain Tafazzul

RescueShip::RescueShip()
    : Spacecraft("Rescue Ship", 4, 80, 4, 60, 4, 70, 1), burnArmed(false) {
}

void RescueShip::resetForMission() {
    Spacecraft::resetForMission();
    burnArmed = false;
}

std::string RescueShip::getTypeName() const { return "Rescue"; }
std::string RescueShip::getAbilityName() const { return "Emergency Burn"; }

std::string RescueShip::getAbilityDescription() const {
    return "Move double distance for one turn (once per mission).";
}

void RescueShip::useSpecialAbility() {
    spendAbilityUse();
    burnArmed = true;
}

bool RescueShip::abilityActsAsMove() const {
    return true;
}

int RescueShip::takeMoveDistance() {
    int distance = getSpeed();
    if (burnArmed) {
        distance = distance * 2;
        burnArmed = false;
    }
    return distance;
}
