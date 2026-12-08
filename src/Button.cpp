#include "Button.h"
#include <SFML/Graphics.hpp>

// Author: Hussain Tafazzul

Button::Button() : box(), label(), enabled(true), hovered(false) {
}

void Button::setup(const std::string& text, const sf::Font& font, float x, float y,
                   float width, float height) {
    box.setSize(sf::Vector2f(width, height));
    box.setPosition(x, y);
    box.setOutlineThickness(2.f);
    label.setFont(font);
    label.setString(text);
    label.setCharacterSize(16);
    label.setPosition(x + 14.f, y + (height - 20.f) / 2.f - 1.f);
    enabled = true;
    hovered = false;
    updateColors();
}

void Button::updateColors() {
    if (!enabled) {
        box.setFillColor(sf::Color(30, 30, 34));
        box.setOutlineColor(sf::Color(70, 70, 76));
        label.setFillColor(sf::Color(110, 110, 116));
    } else if (hovered) {
        box.setFillColor(sf::Color(44, 64, 102));
        box.setOutlineColor(sf::Color(90, 212, 236));
        label.setFillColor(sf::Color::White);
    } else {
        box.setFillColor(sf::Color(26, 38, 62));
        box.setOutlineColor(sf::Color(90, 122, 176));
        label.setFillColor(sf::Color(236, 236, 236));
    }
}

void Button::draw(sf::RenderWindow& window) const {
    window.draw(box);
    window.draw(label);
}

bool Button::contains(float x, float y) const {
    return box.getGlobalBounds().contains(x, y);
}

void Button::setEnabled(bool isEnabled) {
    enabled = isEnabled;
    updateColors();
}

bool Button::isEnabled() const { return enabled; }

void Button::setHovered(bool isHovered) {
    hovered = isHovered;
    updateColors();
}

void Button::setLabel(const std::string& text) {
    label.setString(text);
}
