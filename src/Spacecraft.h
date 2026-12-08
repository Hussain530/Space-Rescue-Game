#ifndef SPACECRAFT_H
#define SPACECRAFT_H

#include <string>
#include "Astronaut.h"

const int REPAIR_AMOUNT = 20;
const int REFUEL_AMOUNT = 30;
const int MAX_SEATS = 4;

// Author: Hussain Tafazzul
class Spacecraft {
private:
    std::string name;
    int speed;
    int fuel;
    int maxFuel;
    int fuelPerSector;
    int oxygen;
    int maxOxygen;
    int seats;
    int hull;
    int maxHull;
    int abilityUses;
    int maxAbilityUses;
    Astronaut* aboard[MAX_SEATS];
    int aboardCount;
    static int shipsCreated;

protected:
    void spendAbilityUse();

public:
    Spacecraft();
    Spacecraft(const std::string& shipName, int shipSpeed, int fuelCapacity, int fuelUsePerSector,
               int oxygenCapacity, int seatCount, int hullStrength, int abilityCount);
    virtual ~Spacecraft();

    std::string getName() const;
    int getSpeed() const;
    int getFuel() const;
    int getMaxFuel() const;
    int getFuelPerSector() const;
    int getOxygen() const;
    int getMaxOxygen() const;
    int getSeats() const;
    int getHull() const;
    int getMaxHull() const;
    int getAbilityUses() const;
    static int getShipsCreated();

    void refuel();
    void refuel(int amount);
    void repair();
    void repair(int amount);

    void useFuel(int amount);
    void useOxygen(int amount);
    void damageHull(int amount);

    void addAstronaut(Astronaut* astronaut);
    int getAstronautCount() const;
    Astronaut* getAstronaut(int index) const;
    int getFreeSeats() const;
    void clearAstronauts();

    virtual void resetForMission();

    virtual std::string getTypeName() const = 0;
    virtual std::string getAbilityName() const = 0;
    virtual std::string getAbilityDescription() const = 0;
    virtual void useSpecialAbility() = 0;
    virtual bool canUseAbility() const;
    virtual bool abilityActsAsMove() const;
    virtual int takeMoveDistance();
    virtual bool isScanCharged() const;
    virtual void clearScan();
};

#endif
