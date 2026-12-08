#include "TurnScreen.h"
#include "Spacecraft.h"
#include "SpaceStation.h"
#include "Astronaut.h"
#include "Mission.h"
#include "SpaceHazard.h"
#include "Objective.h"
#include <SFML/Graphics.hpp>

// Author: Hussain Tafazzul

TurnScreen::TurnScreen(ScreenSwitcher* screenSwitcher, MissionControl* missionControl, const sf::Font* screenFont)
    : Screen(screenSwitcher, missionControl, screenFont) {
    const Mission* mission = control->getMission();
    const Spacecraft* ship = mission->getShip();

    addButton("[1] Move", 60.f, 440.f, 380.f, 42.f);
    addButton("[2] Repair (" + std::to_string(mission->getRepairCost()) + " cr, +"
              + std::to_string(REPAIR_AMOUNT) + " hull)", 450.f, 440.f, 380.f, 42.f);
    addButton("[3] Refuel (" + std::to_string(mission->getRefuelCost()) + " cr, +"
              + std::to_string(REFUEL_AMOUNT) + " fuel)", 60.f, 490.f, 380.f, 42.f);
    addButton("[4] " + ship->getAbilityName() + " (" + std::to_string(ship->getAbilityUses()) + " left)",
              450.f, 490.f, 380.f, 42.f);
    addButton("[5] Dock and rescue", 60.f, 540.f, 380.f, 42.f);
    addButton("[6] Abort mission", 450.f, 540.f, 380.f, 42.f);

    buttons[0].setEnabled(mission->canMove());
    buttons[1].setEnabled(mission->canRepair());
    buttons[2].setEnabled(mission->canRefuel());
    buttons[3].setEnabled(mission->canUseAbility());
    buttons[4].setEnabled(mission->canDock());
    buttons[5].setEnabled(mission->canAbort());
}

void TurnScreen::drawRouteMap(sf::RenderWindow& window, float y) const {
    const Mission* mission = control->getMission();
    const float left = 90.f;
    const float right = 800.f;

    sf::RectangleShape line(sf::Vector2f(right - left, 3.f));
    line.setPosition(left, y);
    line.setFillColor(COLOR_GRAY);
    window.draw(line);

    int length = mission->getRouteLength();
    float shipX = left;
    if (length > 0) {
        for (int i = 0; i <= length; i++) {
            sf::RectangleShape tick(sf::Vector2f(2.f, 10.f));
            tick.setPosition(left + (right - left) * i / length, y - 4.f);
            tick.setFillColor(sf::Color(90, 94, 104));
            window.draw(tick);
        }
        shipX = left + (right - left) * mission->getPosition() / length;
        if (mission->getRoute() == ROUTE_MAIN) {
            sf::CircleShape depot(8.f, 4);
            depot.setOrigin(8.f, 8.f);
            depot.setPosition(left + (right - left) * DEPOT_SECTOR / length, y + 1.f);
            depot.setFillColor(COLOR_GREEN);
            window.draw(depot);
            drawText(window, "fuel", left + (right - left) * DEPOT_SECTOR / length - 14.f, y + 14.f, 13, COLOR_GREEN);
        }
    }

    sf::CircleShape base(11.f);
    base.setOrigin(11.f, 11.f);
    base.setPosition(left, y + 1.f);
    base.setFillColor(sf::Color(30, 90, 140));
    base.setOutlineThickness(2.f);
    base.setOutlineColor(COLOR_CYAN);
    window.draw(base);
    drawText(window, "BASE", left - 20.f, y + 16.f, 14, COLOR_CYAN);

    sf::RectangleShape station(sf::Vector2f(22.f, 22.f));
    station.setOrigin(11.f, 11.f);
    station.setPosition(right, y + 1.f);
    station.setFillColor(sf::Color(128, 156, 186));
    station.setOutlineThickness(2.f);
    station.setOutlineColor(sf::Color::White);
    window.draw(station);
    drawText(window, mission->getStation()->getName(), right - 70.f, y + 16.f, 14, COLOR_CYAN);

    if (length > 0) {
        for (int i = 0; i < SCAN_RANGE; i++) {
            int sector = mission->getScanSector(i);
            if (sector < 0) continue;
            float markerX = left + (right - left) * sector / length;
            const SpaceHazard* hazard = mission->getScanHazard(i);
            sf::CircleShape marker(6.f, 3);
            marker.setOrigin(6.f, 6.f);
            marker.setPosition(markerX, y - 12.f);
            marker.setFillColor(hazard != nullptr ? COLOR_RED : COLOR_GREEN);
            window.draw(marker);
        }
    }
    drawShip(window, shipX, y - 18.f, 0.7f, shipColor(mission->getShip()->getTypeName()),
             !mission->isReturning());
}

