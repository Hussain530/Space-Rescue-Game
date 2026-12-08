#include "GameApp.h"
#include "ShipSelectScreen.h"
#include "TurnScreen.h"
#include "HazardScreen.h"
#include "MenuScreen.h"
#include "InstructionsScreen.h"
#include "MissionSelectScreen.h"
#include "BriefingScreen.h"
#include "RouteScreen.h"
#include "DockingScreen.h"
#include "ResultScreen.h"
#include "LogScreen.h"
#include "ConfirmScreen.h"
#include <SFML/Graphics.hpp>
#include <iostream>

// Author: Ayesha Ghazi

GameApp::GameApp()
    : window(sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT), "Space Rescue: Mission Control",
             sf::Style::Titlebar | sf::Style::Close),
      fontLoaded(false), missionControl(), currentScreen(nullptr),
      pendingScreen(SCREEN_MENU), hasPendingScreen(true) {
    window.setFramerateLimit(60);
    fontLoaded = loadFont();
}

GameApp::~GameApp() {
    delete currentScreen;
}

bool GameApp::loadFont() {
    const char* paths[] = {
        "assets/font.ttf",
        "../assets/font.ttf",
        "../../assets/font.ttf",
        "C:/Windows/Fonts/consola.ttf",
        "C:/Windows/Fonts/cour.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf"
    };
    for (int i = 0; i < 6; i++) {
        if (font.loadFromFile(paths[i])) return true;
    }
    std::cout << "Could not find a font. Put a .ttf file at assets/font.ttf" << std::endl;
    return false;
}

Screen* GameApp::createScreen(ScreenId id) {
    if (id == SCREEN_MENU) return new MenuScreen(this, &missionControl, &font);
    if (id == SCREEN_INSTRUCTIONS) return new InstructionsScreen(this, &missionControl, &font);
    if (id == SCREEN_MISSION_SELECT) return new MissionSelectScreen(this, &missionControl, &font);
    if (id == SCREEN_BRIEFING) return new BriefingScreen(this, &missionControl, &font);
    if (id == SCREEN_SHIP_SELECT) return new ShipSelectScreen(this, &missionControl, &font);
    if (id == SCREEN_ROUTE) return new RouteScreen(this, &missionControl, &font);
    if (id == SCREEN_TURN) return new TurnScreen(this, &missionControl, &font);
    if (id == SCREEN_HAZARD) return new HazardScreen(this, &missionControl, &font);
    if (id == SCREEN_DOCKING) return new DockingScreen(this, &missionControl, &font);
    if (id == SCREEN_RESULT) return new ResultScreen(this, &missionControl, &font);
    if (id == SCREEN_LOG) return new LogScreen(this, &missionControl, &font);
    if (id == SCREEN_CONFIRM) return new ConfirmScreen(this, &missionControl, &font);
    return nullptr;
}

void GameApp::changeScreen(ScreenId id) {
    pendingScreen = id;
    hasPendingScreen = true;
}

void GameApp::applyPendingScreen() {
    if (!hasPendingScreen) return;
    hasPendingScreen = false;
    if (pendingScreen == SCREEN_QUIT) {
        window.close();
        return;
    }
    Screen* next = createScreen(pendingScreen);
    delete currentScreen;
    currentScreen = next;
}

void GameApp::run() {
    if (!fontLoaded) return;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            } else if (currentScreen != nullptr) {
                currentScreen->handleEvent(event);
            }
            applyPendingScreen();
        }
        applyPendingScreen();

        window.clear(COLOR_BACKGROUND);
        if (currentScreen != nullptr) {
            currentScreen->draw(window);
        }
        window.display();
    }
}
