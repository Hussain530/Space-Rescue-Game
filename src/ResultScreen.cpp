#include "ResultScreen.h"
#include "Mission.h"
#include "Objective.h"
#include <SFML/Graphics.hpp>

// Author: Ayesha Ghazi

ResultScreen::ResultScreen(ScreenSwitcher* screenSwitcher, MissionControl* missionControl, const sf::Font* screenFont)
    : Screen(screenSwitcher, missionControl, screenFont) {
    addButton("[1] Retry mission", 60.f, 520.f, 260.f, 44.f);
    addButton("[2] Next mission", 340.f, 520.f, 260.f, 44.f);
    addButton("[3] Main menu", 620.f, 520.f, 200.f, 44.f);
    control->saveRecord();
    buttons[1].setEnabled(control->hasNextMission());
}

void ResultScreen::draw(sf::RenderWindow& window) const {
    drawFrame(window, "MISSION RESULT");
    const Mission* mission = control->getMission();
    bool failed = (mission->getStatus() == MISSION_FAILED);

    drawText(window, mission->getTitle(), 60.f, 80.f, 20, COLOR_TEXT);
    if (failed) drawText(window, mission->getStatusName(), 60.f, 112.f, 40, COLOR_RED);
    else drawText(window, mission->getStatusName(), 60.f, 112.f, 40, COLOR_GREEN);

    std::string reasonLines[3];
    int lineCount = wrapText(mission->getEndReason(), 70, reasonLines, 3);
    for (int i = 0; i < lineCount; i++) {
        drawText(window, reasonLines[i], 60.f, 168.f + 22.f * i, 17, COLOR_GRAY);
    }

    if (!failed) {
        int total = mission->getStation()->getAstronautCount();
        drawText(window, padRight("Astronauts saved", 22) + ": " + std::to_string(mission->getSavedCount()) + " / "
                 + std::to_string(total) + "   (+" + std::to_string(mission->getSavedCount() * 100) + ")", 60.f, 240.f, 18, COLOR_TEXT);
        drawText(window, padRight("Fuel remaining", 22) + ": " + std::to_string(mission->getFuelLeft())
                 + "   (+" + std::to_string(mission->getFuelLeft()) + ")", 60.f, 268.f, 18, COLOR_TEXT);
        drawText(window, padRight("Oxygen remaining", 22) + ": " + std::to_string(mission->getOxygenLeft())
                 + "   (+" + std::to_string(mission->getOxygenLeft()) + ")", 60.f, 296.f, 18, COLOR_TEXT);
        drawText(window, padRight("Turns left", 22) + ": " + std::to_string(mission->getTurnsLeft())
                 + "   (+" + std::to_string(mission->getTurnsLeft() * 5) + ")", 60.f, 324.f, 18, COLOR_TEXT);
        drawText(window, padRight("Hull damage", 22) + ": " + std::to_string(mission->getHullDamage())
                 + "   (-" + std::to_string(mission->getHullDamage() * 2) + ")", 60.f, 352.f, 18, COLOR_TEXT);
        drawText(window, "Difficulty multiplier x" + std::to_string(mission->getMultiplier()).substr(0, 3),
                 60.f, 392.f, 18, COLOR_TEXT);
    }
    drawText(window, "Objectives", 480.f, 392.f, 18, COLOR_CYAN);
    for (int i = 0; i < mission->getObjectiveCount(); i++) {
        const Objective* objective = mission->getObjective(i);
        sf::Color color = COLOR_TEXT;
        if (objective->isDone()) color = COLOR_GREEN;
        else if (objective->isFailed()) color = COLOR_RED;
        drawText(window, objective->getMarker() + " " + objective->getDescription(), 480.f, 418.f + 20.f * i, 13, color);
    }
    drawText(window, "SCORE: " + std::to_string(mission->getScore()), 60.f, 424.f, 34, COLOR_YELLOW);
    if (control->hasNextMission()) {
        drawText(window, "The next mission is unlocked.", 60.f, 480.f, 17, COLOR_GREEN);
    }
    drawButtons(window);
}

void ResultScreen::onButtonPressed(int index) {
    if (index == 0) {
        control->startMission(control->getSelectedMission());
        switcher->changeScreen(SCREEN_BRIEFING);
    } else if (index == 1) {
        control->startMission(control->getSelectedMission() + 1);
        switcher->changeScreen(SCREEN_BRIEFING);
    } else if (index == 2) {
        switcher->changeScreen(SCREEN_MENU);
    }
}
