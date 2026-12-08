#ifndef HAZARDFACTORY_H
#define HAZARDFACTORY_H

#include "SpaceHazard.h"

// Author: Ayesha Ghazi
class HazardFactory {
public:
    static SpaceHazard* createRandomHazard();
};

#endif
