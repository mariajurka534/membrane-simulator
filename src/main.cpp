
#include <SFML/Graphics.hpp>
#include "Membrane.hpp"
#include "WaveSolver.hpp"
#include <iostream>
#include <cmath>
#include <thread>
#include <chrono>
#include <algorithm>
#include "ResonanceCalculator.hpp"
// #include "Slider.hpp"


sf::Color rainbowColor(double normalized)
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
}


int main()
{
    // we set the frame around the membrane
    float offsetX = 50.0f;
    float offsetY = 50.0f;

    // !!! modes - need to write ui for that 
    int modeM = 4;
    int modeN = 4;

    // render sfml window
    sf::RenderWindow window(
        sf::VideoMode(1400, 900),
        "Membrane simulator"
    );

    window.setFramerateLimit(60);

    // !!! (could write whole ui for setting up also the tension ans surface mass denisty)
    // we set the membrane arguments: width, length, tension, surface mass density, gridWidth, gridLength
    Membrane membrane(1.0, 1.0, 1.0, 1.0, 152, 152);

    // calculator for calc the natural frequencies
    ResonanceCalculator calculator(membrane);

    double frequency = calculator.natural_frequency(modeM, modeN);

        float cellWidth = 800.0f / membrane.getGridWidth();
        float cellHeight = 800.0f / membrane.getGridLength();


    WaveSolver solver(membrane, 0.001, 0.04, 0.05, frequency);

    // we create a cell
    sf::RectangleShape cell(sf::Vector2f(cellWidth, cellHeight));
    
    
    // drawing all cells while window is open
    while (window.isOpen())
    {
        sf::Event event;

        for (int i = 0; i < 16; i++) {
            solver.update();
        }

        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        window.clear(sf::Color::White);
        
        
        // drawing all cells 1 iteration
        for(int i = 0; i < membrane.getGridLength(); i++){
            for(int j = 0; j < membrane.getGridWidth(); j++){

            // whole membrane is moved by that frame
            cell.setPosition(
                offsetX + j * cellWidth,
                offsetY + i * cellHeight
            );

            double value = membrane.getDisplacement(i, j);

            double maxDisplacement = 0.000002;
            double normalized = value / maxDisplacement;

            normalized = std::max(-1.0, std::min(1.0, normalized));

            sf::Color color = rainbowColor(normalized);

            cell.setFillColor(color);
            window.draw(cell);

            }   
        }

        window.display();
    }

    return 0;
}



