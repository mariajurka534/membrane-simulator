#include "UI.hpp"
#include <cmath>



sf::RectangleShape UI::createButton(float x, float y, sf::Color color){

    sf::RectangleShape button(sf::Vector2f(50.f, 40.f));

    button.setFillColor(color);
    button.setPosition(x,y);

    return button;
};

sf::Text UI::fontForButton(const std::string& text, float x, float y){

    sf::Text buttonText;

    buttonText.setFillColor(sf::Color::White);
    buttonText.setFont(font);
    buttonText.setString(text);
    buttonText.setCharacterSize(20);
    buttonText.setPosition(x, y);

    return buttonText;
};


sf::Color UI::rainbowColor(double normalized)
{
    // Clamp the value between -1 and 1
    normalized = std::max(-1.0, std::min(1.0, normalized));

    // Convert -1...1 into 0...1
    double t = (normalized + 1.0) / 2.0;

    // Rainbow hue: 240 degrees (blue) to 0 degrees (red)
    double hue = (1.0 - t) * 240.0;

    double saturation = 1.0;
    double value = 1.0;

    double chroma = value * saturation;
    double h = hue / 60.0;
    double x = chroma * (1.0 - std::abs(std::fmod(h, 2.0) - 1.0));

    double r = 0.0, g = 0.0, b = 0.0;

    if (h < 1.0) {
        r = chroma;
        g = x;
    }
    else if (h < 2.0) {
        r = x;
        g = chroma;
    }
    else if (h < 3.0) {
        g = chroma;
        b = x;
    }
    else if (h < 4.0) {
        g = x;
        b = chroma;
    }
    else if (h < 5.0) {
        r = x;
        b = chroma;
    }
    else {
        r = chroma;
        b = x;
    }

    double m = value - chroma;

    return sf::Color(
        static_cast<sf::Uint8>((r + m) * 255),
        static_cast<sf::Uint8>((g + m) * 255),
        static_cast<sf::Uint8>((b + m) * 255)
    );
};