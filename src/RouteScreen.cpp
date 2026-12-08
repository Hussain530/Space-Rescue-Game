#include "RouteScreen.h"
#include "Mission.h"
#include <SFML/Graphics.hpp>

// Author: Ayesha Ghazi

RouteScreen::RouteScreen(ScreenSwitcher* screenSwitcher, MissionControl* missionControl, const sf::Font* screenFont)
    : Screen(screenSwitcher, missionControl, screenFont) {
    const Mission* mission = control->getMission();
    addButton("[1] Main route: " + std::to_string(mission->getMainLength()) + " sectors, "
              + std::to_string(mission->getMainHazardChance()) + "% hazard chance, fuel depot", 60.f, 230.f, 740.f, 48.f);
    addButton("[2] Shortcut: " + std::to_string(mission->getShortcutLength()) + " sectors, "
              + std::to_string(mission->getShortcutHazardChance()) + "% hazard chance", 60.f, 294.f, 740.f, 48.f);
    addButton("[3] Back", 60.f, 358.f, 240.f, 44.f);
}

void RouteScreen::draw(sf::RenderWindow& window) const {
    drawFrame(window, "Choose Route");
    drawText(window, "Which way do you want to fly?", 60.f, 84.f, 20, COLOR_YELLOW);
    drawText(window, "The shortcut saves time and fuel but has more hazards.", 60.f, 124.f, 17, COLOR_TEXT);
    drawText(window, "The main route has a refuelling depot near sector 5.", 60.f, 148.f, 17, COLOR_TEXT);
    drawText(window, "You keep this route for the whole mission.", 60.f, 172.f, 15, COLOR_GRAY);
    drawButtons(window);
}

void RouteScreen::onButtonPressed(int index) {
    if (index == 0) {
        control->getMission()->chooseRoute(ROUTE_MAIN);
        switcher->changeScreen(SCREEN_TURN);
    } else if (index == 1) {
        control->getMission()->chooseRoute(ROUTE_SHORTCUT);
        switcher->changeScreen(SCREEN_TURN);
    } else {
        switcher->changeScreen(SCREEN_SHIP_SELECT);
    }
}
