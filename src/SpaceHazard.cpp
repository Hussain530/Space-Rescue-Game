#include "SpaceHazard.h"

// Author: Hussain Tafazzul

int SpaceHazard::hazardsCreated = 0;

SpaceHazard::SpaceHazard() : name("Hazard"), severity(1) {
    hazardsCreated++;
}

SpaceHazard::SpaceHazard(const std::string& hazardName, int hazardSeverity)
    : name(hazardName), severity(hazardSeverity) {
    hazardsCreated++;
}

SpaceHazard::~SpaceHazard() {
}

std::string SpaceHazard::getName() const { return name; }
int SpaceHazard::getSeverity() const { return severity; }
int SpaceHazard::getHazardsCreated() { return hazardsCreated; }
