#include "HazardScreen.h"
#include "SpaceHazard.h"
#include "Mission.h"
#include <SFML/Graphics.hpp>

// Author: Hussain Tafazzul

HazardScreen::HazardScreen(ScreenSwitcher* screenSwitcher, MissionControl* missionControl, const sf::Font* screenFont)
    : Screen(screenSwitcher, missionControl, screenFont) {
    const SpaceHazard* hazard = control->getMission()->getPendingHazard();
    addButton("[1] Brace for impact (" + hazard->getBraceText() + ")", 60.f, 260.f, 740.f, 48.f);
    addButton("[2] Dodge (" + hazard->getDodgeText() + ")", 60.f, 324.f, 740.f, 48.f);
    addButton("[3] Reroute to Main (+" + std::to_string(control->getMission()->getRerouteExtraSectors())
              + " sectors, safe)", 60.f, 388.f, 740.f, 48.f);
    buttons[2].setEnabled(control->getMission()->canReroute());
}

void HazardScreen::draw(sf::RenderWindow& window) const {
    drawFrame(window, "Hazard Warning");
    const Mission* mission = control->getMission();
    const SpaceHazard* hazard = mission->getPendingHazard();
    if (hazard == nullptr) return;

    drawText(window, "!!! HAZARD DETECTED: " + hazard->getName() + " !!!", 60.f, 90.f, 26, COLOR_RED);
    drawText(window, "Severity " + std::to_string(hazard->getSeverity()) + " out of 3", 60.f, 138.f, 18, COLOR_TEXT);
    drawText(window, "Your ship is in sector " + std::to_string(mission->getPosition()) + ". What do you do?",
             60.f, 170.f, 18, COLOR_TEXT);
    drawText(window, "Dodging costs fuel and works half of the time.", 60.f, 202.f, 15, COLOR_GRAY);
    drawButtons(window);
}

void HazardScreen::onButtonPressed(int index) {
    control->getMission()->resolveHazard(index);
    goToNextScreen();
}
