#ifndef MISSIONSELECTSCREEN_H
#define MISSIONSELECTSCREEN_H

#include <SFML/Graphics.hpp>
#include "Screen.h"
#include "MissionControl.h"
#include "ScreenSwitcher.h"

// Author: Hussain Tafazzul
class MissionSelectScreen : public Screen {
public:
    MissionSelectScreen(ScreenSwitcher* screenSwitcher, MissionControl* missionControl, const sf::Font* screenFont);
    virtual void draw(sf::RenderWindow& window) const override;
    virtual void onButtonPressed(int index) override;
};

#endif
