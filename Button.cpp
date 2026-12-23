#include "Button.h"

sf::String toSfString(const std::string& str) {
    return sf::String::fromUtf8(str.begin(), str.end());
}

Button::Button(const sf::Font& font, const std::string& text, sf::Vector2f pos, sf::Vector2f size,
    sf::Color color, unsigned int charSize)
    : label(font, toSfString(text), charSize), normalColor(color), activeColor(sf::Color(35, 80, 140)) {
    shape.setPosition(pos);
    shape.setSize(size);
    shape.setFillColor(normalColor);
    label.setFillColor(sf::Color::White);
    centerText();
}

void Button::centerText() {
    sf::FloatRect bounds = label.getLocalBounds();
    label.setPosition({
        shape.getPosition().x + (shape.getSize().x - bounds.size.x) / 2.f - bounds.position.x,
        shape.getPosition().y + (shape.getSize().y - bounds.size.y) / 2.f - bounds.position.y
        });
}

void Button::setSelected(bool selected) {
    shape.setFillColor(selected ? activeColor : normalColor);
}

bool Button::isClicked(sf::Vector2f mousePos) const {
    return shape.getGlobalBounds().contains(mousePos);
}

void Button::draw(sf::RenderWindow& window) const {
    window.draw(shape);
    window.draw(label);
}
