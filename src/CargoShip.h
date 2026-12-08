#ifndef CARGOSHIP_H
#define CARGOSHIP_H

#include <string>
#include "Spacecraft.h"

// Author: Hussain Tafazzul
class CargoShip : public Spacecraft {
public:
    CargoShip();
    virtual std::string getTypeName() const override;
    virtual std::string getAbilityName() const override;
    virtual std::string getAbilityDescription() const override;
    virtual void useSpecialAbility() override;
    virtual bool canUseAbility() const override;
};

#endif
