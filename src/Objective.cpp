#include "Objective.h"

// Author: Ayesha Ghazi

Objective::Objective() : description(""), state(OBJECTIVE_PENDING) {
}

Objective::Objective(const std::string& text) : description(text), state(OBJECTIVE_PENDING) {
}

std::string Objective::getDescription() const { return description; }
ObjectiveState Objective::getState() const { return state; }
bool Objective::isDone() const { return state == OBJECTIVE_DONE; }
bool Objective::isFailed() const { return state == OBJECTIVE_FAILED; }

std::string Objective::getMarker() const {
    if (state == OBJECTIVE_DONE) return "[x]";
    if (state == OBJECTIVE_FAILED) return "[!]";
    return "[ ]";
}

void Objective::complete() {
    if (state == OBJECTIVE_PENDING) state = OBJECTIVE_DONE;
}

void Objective::fail() {
    if (state == OBJECTIVE_PENDING) state = OBJECTIVE_FAILED;
}
