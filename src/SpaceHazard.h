#ifndef SPACEHAZARD_H
#define SPACEHAZARD_H

#include <string>
#include "Spacecraft.h"

// Author: Hussain Tafazzul
class SpaceHazard {
private:
    std::string name;
    int severity;
    static int hazardsCreated;

public:
    SpaceHazard();
    SpaceHazard(const std::string& hazardName, int hazardSeverity);
    virtual ~SpaceHazard();

    std::string getName() const;
    int getSeverity() const;
    static int getHazardsCreated();

    virtual std::string getBraceText() const = 0;
    virtual std::string getDodgeText() const = 0;
    virtual std::string brace(Spacecraft* ship) = 0;
    virtual std::string dodge(Spacecraft* ship) = 0;
};

#endif
