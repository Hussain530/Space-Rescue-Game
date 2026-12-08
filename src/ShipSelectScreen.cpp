#include "ShipSelectScreen.h"
#include "Spacecraft.h"
#include <SFML/Graphics.hpp>

// Author: Hussain Tafazzul

ShipSelectScreen::ShipSelectScreen(ScreenSwitcher* screenSwitcher, MissionControl* missionControl, const sf::Font* screenFont)
    : Screen(screenSwitcher, missionControl, screenFont) {
    for (int i = 0; i < control->getFleetSize(); i++) {
        addButton("[" + std::to_string(i + 1) + "] " + control->getShip(i)->getTypeName(),
                  230.f + 200.f * i, 500.f, 180.f, 44.f);
    }
    addButton("[" + std::to_string(control->getFleetSize() + 1) + "] Back", 60.f, 556.f, 150.f, 44.f);
}

void ShipSelectScreen::draw(sf::RenderWindow& window) const {
    drawFrame(window, "Select Your Ship");

    const char* rowNames[] = { "Speed", "Fuel", "Ship oxygen", "Astronauts", "Hull", "Ability" };
    for (int r = 0; r < 6; r++) {
        drawText(window, rowNames[r], 60.f, 190.f + 36.f * r, 17, COLOR_GRAY);
    }

    for (int i = 0; i < control->getFleetSize(); i++) {
        const Spacecraft* ship = control->getShip(i);
        float x = 230.f + 200.f * i;
        drawShip(window, x + 50.f, 130.f, 1.3f, shipColor(ship->getTypeName()), true);
        drawText(window, ship->getName(), x, 84.f, 17, COLOR_YELLOW);
        drawText(window, std::to_string(ship->getSpeed()) + " sectors/turn", x, 190.f, 17, COLOR_TEXT);
        drawText(window, std::to_string(ship->getMaxFuel()) + " (" + std::to_string(ship->getFuelPerSector()) + "/sector)",
                 x, 226.f, 17, COLOR_TEXT);
        drawText(window, std::to_string(ship->getMaxOxygen()), x, 262.f, 17, COLOR_TEXT);
        drawText(window, std::to_string(ship->getSeats()), x, 298.f, 17, COLOR_TEXT);
        drawText(window, std::to_string(ship->getMaxHull()), x, 334.f, 17, COLOR_TEXT);
        drawText(window, ship->getAbilityName(), x, 370.f, 17, COLOR_CYAN);
        std::string words[5];
        int wordLines = wrapText(ship->getAbilityDescription(), 19, words, 5);
        for (int w = 0; w < wordLines; w++) {
            drawText(window, words[w], x, 396.f + 18.f * w, 14, COLOR_GRAY);
        }
    }
    drawButtons(window);
}

void ShipSelectScreen::onButtonPressed(int index) {
    if (index < control->getFleetSize()) {
        control->assignShip(index);
        switcher->changeScreen(SCREEN_ROUTE);
    } else {
        switcher->changeScreen(SCREEN_BRIEFING);
    }
}
