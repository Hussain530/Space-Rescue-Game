#ifndef DEBRISSTORM_H
#define DEBRISSTORM_H

#include <string>
#include "Spacecraft.h"
#include "SpaceHazard.h"

// Author: Ayesha Ghazi
class DebrisStorm : public SpaceHazard {
public:
    DebrisStorm();
    virtual std::string getBraceText() const override;
    virtual std::string getDodgeText() const override;
    virtual std::string brace(Spacecraft* ship) override;
    virtual std::string dodge(Spacecraft* ship) override;
};

#endif
