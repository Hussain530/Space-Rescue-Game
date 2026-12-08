#include "SpaceStation.h"

// Author: Hussain Tafazzul

SpaceStation::SpaceStation() : name("Station"), astronautCount(0) {
    for (int i = 0; i < MAX_ASTRONAUTS; i++) astronauts[i] = nullptr;
}

SpaceStation::SpaceStation(const std::string& stationName) : name(stationName), astronautCount(0) {
    for (int i = 0; i < MAX_ASTRONAUTS; i++) astronauts[i] = nullptr;
}

SpaceStation::SpaceStation(const SpaceStation& other) : name(other.name), astronautCount(other.astronautCount) {
    for (int i = 0; i < MAX_ASTRONAUTS; i++) astronauts[i] = nullptr;
    for (int i = 0; i < astronautCount; i++) {
        astronauts[i] = new Astronaut(*other.astronauts[i]);
    }
}

SpaceStation& SpaceStation::operator=(const SpaceStation& other) {
    if (this == &other) return *this;
    for (int i = 0; i < astronautCount; i++) {
        delete astronauts[i];
    }
    name = other.name;
    astronautCount = other.astronautCount;
    for (int i = 0; i < MAX_ASTRONAUTS; i++) astronauts[i] = nullptr;
    for (int i = 0; i < astronautCount; i++) {
        astronauts[i] = new Astronaut(*other.astronauts[i]);
    }
    return *this;
}

SpaceStation::~SpaceStation() {
    for (int i = 0; i < astronautCount; i++) {
        delete astronauts[i];
    }
}

std::string SpaceStation::getName() const { return name; }
int SpaceStation::getAstronautCount() const { return astronautCount; }

void SpaceStation::addAstronaut(const std::string& astronautName, Priority priority, int hours) {
    if (astronautCount >= MAX_ASTRONAUTS) return;
    astronauts[astronautCount] = new Astronaut(astronautName, priority, hours);
    astronautCount++;
}

void SpaceStation::addAstronaut(const Astronaut& astronaut) {
    if (astronautCount >= MAX_ASTRONAUTS) return;
    astronauts[astronautCount] = new Astronaut(astronaut);
    astronautCount++;
}

Astronaut* SpaceStation::getAstronaut(int index) {
    if (index < 0 || index >= astronautCount) return nullptr;
    return astronauts[index];
}

const Astronaut* SpaceStation::getAstronaut(int index) const {
    if (index < 0 || index >= astronautCount) return nullptr;
    return astronauts[index];
}

int SpaceStation::countWaiting() const {
    int count = 0;
    for (int i = 0; i < astronautCount; i++) {
        if (astronauts[i]->isWaiting()) count++;
    }
    return count;
}

bool SpaceStation::hasLostHighPriority() const {
    for (int i = 0; i < astronautCount; i++) {
        if (astronauts[i]->isHighPriority() && astronauts[i]->getStatus() == STATUS_LOST) return true;
    }
    return false;
}

bool SpaceStation::allHighPriorityAboard() const {
    for (int i = 0; i < astronautCount; i++) {
        if (astronauts[i]->isHighPriority() && astronauts[i]->getStatus() != STATUS_ABOARD) return false;
    }
    return true;
}

std::string SpaceStation::tickOxygen() {
    std::string text = "";
    for (int i = 0; i < astronautCount; i++) {
        if (astronauts[i]->isWaiting()) {
            astronauts[i]->loseOneHour();
            if (astronauts[i]->getStatus() == STATUS_LOST) {
                text = text + astronauts[i]->getName() + " ran out of air! ";
            }
        }
    }
    return text;
}
