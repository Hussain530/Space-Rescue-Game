#include "Astronaut.h"

// Author: Ayesha Ghazi

Astronaut::Astronaut()
    : name("Unknown"), priority(PRIORITY_LOW), oxygenHours(0), status(STATUS_WAITING) {
}

Astronaut::Astronaut(const std::string& astronautName, Priority astronautPriority, int hours)
    : name(astronautName), priority(astronautPriority), oxygenHours(hours), status(STATUS_WAITING) {
}

std::string Astronaut::getName() const { return name; }
Priority Astronaut::getPriority() const { return priority; }
int Astronaut::getOxygenHours() const { return oxygenHours; }
AstronautStatus Astronaut::getStatus() const { return status; }
bool Astronaut::isWaiting() const { return status == STATUS_WAITING; }
bool Astronaut::isHighPriority() const { return priority == PRIORITY_HIGH; }

std::string Astronaut::getPriorityName() const {
    if (priority == PRIORITY_HIGH) return "HIGH";
    if (priority == PRIORITY_MEDIUM) return "MEDIUM";
    return "LOW";
}

std::string Astronaut::getStatusName() const {
    if (status == STATUS_WAITING) return "Waiting";
    if (status == STATUS_ABOARD) return "Aboard";
    if (status == STATUS_RESCUED) return "Rescued";
    return "Lost";
}

void Astronaut::loadOnShip() {
    status = STATUS_ABOARD;
}

void Astronaut::rescue() {
    status = STATUS_RESCUED;
}

void Astronaut::loseOneHour() {
    if (status != STATUS_WAITING) return;
    oxygenHours = oxygenHours - 1;
    if (oxygenHours <= 0) {
        oxygenHours = 0;
        status = STATUS_LOST;
    }
}

bool Astronaut::operator==(const Astronaut& other) const {
    return name == other.name;
}

std::ostream& operator<<(std::ostream& out, const Astronaut& astronaut) {
    out << astronaut.getName() << " (" << astronaut.getPriorityName() << ", "
        << astronaut.getOxygenHours() << " h of air, " << astronaut.getStatusName() << ")";
    return out;
}
