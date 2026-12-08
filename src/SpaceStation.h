#ifndef SPACESTATION_H
#define SPACESTATION_H

#include <string>
#include "Astronaut.h"

const int MAX_ASTRONAUTS = 6;

// Author: Hussain Tafazzul
class SpaceStation {
private:
    std::string name;
    Astronaut* astronauts[MAX_ASTRONAUTS];
    int astronautCount;

public:
    SpaceStation();
    SpaceStation(const std::string& stationName);
    SpaceStation(const SpaceStation& other);
    SpaceStation& operator=(const SpaceStation& other);
    ~SpaceStation();

    std::string getName() const;
    int getAstronautCount() const;

    void addAstronaut(const std::string& astronautName, Priority priority, int hours);
    void addAstronaut(const Astronaut& astronaut);

    Astronaut* getAstronaut(int index);
    const Astronaut* getAstronaut(int index) const;

    int countWaiting() const;
    bool hasLostHighPriority() const;
    bool allHighPriorityAboard() const;
    std::string tickOxygen();
};

#endif
