#include "TextBox.h"
#include "Button.h"

TextBox::TextBox(const sf::Font& font, const std::string& placeholder, sf::Vector2f pos, sf::Vector2f size, bool numbersOnly)
    : displayText(font, "", 16), placeholderText(font, toSfString(placeholder), 15), numbersOnly(numbersOnly) {
    box.setPosition(pos);
    box.setSize(size);
    box.setFillColor(sf::Color::White);
    box.setOutlineThickness(2.f);
    box.setOutlineColor(sf::Color(180, 180, 180));

    displayText.setFillColor(sf::Color::Black);
    displayText.setPosition({ pos.x + 10.f, pos.y + 8.f });

    placeholderText.setFillColor(sf::Color(150, 150, 150));
    placeholderText.setPosition({ pos.x + 10.f, pos.y + 9.f });
}

void TextBox::handleClick(sf::Vector2f mousePos) {
    isFocused = box.getGlobalBounds().contains(mousePos);
    box.setOutlineColor(isFocused ? sf::Color(52, 110, 180) : sf::Color(180, 180, 180));
}

void TextBox::handleTextEntered(char32_t unicode) {
    if (!isFocused) return;

    if (unicode == 8) {
        if (!value.empty()) {
            while (!value.empty() && (static_cast<unsigned char>(value.back()) & 0xC0) == 0x80) {
                value.pop_back();
            }
            if (!value.empty()) value.pop_back();
        }
    }
    else if (unicode >= 32) {
        if (numbersOnly && (unicode < '0' || unicode > '9') && unicode != '.') return;
        sf::String temp(unicode);
        auto utf8 = temp.toUtf8();
        value.append(reinterpret_cast<const char*>(utf8.data()), utf8.size());
    }
    displayText.setString(toSfString(value));
}

void TextBox::clear() {
    value.clear();
    displayText.setString("");
}

void TextBox::draw(sf::RenderWindow& window) const {
    window.draw(box);
    if (value.empty() && !isFocused) {
        window.draw(placeholderText);
    }
    else {
        window.draw(displayText);
    }
}
