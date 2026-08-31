//
// Created by Diana Tarhoniy on 09/06/2024.
//
#include <iostream>
#include "coordinates.h"
#include "pawns.h"
#include <SFML/Graphics.hpp>
#include "gameState.h"
auto startGameWithPlayer(sf::RenderWindow &window,State &state) {
    auto font2 = sf::Font();
    if (!font2.loadFromFile("../Courier Prime.ttf")) {
        std::cerr << "Failed to load font.\n";
    }
    auto button = sf::Text("EXIT",font2,40);
    button.setPosition(20,650);



    std::unordered_map<AxialCoords, sf::CircleShape> map;
    AxialCoords originalHexCoords;

    std::vector<AxialCoords> highlightedHexes;
    auto count = 0;
    auto teamRed = team1();
    auto teamGreen = team2();



    for (int q = -5; q <= 5; ++q) {
        int r1 = std::max(-4, -q - 4);
        int r2 = std::min(4, -q + 4);
        for (int r = r1; r <= r2; ++r) {
            sf::Vector2f posAx = axialToPixel(q,r);

            sf::CircleShape hexagon = createHex(posAx.x , posAx.y);
            map[{q,r}] = hexagon;
            map.erase({0,-1});
            map.erase({1,0});
            map.erase({-1,1});
            }
        }
        while(window.isOpen() && state == PLAYER_VS_PLAYER) {
            auto event = sf::Event();
            while (window.pollEvent(event)) {
                if(event.type == sf::Event::Closed) {
                    window.close();
                }
                if (event.type == sf::Event::MouseButtonPressed){
                    if (event.mouseButton.button == sf::Mouse::Left) {
                        auto mousePos = sf::Mouse::getPosition(window);
                        //converting 2i to 2f
                        sf::Vector2f mousePositionFloat = static_cast<sf::Vector2f>(sf::Mouse::getPosition(window));
                        auto selectedHexCoords = AxialCoords();


                        auto foundHex = false;
                        for (const auto& [coords, hexagon] : map) {

                            //checking if the area of mouse click fits the area of a hexagon
                            if(mousePositionFloat.x <= hexagon.getPosition().x + 40 &&
                               mousePositionFloat.x >= hexagon.getPosition().x - 40 &&
                               mousePositionFloat.y <= hexagon.getPosition().y + 40 &&
                               mousePositionFloat.y >= hexagon.getPosition().y - 40){
                                selectedHexCoords = coords;
                                foundHex = true;
                                break;
                               }
                        }

                        auto n1 = neighboursAxial1(selectedHexCoords);
                        auto n2 = neighboursAxial2(selectedHexCoords);

                        if(foundHex) {

                            auto& otherTeam = count % 2 == 0 ? teamGreen : teamRed;
                            auto& team = count % 2 == 0 ? teamRed : teamGreen;


                            logicForTeam(map, highlightedHexes, selectedHexCoords, n1,n2, team,otherTeam,count,originalHexCoords);
                            if (checkEndCondition(teamRed, teamGreen)){
                                state = MENU;
                                return; // Exit the function to return to the menu
                            }




                        }
                        else if(button.getGlobalBounds().contains({static_cast<float>(mousePos.x),static_cast<float>(mousePos.y)})) {
                            button.setColor(sf::Color::Green);
                            state = MENU;


                        }
                    }
                }
            }
            window.clear(sf::Color::Black);
            for (const auto& [coords, hexagon] : map) {
                //adding lambda for comparator
                auto RedpawnInHex = std::find_if(teamRed.begin(),teamRed.end(),[&](AxialCoords a) {
                    return a == coords;
                });
                auto GreenpawnInHex = std::find_if(teamGreen.begin(),teamGreen.end(),[&](AxialCoords a) {
                    return a == coords;
                });

                window.draw(hexagon);
                if (RedpawnInHex != teamRed.end()) {
                    auto pos = hexagon.getPosition();
                    auto pawn = createPawn(pos.x, pos.y);
                    pawn.setFillColor(sf::Color::Red);
                    window.draw(pawn);

                } else if (GreenpawnInHex != teamGreen.end()) {
                    auto pos = hexagon.getPosition();
                    auto pawn = createPawn(pos.x, pos.y);
                    pawn.setFillColor(sf::Color::Green);
                    window.draw(pawn);
                }
            }window.draw(button);
            window.display();
        }
}

