#pragma once
#include <SFML/Graphics.hpp>
#include <string>

class TextBox {
public:
    sf::RectangleShape box;
    sf::Text displayText;
    sf::Text placeholderText;
    std::string value;
    bool isFocused = false;
    bool numbersOnly = false;

    TextBox(const sf::Font& font, const std::string& placeholder, sf::Vector2f pos, sf::Vector2f size, bool numbersOnly = false);

    void handleClick(sf::Vector2f mousePos);
    void handleTextEntered(char32_t unicode);
    void clear();
    void draw(sf::RenderWindow& window) const;
};
