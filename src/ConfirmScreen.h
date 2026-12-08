#ifndef CONFIRMSCREEN_H
#define CONFIRMSCREEN_H

#include <SFML/Graphics.hpp>
#include "Screen.h"
#include "MissionControl.h"
#include "ScreenSwitcher.h"

// Author: Hussain Tafazzul
class ConfirmScreen : public Screen {
public:
    ConfirmScreen(ScreenSwitcher* screenSwitcher, MissionControl* missionControl, const sf::Font* screenFont);
    virtual void draw(sf::RenderWindow& window) const override;
    virtual void onButtonPressed(int index) override;
};

#endif
