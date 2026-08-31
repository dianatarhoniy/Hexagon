#include <iostream>
#include <SFML/Graphics.hpp>
#include "menu.h"
#include "gameState.h"
//sources: https://www.redblobgames.com/grids/hexagons/#range
//chatGPT
//https://stackoverflow.com

auto main() -> int{
    State state = MENU;
    std::srand(std::time(0));
    auto window = sf::RenderWindow(
    sf::VideoMode({850,740}),"Test",
    sf::Style::Default, sf::ContextSettings(0,0,8));

    auto font = sf::Font();
    if (!font.loadFromFile("../MASTOD__.ttf")) {
        std::cerr << "Failed to load font.\n";
    }
    auto font2 = sf::Font();
    if (!font2.loadFromFile("../Courier Prime.ttf")) {
        std::cerr << "Failed to load font.\n";
    }
    auto hexagon = sf::Text("HEXAGON", font, 70);
    hexagon.setPosition({310, 190});
    hexagon.setColor(sf::Color::Magenta);

    auto button = sf::Text("Player VS Player",font2,40);
    button.setPosition({237, 300});
    button.setFillColor(sf::Color::Green);

    auto button2 = sf::Text("Player VS Computer",font2,40);
    button2.setPosition({220, 400});
    button2.setFillColor(sf::Color::Green);

    auto button3 = sf::Text("EXIT",font2,40);
    button3.setPosition({365, 500});
    button3.setFillColor(sf::Color::Red);


    while (window.isOpen()) {
        auto event = sf::Event();
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            } else if (event.type == sf::Event::MouseButtonPressed) {
                if (event.mouseButton.button == sf::Mouse::Left) {
                    auto mousePos = sf::Mouse::getPosition(window);
                    if(state == MENU) {
                        if (button.getGlobalBounds().contains({static_cast<float>(mousePos.x),static_cast<float>(mousePos.y)})) {
                            state = PLAYER_VS_PLAYER;
                        }
                        else if(button2.getGlobalBounds().contains({static_cast<float>(mousePos.x),static_cast<float>(mousePos.y)})) {
                            state = PLAYER_VS_COMPUTER;
                        }else if(button3.getGlobalBounds().contains({static_cast<float>(mousePos.x),static_cast<float>(mousePos.y)}) ){
                            window.close();
                        }
                    }
                }
            }
        }

        window.clear();
        if(state== MENU) {
            window.draw(hexagon);
            window.draw(button);
            window.draw(button2);
            window.draw(button3);
        }else if(state == PLAYER_VS_PLAYER){
            startGameWithPlayer(window,state);

        }else if(state == PLAYER_VS_COMPUTER) {
            startGameWithComputer(window,state);
        }

        window.display();
    }
}

