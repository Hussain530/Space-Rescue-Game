#ifndef TURNSCREEN_H
#define TURNSCREEN_H

#include <SFML/Graphics.hpp>
#include "Screen.h"
#include "MissionControl.h"
#include "ScreenSwitcher.h"

// Author: Hussain Tafazzul
class TurnScreen : public Screen {
private:
    void drawRouteMap(sf::RenderWindow& window, float y) const;

public:
    TurnScreen(ScreenSwitcher* screenSwitcher, MissionControl* missionControl, const sf::Font* screenFont);
    virtual void draw(sf::RenderWindow& window) const override;
    virtual void onButtonPressed(int index) override;
};

#endif
