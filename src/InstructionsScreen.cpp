#include "InstructionsScreen.h"
#include <SFML/Graphics.hpp>

// Author: Ayesha Ghazi

InstructionsScreen::InstructionsScreen(ScreenSwitcher* screenSwitcher, MissionControl* missionControl, const sf::Font* screenFont)
    : Screen(screenSwitcher, missionControl, screenFont) {
    addButton("[1] Back", 60.f, 556.f, 220.f, 44.f);
}

void InstructionsScreen::draw(sf::RenderWindow& window) const {
    drawFrame(window, "Instructions");

    const char* lines[] = {
        "*GOAL",
        "  Rescue the astronauts and get them back to Base before time runs out.",
        "",
        "*EACH TURN: pick ONE action",
        "  Move | Repair | Refuel (near depot) | Ability | Dock | Abort",
        "  Repair, Refuel and Abort ask 'Are you sure?' first.",
        "",
        "*HAZARDS (when you move)",
        "  Asteroid field, solar flare, debris storm, system malfunction.",
        "  Brace, dodge or reroute. Deep Scan shows hazards 3 sectors ahead.",
        "",
        "*YOU LOSE IF",
        "  The hull hits 0, fuel or oxygen runs out, time runs out,",
        "  a HIGH priority astronaut is lost, or you abort.",
        "",
        "*SCORE",
        "  100 per astronaut saved + fuel + oxygen + 5 per turn left",
        "  - 2 per hull damage, times the difficulty multiplier.",
        "",
        "*CONTROLS",
        "  Click a button or press its number key."
    };
    float y = 78.f;
    for (int i = 0; i < 21; i++) {
        std::string line = lines[i];
        if (line != "" && line[0] == '*') {
            drawText(window, line.substr(1), 60.f, y, 16, COLOR_YELLOW);
        } else {
            drawText(window, line, 60.f, y, 16, COLOR_TEXT);
        }
        y = y + 22.f;
    }
    drawButtons(window);
}

void InstructionsScreen::onButtonPressed(int index) {
    if (index == 0) switcher->changeScreen(SCREEN_MENU);
}
