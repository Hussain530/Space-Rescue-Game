#include "SpacecraftFactory.h"
#include "RescueShip.h"
#include "CargoShip.h"
#include "ExplorerShip.h"

// Author: Hussain Tafazzul

int SpacecraftFactory::getShipTypeCount() {
    return 3;
}

Spacecraft* SpacecraftFactory::createShip(int shipType) {
    if (shipType == SHIP_RESCUE) return new RescueShip();
    if (shipType == SHIP_CARGO) return new CargoShip();
    if (shipType == SHIP_EXPLORER) return new ExplorerShip();
    return nullptr;
}
