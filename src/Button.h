#ifndef BUTTON_H
#define BUTTON_H

#include <SFML/Graphics.hpp>
#include <string>

// Author: Hussain Tafazzul
class Button {
private:
    sf::RectangleShape box;
    sf::Text label;
    bool enabled;
    bool hovered;

    void updateColors();

public:
    Button();
    void setup(const std::string& text, const sf::Font& font, float x, float y,
               float width, float height);
    void draw(sf::RenderWindow& window) const;
    bool contains(float x, float y) const;
    void setEnabled(bool isEnabled);
    bool isEnabled() const;
    void setHovered(bool isHovered);
    void setLabel(const std::string& text);
};

#endif
