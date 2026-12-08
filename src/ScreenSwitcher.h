#ifndef SCREENSWITCHER_H
#define SCREENSWITCHER_H

enum ScreenId {
    SCREEN_MENU, SCREEN_INSTRUCTIONS, SCREEN_MISSION_SELECT, SCREEN_BRIEFING,
    SCREEN_SHIP_SELECT, SCREEN_ROUTE, SCREEN_TURN, SCREEN_HAZARD,
    SCREEN_DOCKING, SCREEN_RESULT, SCREEN_LOG, SCREEN_CONFIRM, SCREEN_QUIT
};

// Author: Ayesha Ghazi
class ScreenSwitcher {
public:
    virtual ~ScreenSwitcher();
    virtual void changeScreen(ScreenId id) = 0;
};

#endif
