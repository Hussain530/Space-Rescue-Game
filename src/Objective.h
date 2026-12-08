#ifndef OBJECTIVE_H
#define OBJECTIVE_H

#include <string>

enum ObjectiveState { OBJECTIVE_PENDING, OBJECTIVE_DONE, OBJECTIVE_FAILED };

// Author: Ayesha Ghazi
class Objective {
private:
    std::string description;
    ObjectiveState state;

public:
    Objective();
    Objective(const std::string& text);
    std::string getDescription() const;
    ObjectiveState getState() const;
    bool isDone() const;
    bool isFailed() const;
    std::string getMarker() const;
    void complete();
    void fail();
};

#endif
