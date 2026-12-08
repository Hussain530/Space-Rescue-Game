#ifndef DOCKINGSCREEN_H
#define DOCKINGSCREEN_H

#include <SFML/Graphics.hpp>
#include <string>
#include "SpaceStation.h"
#include "Screen.h"
#include "MissionControl.h"
#include "ScreenSwitcher.h"

// Author: Ayesha Ghazi
class DockingScreen : public Screen {
private:
    bool chosen[MAX_ASTRONAUTS];
    std::string note;

    int countChosen() const;
    void refreshLabels();

public:
    DockingScreen(ScreenSwitcher* screenSwitcher, MissionControl* missionControl, const sf::Font* screenFont);
    virtual void draw(sf::RenderWindow& window) const override;
    virtual void onButtonPressed(int index) override;
};

#endif
