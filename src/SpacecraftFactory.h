#ifndef SPACECRAFTFACTORY_H
#define SPACECRAFTFACTORY_H

#include "Spacecraft.h"

const int SHIP_RESCUE = 0;
const int SHIP_CARGO = 1;
const int SHIP_EXPLORER = 2;

// Author: Hussain Tafazzul
class SpacecraftFactory {
public:
    static int getShipTypeCount();
    static Spacecraft* createShip(int shipType);
};

#endif
