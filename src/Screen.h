#ifndef SCREEN_H
#define SCREEN_H

#include <SFML/Graphics.hpp>
#include <string>
#include "Button.h"
#include "MissionControl.h"
#include "ScreenSwitcher.h"

const sf::Color COLOR_BACKGROUND(8, 10, 18);
const sf::Color COLOR_PANEL(14, 16, 22);
const sf::Color COLOR_BORDER(136, 136, 136);
const sf::Color COLOR_TITLE_BAR(34, 36, 44);
const sf::Color COLOR_TEXT(236, 236, 236);
const sf::Color COLOR_YELLOW(255, 217, 102);
const sf::Color COLOR_GREEN(143, 214, 148);
const sf::Color COLOR_RED(255, 123, 114);
const sf::Color COLOR_CYAN(90, 212, 236);
const sf::Color COLOR_ORANGE(255, 176, 80);
const sf::Color COLOR_GRAY(150, 156, 166);

const int WINDOW_WIDTH = 900;
const int WINDOW_HEIGHT = 650;

const int MAX_BUTTONS = 10;

// Author: Hussain Tafazzul, Ayesha Ghazi
class Screen {
protected:
    ScreenSwitcher* switcher;
    MissionControl* control;
    const sf::Font* font;
    Button buttons[MAX_BUTTONS];
    int buttonCount;

    void addButton(const std::string& label, float x, float y, float width, float height);
    void drawFrame(sf::RenderWindow& window, const std::string& title) const;
    void drawText(sf::RenderWindow& window, const std::string& text, float x, float y,
                  unsigned int size, const sf::Color& color) const;
    void drawButtons(sf::RenderWindow& window) const;
    void drawBar(sf::RenderWindow& window, const std::string& label, int value, int maxValue,
                 float x, float y, float width, const sf::Color& color) const;
    void drawShip(sf::RenderWindow& window, float x, float y, float scale,
                  const sf::Color& color, bool facingRight) const;
    sf::Color shipColor(const std::string& typeName) const;
    static std::string padRight(const std::string& text, int width);
    static int wrapText(const std::string& text, int maxChars, std::string lines[], int maxLines);
    void goToNextScreen();

public:
    Screen();
    Screen(ScreenSwitcher* screenSwitcher, MissionControl* missionControl, const sf::Font* screenFont);
    virtual ~Screen();

    void handleEvent(const sf::Event& event);
    virtual void draw(sf::RenderWindow& window) const = 0;
    virtual void onButtonPressed(int index) = 0;
};

#endif
