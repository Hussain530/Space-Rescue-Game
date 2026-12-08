#include "Spacecraft.h"

// Author: Hussain Tafazzul

int Spacecraft::shipsCreated = 0;

Spacecraft::Spacecraft()
    : name("Ship"), speed(1), fuel(50), maxFuel(50), fuelPerSector(1), oxygen(50), maxOxygen(50),
      seats(1), hull(50), maxHull(50), abilityUses(0), maxAbilityUses(0), aboardCount(0) {
    for (int i = 0; i < MAX_SEATS; i++) aboard[i] = nullptr;
    shipsCreated++;
}

Spacecraft::Spacecraft(const std::string& shipName, int shipSpeed, int fuelCapacity, int fuelUsePerSector,
                       int oxygenCapacity, int seatCount, int hullStrength, int abilityCount)
    : name(shipName), speed(shipSpeed), fuel(fuelCapacity), maxFuel(fuelCapacity),
      fuelPerSector(fuelUsePerSector), oxygen(oxygenCapacity), maxOxygen(oxygenCapacity),
      seats(seatCount), hull(hullStrength), maxHull(hullStrength),
      abilityUses(abilityCount), maxAbilityUses(abilityCount), aboardCount(0) {
    for (int i = 0; i < MAX_SEATS; i++) aboard[i] = nullptr;
    shipsCreated++;
}

Spacecraft::~Spacecraft() {
}

std::string Spacecraft::getName() const { return name; }
int Spacecraft::getSpeed() const { return speed; }
int Spacecraft::getFuel() const { return fuel; }
int Spacecraft::getMaxFuel() const { return maxFuel; }
int Spacecraft::getFuelPerSector() const { return fuelPerSector; }
int Spacecraft::getOxygen() const { return oxygen; }
int Spacecraft::getMaxOxygen() const { return maxOxygen; }
int Spacecraft::getSeats() const { return seats; }
int Spacecraft::getHull() const { return hull; }
int Spacecraft::getMaxHull() const { return maxHull; }
int Spacecraft::getAbilityUses() const { return abilityUses; }
int Spacecraft::getShipsCreated() { return shipsCreated; }

void Spacecraft::refuel() {
    refuel(REFUEL_AMOUNT);
}

void Spacecraft::refuel(int amount) {
    fuel = fuel + amount;
    if (fuel > maxFuel) fuel = maxFuel;
}

void Spacecraft::repair() {
    repair(REPAIR_AMOUNT);
}

void Spacecraft::repair(int amount) {
    hull = hull + amount;
    if (hull > maxHull) hull = maxHull;
}

void Spacecraft::useFuel(int amount) {
    fuel = fuel - amount;
    if (fuel < 0) fuel = 0;
}

void Spacecraft::useOxygen(int amount) {
    oxygen = oxygen - amount;
    if (oxygen < 0) oxygen = 0;
}

void Spacecraft::damageHull(int amount) {
    hull = hull - amount;
    if (hull < 0) hull = 0;
}

void Spacecraft::addAstronaut(Astronaut* astronaut) {
    if (aboardCount < seats && aboardCount < MAX_SEATS) {
        aboard[aboardCount] = astronaut;
        aboardCount++;
    }
}

int Spacecraft::getAstronautCount() const { return aboardCount; }

Astronaut* Spacecraft::getAstronaut(int index) const {
    if (index < 0 || index >= aboardCount) return nullptr;
    return aboard[index];
}

int Spacecraft::getFreeSeats() const { return seats - aboardCount; }

void Spacecraft::clearAstronauts() {
    for (int i = 0; i < MAX_SEATS; i++) aboard[i] = nullptr;
    aboardCount = 0;
}

void Spacecraft::spendAbilityUse() {
    if (abilityUses > 0) abilityUses--;
}

void Spacecraft::resetForMission() {
    fuel = maxFuel;
    oxygen = maxOxygen;
    hull = maxHull;
    abilityUses = maxAbilityUses;
    clearAstronauts();
}

bool Spacecraft::canUseAbility() const {
    return abilityUses > 0;
}

bool Spacecraft::abilityActsAsMove() const {
    return false;
}

int Spacecraft::takeMoveDistance() {
    return speed;
}

bool Spacecraft::isScanCharged() const {
    return false;
}

void Spacecraft::clearScan() {
}
