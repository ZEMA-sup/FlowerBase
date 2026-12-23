#pragma once
#pragma once
#include <SFML/Graphics.hpp>
#include <string>

inline sf::String toSfString(const std::string& str) {
    return sf::String::fromUtf8(str.begin(), str.end());
}

// Класс кнопки
class Button {
public:
    sf::RectangleShape shape;
    sf::Text label;
    sf::Color normalColor;
    sf::Color activeColor;

    Button(const sf::Font& font, const std::string& text, sf::Vector2f pos, sf::Vector2f size,
        sf::Color color = sf::Color(52, 110, 180), unsigned int charSize = 16)
        : label(font, toSfString(text), charSize), normalColor(color), activeColor(sf::Color(35, 80, 140)) {
        shape.setPosition(pos);
        shape.setSize(size);
        shape.setFillColor(normalColor);
        label.setFillColor(sf::Color::White);
        centerText();
    }

    void centerText() {
        sf::FloatRect bounds = label.getLocalBounds();
        label.setPosition({
            shape.getPosition().x + (shape.getSize().x - bounds.size.x) / 2.f - bounds.position.x,
            shape.getPosition().y + (shape.getSize().y - bounds.size.y) / 2.f - bounds.position.y
            });
    }

    void setSelected(bool selected) {
        shape.setFillColor(selected ? activeColor : normalColor);
    }

    bool isClicked(sf::Vector2f mousePos) const {
        return shape.getGlobalBounds().contains(mousePos);
    }

    void draw(sf::RenderWindow& window) const {
        window.draw(shape);
        window.draw(label);
    }
};

// Класс текстового поля ввода (поддерживает русский и английский ввод)
class TextBox {
public:
    sf::RectangleShape box;
    sf::Text displayText;
    sf::Text placeholderText;
    std::string value;
    bool isFocused = false;
    bool numbersOnly = false;

    TextBox(const sf::Font& font, const std::string& placeholder, sf::Vector2f pos, sf::Vector2f size, bool numbersOnly = false)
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

    void handleClick(sf::Vector2f mousePos) {
        isFocused = box.getGlobalBounds().contains(mousePos);
        box.setOutlineColor(isFocused ? sf::Color(52, 110, 180) : sf::Color(180, 180, 180));
    }

    void handleTextEntered(char32_t unicode) {
        if (!isFocused) return;

        if (unicode == 8) { // Backspace
            if (!value.empty()) {
                // Удаление последнего UTF-8 символа (кириллица занимает 2 байта)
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

    void clear() {
        value.clear();
        displayText.setString("");
    }

    void draw(sf::RenderWindow& window) const {
        window.draw(box);
        if (value.empty() && !isFocused) {
            window.draw(placeholderText);
        }
        else {
            window.draw(displayText);
        }
    }
};
