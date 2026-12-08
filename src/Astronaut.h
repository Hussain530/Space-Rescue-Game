#ifndef ASTRONAUT_H
#define ASTRONAUT_H

#include <string>
#include <iostream>

enum Priority { PRIORITY_LOW, PRIORITY_MEDIUM, PRIORITY_HIGH };
enum AstronautStatus { STATUS_WAITING, STATUS_ABOARD, STATUS_RESCUED, STATUS_LOST };

// Author: Ayesha Ghazi
class Astronaut {
private:
    std::string name;
    Priority priority;
    int oxygenHours;
    AstronautStatus status;

public:
    Astronaut();
    Astronaut(const std::string& astronautName, Priority astronautPriority, int hours);

    std::string getName() const;
    Priority getPriority() const;
    std::string getPriorityName() const;
    int getOxygenHours() const;
    AstronautStatus getStatus() const;
    std::string getStatusName() const;
    bool isWaiting() const;
    bool isHighPriority() const;

    void loadOnShip();
    void rescue();
    void loseOneHour();

    bool operator==(const Astronaut& other) const;
};

std::ostream& operator<<(std::ostream& out, const Astronaut& astronaut);

#endif
