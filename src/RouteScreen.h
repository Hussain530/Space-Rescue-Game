#ifndef ROUTESCREEN_H
#define ROUTESCREEN_H

#include <SFML/Graphics.hpp>
#include "Screen.h"
#include "MissionControl.h"
#include "ScreenSwitcher.h"

// Author: Ayesha Ghazi
class RouteScreen : public Screen {
public:
    RouteScreen(ScreenSwitcher* screenSwitcher, MissionControl* missionControl, const sf::Font* screenFont);
    virtual void draw(sf::RenderWindow& window) const override;
    virtual void onButtonPressed(int index) override;
};

#endif