void TurnScreen::draw(sf::RenderWindow& window) const {
    const Mission* mission = control->getMission();
    const Spacecraft* ship = mission->getShip();
    drawFrame(window, "Mission: " + mission->getTitle());

    drawText(window, "TURN " + std::to_string(mission->getTurn()) + " / " + std::to_string(mission->getDeadline()),
             60.f, 76.f, 22, COLOR_YELLOW);
    drawText(window, ship->getName() + "   " + mission->getRouteName(), 60.f, 108.f, 17, COLOR_TEXT);

    drawBar(window, "Fuel", ship->getFuel(), ship->getMaxFuel(), 60.f, 140.f, 200.f, COLOR_ORANGE);
    drawBar(window, "Oxygen", ship->getOxygen(), ship->getMaxOxygen(), 60.f, 168.f, 200.f, COLOR_CYAN);
    drawBar(window, "Hull", ship->getHull(), ship->getMaxHull(), 60.f, 196.f, 200.f, COLOR_GREEN);

    drawText(window, "Credits: " + std::to_string(mission->getCredits()) + "    Aboard: "
             + std::to_string(ship->getAstronautCount()) + "/" + std::to_string(ship->getSeats()),
             60.f, 226.f, 17, COLOR_TEXT);
    std::string target = mission->isReturning() ? "Base" : "station";
    drawText(window, "Distance to " + target + ": " + std::to_string(mission->getRemainingDistance()) + " sectors",
             60.f, 250.f, 17, COLOR_TEXT);
    if (mission->getRoute() == ROUTE_MAIN) {
        drawText(window, "Depot supplies left: " + std::to_string(mission->getDepotSupplies()), 60.f, 274.f, 15, COLOR_GREEN);
    }

    drawText(window, "Astronauts", 480.f, 76.f, 18, COLOR_CYAN);
    const SpaceStation* station = mission->getStation();
    for (int i = 0; i < station->getAstronautCount(); i++) {
        const Astronaut* a = station->getAstronaut(i);
        std::string text = a->getName() + "  " + a->getPriorityName() + "  ";
        sf::Color color = COLOR_TEXT;
        if (a->isWaiting()) {
            text = text + std::to_string(a->getOxygenHours()) + " h of air";
            if (a->getOxygenHours() <= 2) color = COLOR_RED;
        } else {
            text = text + a->getStatusName();
            if (a->getStatus() == STATUS_LOST) color = COLOR_RED;
            else color = COLOR_GREEN;
        }
        drawText(window, text, 480.f, 104.f + 24.f * i, 15, color);
    }

    drawText(window, "Objectives", 480.f, 200.f, 16, COLOR_CYAN);
    for (int i = 0; i < mission->getObjectiveCount(); i++) {
        const Objective* objective = mission->getObjective(i);
        sf::Color color = COLOR_TEXT;
        if (objective->isDone()) color = COLOR_GREEN;
        else if (objective->isFailed()) color = COLOR_RED;
        drawText(window, objective->getMarker() + " " + objective->getDescription(), 480.f, 222.f + 19.f * i, 13, color);
    }
    drawRouteMap(window, 328.f);

    std::string messageLines[3];
    int lineCount = wrapText(mission->getLastMessage(), 78, messageLines, 3);
    for (int i = 0; i < lineCount; i++) {
        drawText(window, messageLines[i], 60.f, 370.f + 22.f * i, 16, COLOR_CYAN);
    }
    drawButtons(window);
}

void TurnScreen::onButtonPressed(int index) {
    Mission* mission = control->getMission();
    if (index == 0) {
        mission->moveShip();
        goToNextScreen();
    } else if (index == 1) {
        control->setPendingAction(ACTION_REPAIR);
        switcher->changeScreen(SCREEN_CONFIRM);
    } else if (index == 2) {
        control->setPendingAction(ACTION_REFUEL);
        switcher->changeScreen(SCREEN_CONFIRM);
    } else if (index == 3) {
        mission->useAbility();
        goToNextScreen();
    } else if (index == 4) {
        switcher->changeScreen(SCREEN_DOCKING);
    } else if (index == 5) {
        control->setPendingAction(ACTION_ABORT);
        switcher->changeScreen(SCREEN_CONFIRM);
    }
}
