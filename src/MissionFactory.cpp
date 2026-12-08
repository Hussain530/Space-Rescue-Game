#include "MissionFactory.h"
#include "Astronaut.h"

// Author: Ayesha Ghazi

int MissionFactory::getMissionCount() {
    return MISSION_COUNT;
}

std::string MissionFactory::getTitle(int index) {
    if (index == 0) return "Station K-17";
    if (index == 1) return "Orbital Lab Theta";
    return "Deep Space Outpost";
}

std::string MissionFactory::getDifficultyName(int index) {
    if (index == 0) return "Easy";
    if (index == 1) return "Medium";
    return "Hard";
}

int MissionFactory::getUnlockScore(int index) {
    if (index == 1) return 200;
    if (index == 2) return 250;
    return 0;
}

Mission* MissionFactory::createMission(int index) {
    Mission* mission = nullptr;
    if (index == 0) {

        mission = new Mission("Station K-17", "Easy", 1.0, 14, 500, 10, 25, 6, 60, 50, 40, 90);
        mission->addStationAstronaut("Dr. Amara Khan", PRIORITY_HIGH, 6);
        mission->addStationAstronaut("Eng. Leo Park", PRIORITY_MEDIUM, 8);
        mission->addStationAstronaut("Tech. Sana Ali", PRIORITY_LOW, 10);
    } else if (index == 1) {
        mission = new Mission("Orbital Lab Theta", "Medium", 1.5, 16, 450, 12, 30, 8, 65, 60, 50, 90);
        mission->addStationAstronaut("Dr. Mei Lin", PRIORITY_HIGH, 9);
        mission->addStationAstronaut("Eng. Tariq Aziz", PRIORITY_MEDIUM, 10);
        mission->addStationAstronaut("Pilot Nora Quinn", PRIORITY_MEDIUM, 11);
        mission->addStationAstronaut("Tech. Ben Ortiz", PRIORITY_LOW, 12);
    } else if (index == 2) {
        mission = new Mission("Deep Space Outpost", "Hard", 2.0, 12, 400, 14, 35, 9, 70, 80, 60, 60);
        mission->addStationAstronaut("Cmdr. Elena Volkov", PRIORITY_HIGH, 7);
        mission->addStationAstronaut("Dr. Kofi Mensah", PRIORITY_HIGH, 8);
        mission->addStationAstronaut("Eng. Hana Sato", PRIORITY_MEDIUM, 9);
        mission->addStationAstronaut("Tech. Luis Vega", PRIORITY_LOW, 10);
    }
    return mission;
}
