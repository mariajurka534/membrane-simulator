
#include <SFML/Graphics.hpp>
#include "Membrane.hpp"
#include "WaveSolver.hpp"
#include <iostream>
#include <cmath>
#include <thread>
#include <chrono>
#include <algorithm>
#include "ResonanceCalculator.hpp"
#include <stdexcept>
#include "UI.hpp"



int main()
{
    UI ui;

    // we set the frame around the membrane
    float offsetX = 50.0f;
    float offsetY = 50.0f;

    // !!! modes - need to write ui for that  DONE
    int modeM = 1;
    int modeN = 1;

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

        // spacing between the buttons
        float a = 0;
        float b = 0;

        
        for (int i = 0; i < 16; i++) {
            solver.update();
        }

        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();

            if(event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left){

                sf::Vector2i mousePixel = sf::Mouse::getPosition(window);
                sf::Vector2f mousePosition = window.mapPixelToCoords(mousePixel);

                // chcecking the first row
                for(int i = 0; i < 5; i++){
                    sf::FloatRect buttonBounds(900.f + i * 65.f, 200.f, 45.f, 40.f);
                
                    if (buttonBounds.contains(mousePosition)) {
                        modeM = i + 1;
                    }
                
                }

                // second row
                for (int i = 0; i < 5; i++) {
                    sf::FloatRect buttonBounds(
                        900.f + i * 65.f, 270.f, 45.f, 40.f
                    );

                    if (buttonBounds.contains(mousePosition)) {
                        modeN = i + 1;
                    }
                }

                double newFrequency = calculator.natural_frequency(modeM, modeN);

                solver.setFrequency(newFrequency);
                
            }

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

            sf::Color color = ui.rainbowColor(normalized);

            cell.setFillColor(color);
            window.draw(cell);

            }   
        }

        

        // modes
        for(int i = 0; i < 5; i++){

        sf::RectangleShape button = ui.createButton(
        900.f + a, 200.f, sf::Color::Blue
        );

        sf::Text buttonText = ui.fontForButton(std::to_string(i + 1), 920.f + a, 208.f);
        
        window.draw(button);
        window.draw(buttonText);

        a = a + 65.f;
        
        }

        //nodes
        for(int i = 0; i < 5; i++){

        sf::RectangleShape button2 = ui.createButton(
        900.f + b, 270.f, sf::Color::Red
        );

        sf::Text buttonText2 = ui.fontForButton(std::to_string(i + 1), 920.f + b, 278.f);
        
        window.draw(button2);
        window.draw(buttonText2);

        b = b + 65.f;
        
        }

        // modes clicked
        for (int i = 0; i < 5; i++) {
            sf::Color buttonColor =
                (modeM == i + 1)
                ? sf::Color::Blue
                : sf::Color(150, 150, 150);

            sf::RectangleShape button = ui.createButton(
                900.f + i * 65.f,
                200.f,
                buttonColor
            );

            sf::Text buttonText = ui.fontForButton(
                std::to_string(i + 1),
                920.f + i * 65.f,
                208.f
            );

            window.draw(button);
            window.draw(buttonText);
        }

        // nodes clicked
        for (int i = 0; i < 5; i++) {
            sf::Color buttonColor =
                (modeN == i + 1)
                ? sf::Color::Red
                : sf::Color(150, 150, 150);

            sf::RectangleShape button = ui.createButton(
                900.f + i * 65.f,
                270.f,
                buttonColor
            );

            sf::Text buttonText = ui.fontForButton(
                std::to_string(i + 1),
                920.f + i * 65.f,
                278.f
            );

            window.draw(button);
            window.draw(buttonText);
        }

            window.display();
        }

    return 0;
}



