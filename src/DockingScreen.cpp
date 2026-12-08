#include "DockingScreen.h"
#include "Spacecraft.h"
#include "Astronaut.h"
#include "Mission.h"
#include <SFML/Graphics.hpp>

// Author: Ayesha Ghazi

DockingScreen::DockingScreen(ScreenSwitcher* screenSwitcher, MissionControl* missionControl, const sf::Font* screenFont)
    : Screen(screenSwitcher, missionControl, screenFont), note("") {
    for (int i = 0; i < MAX_ASTRONAUTS; i++) chosen[i] = false;

    int count = control->getMission()->getStation()->getAstronautCount();
    for (int i = 0; i < count; i++) {
        addButton("", 60.f, 150.f + 52.f * i, 740.f, 44.f);
    }
    addButton("", 60.f, 150.f + 52.f * count + 10.f, 360.f, 44.f);
    addButton("", 440.f, 150.f + 52.f * count + 10.f, 240.f, 44.f);
    refreshLabels();
}

int DockingScreen::countChosen() const {
    int count = 0;
    for (int i = 0; i < MAX_ASTRONAUTS; i++) {
        if (chosen[i]) count++;
    }
    return count;
}

void DockingScreen::refreshLabels() {
    const SpaceStation* station = control->getMission()->getStation();
    int count = station->getAstronautCount();
    for (int i = 0; i < count; i++) {
        const Astronaut* a = station->getAstronaut(i);
        std::string text = "[" + std::to_string(i + 1) + "] ";
        if (chosen[i]) text = text + "[x] ";
        else text = text + "[ ] ";
        text = text + padRight(a->getName(), 18) + padRight(a->getPriorityName(), 8);
        if (a->isWaiting()) text = text + "oxygen " + std::to_string(a->getOxygenHours()) + " h";
        else text = text + a->getStatusName();
        buttons[i].setLabel(text);
        buttons[i].setEnabled(a->isWaiting());
    }
    buttons[count].setLabel("[" + std::to_string(count + 1) + "] Confirm and undock");
    buttons[count].setEnabled(countChosen() > 0);
    buttons[count + 1].setLabel("[" + std::to_string(count + 2) + "] Cancel");
}

void DockingScreen::draw(sf::RenderWindow& window) const {
    drawFrame(window, "Station Docking");
    const Mission* mission = control->getMission();
    const Spacecraft* ship = mission->getShip();

    drawText(window, "DOCKED AT " + mission->getStation()->getName(), 60.f, 80.f, 22, COLOR_YELLOW);
    drawText(window, "Free seats: " + std::to_string(ship->getFreeSeats()) + "    Selected: " + std::to_string(countChosen()),
             60.f, 114.f, 17, COLOR_TEXT);
    drawText(window, note, 60.f, 540.f, 16, COLOR_ORANGE);
    drawButtons(window);
}

void DockingScreen::onButtonPressed(int index) {
    Mission* mission = control->getMission();
    int count = mission->getStation()->getAstronautCount();

    if (index < count) {
        note = "";
        if (chosen[index]) {
            chosen[index] = false;
        } else if (countChosen() >= mission->getShip()->getFreeSeats()) {
            note = "The ship is full. Unselect someone first.";
        } else {
            chosen[index] = true;
        }
        refreshLabels();
    } else if (index == count) {
        int picked[MAX_ASTRONAUTS];
        int pickedCount = 0;
        for (int i = 0; i < count; i++) {
            if (chosen[i]) {
                picked[pickedCount] = i;
                pickedCount++;
            }
        }
        mission->dockAstronauts(picked, pickedCount);
        goToNextScreen();
    } else {
        switcher->changeScreen(SCREEN_TURN);
    }
}
