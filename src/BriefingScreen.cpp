#include "BriefingScreen.h"
#include "SpaceStation.h"
#include "Astronaut.h"
#include "Mission.h"
#include "Objective.h"
#include <SFML/Graphics.hpp>

// Author: Ayesha Ghazi, Hussain Tafazzul

BriefingScreen::BriefingScreen(ScreenSwitcher* screenSwitcher, MissionControl* missionControl, const sf::Font* screenFont)
    : Screen(screenSwitcher, missionControl, screenFont) {
    addButton("[1] Choose spacecraft", 60.f, 540.f, 300.f, 44.f);
    addButton("[2] Back", 380.f, 540.f, 200.f, 44.f);
}

void BriefingScreen::draw(sf::RenderWindow& window) const {
    drawFrame(window, "Mission Briefing");
    const Mission* mission = control->getMission();
    if (mission == nullptr) return;

    drawText(window, "DISTRESS SIGNAL: " + mission->getTitle(), 60.f, 80.f, 24, COLOR_YELLOW);
    drawText(window, "Difficulty: " + mission->getDifficultyName() + "     Deadline: "
             + std::to_string(mission->getDeadline()) + " turns", 60.f, 120.f, 17, COLOR_TEXT);
    drawText(window, "Routes: Main " + std::to_string(mission->getMainLength()) + " sectors ("
             + std::to_string(mission->getMainHazardChance()) + "% hazard chance), refuel depot near sector 5",
             60.f, 146.f, 17, COLOR_TEXT);
    drawText(window, "        Shortcut " + std::to_string(mission->getShortcutLength()) + " sectors ("
             + std::to_string(mission->getShortcutHazardChance()) + "% hazard chance)", 60.f, 170.f, 17, COLOR_TEXT);
    drawText(window, "Budget: " + std::to_string(mission->getCredits()) + " credits   Repair: "
             + std::to_string(mission->getRepairCost()) + " cr   Refuel: " + std::to_string(mission->getRefuelCost()) + " cr",
             60.f, 194.f, 17, COLOR_TEXT);

    drawText(window, "Stranded astronauts (oxygen in hours):", 60.f, 244.f, 18, COLOR_CYAN);
    const SpaceStation* station = mission->getStation();
    for (int i = 0; i < station->getAstronautCount(); i++) {
        const Astronaut* a = station->getAstronaut(i);
        sf::Color color = COLOR_GREEN;
        if (a->isHighPriority()) color = COLOR_RED;
        else if (a->getPriority() == PRIORITY_MEDIUM) color = COLOR_YELLOW;
        drawText(window, std::to_string(i + 1) + ". " + padRight(a->getName(), 20) + padRight(a->getPriorityName(), 8)
                 + "oxygen " + std::to_string(a->getOxygenHours()) + " h", 60.f, 276.f + 28.f * i, 17, color);
    }

    drawText(window, "Objectives:", 60.f, 410.f, 18, COLOR_CYAN);
    for (int i = 0; i < mission->getObjectiveCount(); i++) {
        drawText(window, "- " + mission->getObjective(i)->getDescription(), 60.f, 440.f + 24.f * i, 17, COLOR_TEXT);
    }
    drawButtons(window);
}

void BriefingScreen::onButtonPressed(int index) {
    if (index == 0) switcher->changeScreen(SCREEN_SHIP_SELECT);
    else if (index == 1) switcher->changeScreen(SCREEN_MISSION_SELECT);
}
