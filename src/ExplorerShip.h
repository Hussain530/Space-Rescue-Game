#ifndef EXPLORERSHIP_H
#define EXPLORERSHIP_H

#include <string>
#include "Spacecraft.h"

// Author: Hussain Tafazzul
class ExplorerShip : public Spacecraft {
private:
    bool scanCharged;

public:
    ExplorerShip();
    virtual void resetForMission() override;
    virtual std::string getTypeName() const override;
    virtual std::string getAbilityName() const override;
    virtual std::string getAbilityDescription() const override;
    virtual void useSpecialAbility() override;
    virtual bool canUseAbility() const override;
    virtual bool isScanCharged() const override;
    virtual void clearScan() override;
};

#endif
