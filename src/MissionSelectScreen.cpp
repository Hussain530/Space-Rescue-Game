#include "MissionSelectScreen.h"
#include "MissionFactory.h"
#include <SFML/Graphics.hpp>

// Author: Hussain Tafazzul

MissionSelectScreen::MissionSelectScreen(ScreenSwitcher* screenSwitcher, MissionControl* missionControl, const sf::Font* screenFont)
    : Screen(screenSwitcher, missionControl, screenFont) {
    int count = control->getMissionCount();
    for (int i = 0; i < count; i++) {
        std::string title = MissionFactory::getTitle(i);
        std::string text = "[" + std::to_string(i + 1) + "] " + padRight(title, 20)
                           + padRight(MissionFactory::getDifficultyName(i), 8);
        bool unlocked = control->isMissionUnlocked(i);
        if (unlocked) {
            int best = control->getBestScore(title);
            if (best > 0) text = text + "Best: " + std::to_string(best);
            else text = text + "Not completed yet";
        } else {
            text = text + "LOCKED (needs " + std::to_string(MissionFactory::getUnlockScore(i)) + " on "
                   + MissionFactory::getTitle(i - 1) + ")";
        }
        addButton(text, 60.f, 130.f + 64.f * i, 740.f, 48.f);
        buttons[i].setEnabled(unlocked);
    }
    addButton("[" + std::to_string(count + 1) + "] Back", 60.f, 130.f + 64.f * count, 240.f, 44.f);
}

void MissionSelectScreen::draw(sf::RenderWindow& window) const {
    drawFrame(window, "Select Mission");
    drawText(window, "Choose a mission. Score well to unlock the next one.", 60.f, 84.f, 17, COLOR_GRAY);
    drawButtons(window);
}

void MissionSelectScreen::onButtonPressed(int index) {
    if (index < control->getMissionCount()) {
        control->startMission(index);
        switcher->changeScreen(SCREEN_BRIEFING);
    } else {
        switcher->changeScreen(SCREEN_MENU);
    }
}
