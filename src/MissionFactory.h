#ifndef MISSIONFACTORY_H
#define MISSIONFACTORY_H

#include <string>
#include "Mission.h"

// Author: Ayesha Ghazi
class MissionFactory {
public:
    static int getMissionCount();
    static std::string getTitle(int index);
    static std::string getDifficultyName(int index);
    static int getUnlockScore(int index);
    static Mission* createMission(int index);
};

#endif
