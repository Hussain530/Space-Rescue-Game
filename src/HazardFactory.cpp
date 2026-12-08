#include "HazardFactory.h"
#include "AsteroidField.h"
#include "SolarFlare.h"
#include "DebrisStorm.h"
#include "SystemMalfunction.h"
#include <cstdlib>

// Author: Ayesha Ghazi

SpaceHazard* HazardFactory::createRandomHazard() {
    int pick = rand() % 4;
    if (pick == 0) return new AsteroidField();
    if (pick == 1) return new SolarFlare();
    if (pick == 2) return new DebrisStorm();
    return new SystemMalfunction();
}
