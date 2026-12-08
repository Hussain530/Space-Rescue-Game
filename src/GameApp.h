#ifndef GAMEAPP_H
#define GAMEAPP_H

#include <SFML/Graphics.hpp>
#include "Screen.h"
#include "MissionControl.h"
#include "ScreenSwitcher.h"

// Author: Ayesha Ghazi
class GameApp : public ScreenSwitcher {
private:
    sf::RenderWindow window;
    sf::Font font;
    bool fontLoaded;
    MissionControl missionControl;
    Screen* currentScreen;
    ScreenId pendingScreen;
    bool hasPendingScreen;

    bool loadFont();
    Screen* createScreen(ScreenId id);
    void applyPendingScreen();

public:
    GameApp();
    ~GameApp();
    GameApp(const GameApp& other) = delete;
    GameApp& operator=(const GameApp& other) = delete;
    virtual void changeScreen(ScreenId id) override;
    void run();
};

#endif
