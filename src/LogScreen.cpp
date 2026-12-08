#include "LogScreen.h"
#include "ScoreRecord.h"
#include <SFML/Graphics.hpp>

// Author: Hussain Tafazzul

LogScreen::LogScreen(ScreenSwitcher* screenSwitcher, MissionControl* missionControl, const sf::Font* screenFont)
    : Screen(screenSwitcher, missionControl, screenFont) {
    addButton("[1] Back", 60.f, 556.f, 220.f, 44.f);
}

void LogScreen::draw(sf::RenderWindow& window) const {
    drawFrame(window, "Mission Log");
    drawText(window, "#   Mission              Ship           Result           Score", 60.f, 84.f, 16, COLOR_YELLOW);

    int total = control->getRecordCount();
    if (total == 0) {
        drawText(window, "No missions played yet.", 60.f, 120.f, 17, COLOR_TEXT);
    }
    int first = total - 12;
    if (first < 0) first = 0;
    float y = 116.f;
    for (int i = first; i < total; i++) {
        const ScoreRecord* record = control->getRecord(i);
        std::string text = padRight(std::to_string(i + 1), 4) + padRight(record->getMissionTitle(), 21)
                           + padRight(record->getShipName(), 15) + padRight(record->getResult(), 17)
                           + std::to_string(record->getScore());
        sf::Color color = COLOR_TEXT;
        if (!record->isSuccess()) color = COLOR_GRAY;
        drawText(window, text, 60.f, y, 16, color);
        y = y + 24.f;
    }
    drawText(window, "Best score (successful missions): " + std::to_string(control->getBestScore()),
             60.f, 480.f, 17, COLOR_YELLOW);
    drawButtons(window);
}

void LogScreen::onButtonPressed(int index) {
    if (index == 0) switcher->changeScreen(SCREEN_MENU);
}
