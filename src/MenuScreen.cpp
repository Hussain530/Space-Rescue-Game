#include "MenuScreen.h"
#include "Spacecraft.h"
#include "SpaceHazard.h"
#include <SFML/Graphics.hpp>

// Author: Ayesha Ghazi

MenuScreen::MenuScreen(ScreenSwitcher* screenSwitcher, MissionControl* missionControl, const sf::Font* screenFont)
    : Screen(screenSwitcher, missionControl, screenFont) {
    addButton("[1] Start Mission", 60.f, 300.f, 340.f, 44.f);
    addButton("[2] Instructions", 60.f, 358.f, 340.f, 44.f);
    addButton("[3] Mission Log", 60.f, 416.f, 340.f, 44.f);
    addButton("[4] Exit", 60.f, 474.f, 340.f, 44.f);
}

void MenuScreen::draw(sf::RenderWindow& window) const {
    drawFrame(window, "SPACE RESCUE: MISSION CONTROL");
    drawText(window, "SPACE RESCUE", 60.f, 86.f, 46, COLOR_CYAN);
    drawText(window, "MISSION CONTROL", 60.f, 146.f, 28, COLOR_YELLOW);
    drawText(window, "Lead a space rescue program. Choose a ship,", 60.f, 204.f, 16, COLOR_GRAY);
    drawText(window, "manage fuel and oxygen, survive the hazards and", 60.f, 226.f, 16, COLOR_GRAY);
    drawText(window, "bring the stranded astronauts home in time.", 60.f, 248.f, 16, COLOR_GRAY);

    sf::CircleShape planet(70.f);
    planet.setPosition(610.f, 360.f);
    planet.setFillColor(sf::Color(30, 90, 140));
    planet.setOutlineThickness(2.f);
    planet.setOutlineColor(COLOR_CYAN);
    window.draw(planet);

    sf::RectangleShape stationBody(sf::Vector2f(50.f, 50.f));
    stationBody.setPosition(690.f, 130.f);
    stationBody.setFillColor(sf::Color(128, 156, 186));
    stationBody.setOutlineThickness(2.f);
    stationBody.setOutlineColor(sf::Color::White);
    window.draw(stationBody);
    sf::RectangleShape panelLeft(sf::Vector2f(50.f, 10.f));
    panelLeft.setPosition(640.f, 150.f);
    panelLeft.setFillColor(COLOR_CYAN);
    window.draw(panelLeft);
    sf::RectangleShape panelRight(sf::Vector2f(50.f, 10.f));
    panelRight.setPosition(740.f, 150.f);
    panelRight.setFillColor(COLOR_CYAN);
    window.draw(panelRight);

    drawShip(window, 660.f, 250.f, 1.8f, COLOR_ORANGE, true);

    drawButtons(window);
    drawText(window, "Ships built: " + std::to_string(Spacecraft::getShipsCreated())
             + "   Hazards created: " + std::to_string(SpaceHazard::getHazardsCreated()),
             60.f, 590.f, 14, COLOR_GRAY);
}

void MenuScreen::onButtonPressed(int index) {
    if (index == 0) switcher->changeScreen(SCREEN_MISSION_SELECT);
    else if (index == 1) switcher->changeScreen(SCREEN_INSTRUCTIONS);
    else if (index == 2) switcher->changeScreen(SCREEN_LOG);
    else if (index == 3) switcher->changeScreen(SCREEN_QUIT);
}
