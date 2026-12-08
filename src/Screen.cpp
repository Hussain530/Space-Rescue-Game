#include "Screen.h"
#include "Mission.h"
#include <SFML/Graphics.hpp>

// Author: Hussain Tafazzul, Ayesha Ghazi

std::string Screen::padRight(const std::string& text, int width) {
    std::string result = text;
    while ((int)result.size() < width) {
        result = result + " ";
    }
    return result;
}

int Screen::wrapText(const std::string& text, int maxChars, std::string lines[], int maxLines) {
    int count = 0;
    std::string current = "";
    std::string word = "";
    for (int i = 0; i <= (int)text.size(); i++) {
        if (i == (int)text.size() || text[i] == ' ') {
            if ((int)(current.size() + word.size() + 1) > maxChars && current != "") {
                if (count < maxLines) { lines[count] = current; count++; }
                current = word;
            } else if (current == "") {
                current = word;
            } else {
                current = current + " " + word;
            }
            word = "";
        } else {
            word = word + text[i];
        }
    }
    if (current != "" && count < maxLines) { lines[count] = current; count++; }
    return count;
}

Screen::Screen()
    : switcher(nullptr), control(nullptr), font(nullptr), buttonCount(0) {
}

Screen::Screen(ScreenSwitcher* screenSwitcher, MissionControl* missionControl, const sf::Font* screenFont)
    : switcher(screenSwitcher), control(missionControl), font(screenFont), buttonCount(0) {
}

Screen::~Screen() {
}

void Screen::addButton(const std::string& label, float x, float y, float width, float height) {
    if (buttonCount < MAX_BUTTONS && font != nullptr) {
        buttons[buttonCount].setup(label, *font, x, y, width, height);
        buttonCount++;
    }
}

void Screen::handleEvent(const sf::Event& event) {
    if (event.type == sf::Event::MouseMoved) {
        for (int i = 0; i < buttonCount; i++) {
            buttons[i].setHovered(buttons[i].isEnabled()
                                  && buttons[i].contains((float)event.mouseMove.x, (float)event.mouseMove.y));
        }
    } else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
        for (int i = 0; i < buttonCount; i++) {
            if (buttons[i].isEnabled()
                && buttons[i].contains((float)event.mouseButton.x, (float)event.mouseButton.y)) {
                onButtonPressed(i);
                return;
            }
        }
    } else if (event.type == sf::Event::KeyPressed) {
        int index = -1;
        if (event.key.code >= sf::Keyboard::Num1 && event.key.code <= sf::Keyboard::Num9) {
            index = event.key.code - sf::Keyboard::Num1;
        } else if (event.key.code >= sf::Keyboard::Numpad1 && event.key.code <= sf::Keyboard::Numpad9) {
            index = event.key.code - sf::Keyboard::Numpad1;
        }
        if (index >= 0 && index < buttonCount && buttons[index].isEnabled()) {
            onButtonPressed(index);
        }
    }
}

void Screen::drawFrame(sf::RenderWindow& window, const std::string& title) const {
    sf::RectangleShape panel(sf::Vector2f(840.f, 600.f));
    panel.setPosition(30.f, 25.f);
    panel.setFillColor(COLOR_PANEL);
    panel.setOutlineThickness(2.f);
    panel.setOutlineColor(COLOR_BORDER);
    window.draw(panel);

    sf::RectangleShape bar(sf::Vector2f(840.f, 36.f));
    bar.setPosition(30.f, 25.f);
    bar.setFillColor(COLOR_TITLE_BAR);
    window.draw(bar);

    drawText(window, title, 46.f, 31.f, 18, COLOR_TEXT);
}

void Screen::drawText(sf::RenderWindow& window, const std::string& text, float x, float y,
                      unsigned int size, const sf::Color& color) const {
    if (font == nullptr) return;
    sf::Text drawn(text, *font, size);
    drawn.setFillColor(color);
    drawn.setPosition(x, y);
    window.draw(drawn);
}

void Screen::drawButtons(sf::RenderWindow& window) const {
    for (int i = 0; i < buttonCount; i++) {
        buttons[i].draw(window);
    }
}

void Screen::drawBar(sf::RenderWindow& window, const std::string& label, int value, int maxValue,
                     float x, float y, float width, const sf::Color& color) const {
    drawText(window, label, x, y - 2.f, 16, COLOR_TEXT);

    sf::RectangleShape outline(sf::Vector2f(width, 16.f));
    outline.setPosition(x + 90.f, y);
    outline.setFillColor(sf::Color(30, 32, 40));
    outline.setOutlineThickness(1.f);
    outline.setOutlineColor(COLOR_GRAY);
    window.draw(outline);

    float fraction = 0.f;
    if (maxValue > 0) fraction = (float)value / (float)maxValue;
    if (fraction < 0.f) fraction = 0.f;
    if (fraction > 1.f) fraction = 1.f;
    sf::RectangleShape fill(sf::Vector2f(width * fraction, 16.f));
    fill.setPosition(x + 90.f, y);
    fill.setFillColor(color);
    window.draw(fill);

    drawText(window, std::to_string(value) + "/" + std::to_string(maxValue), x + 100.f + width, y - 2.f, 16, COLOR_TEXT);
}

void Screen::drawShip(sf::RenderWindow& window, float x, float y, float scale,
                      const sf::Color& color, bool facingRight) const {
    sf::ConvexShape ship;
    ship.setPointCount(4);
    ship.setPoint(0, sf::Vector2f(30.f, 0.f));
    ship.setPoint(1, sf::Vector2f(-22.f, -14.f));
    ship.setPoint(2, sf::Vector2f(-10.f, 0.f));
    ship.setPoint(3, sf::Vector2f(-22.f, 14.f));
    ship.setFillColor(color);
    ship.setOutlineThickness(1.f);
    ship.setOutlineColor(sf::Color::White);
    ship.setPosition(x, y);
    if (facingRight) ship.setScale(scale, scale);
    else ship.setScale(-scale, scale);
    window.draw(ship);
}

sf::Color Screen::shipColor(const std::string& typeName) const {
    if (typeName == "Rescue") return COLOR_CYAN;
    if (typeName == "Cargo") return COLOR_ORANGE;
    return sf::Color(200, 210, 225);
}

void Screen::goToNextScreen() {
    const Mission* mission = control->getMission();
    if (mission->isOver()) {
        switcher->changeScreen(SCREEN_RESULT);
    } else if (mission->hasPendingHazard()) {
        switcher->changeScreen(SCREEN_HAZARD);
    } else {
        switcher->changeScreen(SCREEN_TURN);
    }
}
