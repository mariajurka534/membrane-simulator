#pragma once
#include <SFML/Graphics.hpp>
#include <stdexcept>
#include <string>

class UI{

    private:
        sf::Font font;


    public:
        
        UI() {
            if (!font.loadFromFile("src/Roboto_Condensed-Black.ttf")) {
                throw std::runtime_error("Couldn't load font");
            }
        }

        sf::RectangleShape createButton(float x, float y, sf::Color color);  
        sf::Text fontForButton(const std::string& text, float x, float y);
        static sf::Color rainbowColor(double normalized);

};