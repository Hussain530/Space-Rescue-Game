#include "ConfirmScreen.h"
#include "Mission.h"
#include <SFML/Graphics.hpp>

// Author: Hussain Tafazzul

ConfirmScreen::ConfirmScreen(ScreenSwitcher* screenSwitcher, MissionControl* missionControl, const sf::Font* screenFont)
    : Screen(screenSwitcher, missionControl, screenFont) {
    addButton("[1] Yes, do it", 60.f, 400.f, 360.f, 48.f);
    addButton("[2] No, go back", 450.f, 400.f, 360.f, 48.f);
}

void ConfirmScreen::draw(sf::RenderWindow& window) const {
    drawFrame(window, "Are you sure?");
    const Mission* mission = control->getMission();
    ConfirmAction action = control->getPendingAction();
    std::string question = "";
    std::string detail = "";
    sf::Color color = COLOR_YELLOW;
    if (action == ACTION_REPAIR) {
        question = "Repair the hull?";
        detail = "It costs " + std::to_string(mission->getRepairCost()) + " credits, adds "
                 + std::to_string(REPAIR_AMOUNT) + " hull and ends your turn.";
    } else if (action == ACTION_REFUEL) {
        question = "Refuel the ship?";
        detail = "It costs " + std::to_string(mission->getRefuelCost()) + " credits, adds "
                 + std::to_string(REFUEL_AMOUNT) + " fuel from the depot and ends your turn.";
    } else if (action == ACTION_ABORT) {
        question = "Abort the mission?";
        detail = "The mission ends as a FAILURE and scores 0. This cannot be undone.";
        color = COLOR_RED;
    }
    drawText(window, question, 60.f, 120.f, 34, color);
    std::string lines[3];
    int lineCount = wrapText(detail, 60, lines, 3);
    for (int i = 0; i < lineCount; i++) {
        drawText(window, lines[i], 60.f, 190.f + 26.f * i, 20, COLOR_TEXT);
    }
    drawText(window, "Credits now: " + std::to_string(mission->getCredits()), 60.f, 300.f, 18, COLOR_CYAN);
    drawButtons(window);
}

void ConfirmScreen::onButtonPressed(int index) {
    Mission* mission = control->getMission();
    if (index == 0) {
        ConfirmAction action = control->getPendingAction();
        control->setPendingAction(ACTION_NONE);
        if (action == ACTION_REPAIR) mission->repairShip();
        else if (action == ACTION_REFUEL) mission->refuelShip();
        else if (action == ACTION_ABORT) mission->abortMission();
        goToNextScreen();
    } else if (index == 1) {
        control->setPendingAction(ACTION_NONE);
        switcher->changeScreen(SCREEN_TURN);
    }
}
