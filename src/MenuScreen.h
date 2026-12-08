#ifndef MENUSCREEN_H
#define MENUSCREEN_H

#include <SFML/Graphics.hpp>
#include "Screen.h"
#include "MissionControl.h"
#include "ScreenSwitcher.h"

// Author: Ayesha Ghazi
class MenuScreen : public Screen {
public:
    MenuScreen(ScreenSwitcher* screenSwitcher, MissionControl* missionControl, const sf::Font* screenFont);
    virtual void draw(sf::RenderWindow& window) const override;
    virtual void onButtonPressed(int index) override;
};

#endif
