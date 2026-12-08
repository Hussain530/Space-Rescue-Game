#ifndef RESCUESHIP_H
#define RESCUESHIP_H

#include <string>
#include "Spacecraft.h"

// Author: Hussain Tafazzul
class RescueShip : public Spacecraft {
private:
    bool burnArmed;

public:
    RescueShip();
    virtual void resetForMission() override;
    virtual std::string getTypeName() const override;
    virtual std::string getAbilityName() const override;
    virtual std::string getAbilityDescription() const override;
    virtual void useSpecialAbility() override;
    virtual bool abilityActsAsMove() const override;
    virtual int takeMoveDistance() override;
};

#endif
