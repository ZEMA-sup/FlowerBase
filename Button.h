#pragma once
#include <SFML/Graphics.hpp>
#include <string>

sf::String toSfString(const std::string& str);

class Button {
public:
    sf::RectangleShape shape;
    sf::Text label;
    sf::Color normalColor;
    sf::Color activeColor;

    Button(const sf::Font& font, const std::string& text, sf::Vector2f pos, sf::Vector2f size,
        sf::Color color = sf::Color(52, 110, 180), unsigned int charSize = 16);

    void centerText();
    void setSelected(bool selected);
    bool isClicked(sf::Vector2f mousePos) const;
    void draw(sf::RenderWindow& window) const;
};