auto startGameWithComputer(sf::RenderWindow &window,State &state) {
    auto font2 = sf::Font();
    if (!font2.loadFromFile("../Courier Prime.ttf")) {
        std::cerr << "Failed to load font.\n";
    }
    auto button = sf::Text("EXIT",font2,40);
    button.setPosition(20,650);

    std::unordered_map<AxialCoords, sf::CircleShape> map;
    AxialCoords originalHexCoords;

    std::vector<AxialCoords> highlightedHexes;
    auto count = 0;
    auto teamRed = team1();
    auto teamGreen = team2();



    for (int q = -5; q <= 5; ++q) {
        int r1 = std::max(-4, -q - 4);
        int r2 = std::min(4, -q + 4);
        for (int r = r1; r <= r2; ++r) {
            sf::Vector2f posAx = axialToPixel(q,r);

            sf::CircleShape hexagon = createHex(posAx.x , posAx.y);
            map[{q,r}] = hexagon;
            map.erase({0,-1});
            map.erase({1,0});
            map.erase({-1,1});
            }
        }
    while(window.isOpen() && state == PLAYER_VS_COMPUTER) {
            auto event = sf::Event();
            while (window.pollEvent(event)) {
                if(event.type == sf::Event::Closed) {
                    window.close();
                }
                if (event.type == sf::Event::MouseButtonPressed && count % 2 == 0 ) {
                    if (event.mouseButton.button == sf::Mouse::Left ) {
                        auto mousePos = sf::Mouse::getPosition(window);
                        //converting 2i to 2f
                        sf::Vector2f mousePositionFloat = static_cast<sf::Vector2f>(sf::Mouse::getPosition(window));
                        auto selectedHexCoords = AxialCoords();


                        auto foundHex = false;
                        for (const auto& [coords, hexagon] : map) {

                            //checking if the area of mouse click fits the area of a hexagon
                            if(mousePositionFloat.x <= hexagon.getPosition().x + 40 &&
                               mousePositionFloat.x >= hexagon.getPosition().x - 40 &&
                               mousePositionFloat.y <= hexagon.getPosition().y + 40 &&
                               mousePositionFloat.y >= hexagon.getPosition().y - 40){
                                selectedHexCoords = coords;
                                foundHex = true;
                                break;
                               }
                        }

                        auto n1 = neighboursAxial1(selectedHexCoords);
                        auto n2 = neighboursAxial2(selectedHexCoords);

                        if(foundHex) {
                            auto& otherTeam = teamRed;
                            auto& team = teamGreen;

                            logicForTeam(map, highlightedHexes, selectedHexCoords, n1,n2, team,otherTeam,count,originalHexCoords);
                        }
                        else if(button.getGlobalBounds().contains({static_cast<float>(mousePos.x),static_cast<float>(mousePos.y)})) {
                            state = MENU;
                        }

                    }
                }if(count % 2 != 0) {
                    logicForComputer(map, teamRed, teamGreen, count);
                    if (checkEndCondition(teamRed, teamGreen)) {
                        state = MENU;
                        return; // Exit the function to return to the menu
                    }
                    if (checkEndCondition(teamRed, teamGreen)){
                        state = MENU;
                        return; // Exit the function to return to the menu
                    }
                }



            }
            window.clear(sf::Color::Black);
            for (const auto& [coords, hexagon] : map) {
                //adding lambda for comparator
                auto RedpawnInHex = std::find_if(teamRed.begin(),teamRed.end(),[&](AxialCoords a) {
                    return a == coords;
                });
                auto GreenpawnInHex = std::find_if(teamGreen.begin(),teamGreen.end(),[&](AxialCoords a) {
                    return a == coords;
                });

                window.draw(hexagon);
                if (RedpawnInHex != teamRed.end()) {
                    auto pos = hexagon.getPosition();
                    auto pawn = createPawn(pos.x, pos.y);
                    pawn.setFillColor(sf::Color::Red);
                    window.draw(pawn);

                } else if (GreenpawnInHex != teamGreen.end()) {
                    auto pos = hexagon.getPosition();
                    auto pawn = createPawn(pos.x, pos.y);
                    pawn.setFillColor(sf::Color::Green);
                    window.draw(pawn);

                }
            }
            window.draw(button);
            window.display();
        }

}
