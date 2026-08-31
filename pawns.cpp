
#include <iostream>
#include <SFML/Graphics.hpp>
#include "coordinates.h"
#include <vector>
#include <cstdlib>
#include <ctime>
#include <random>


sf::CircleShape createPawn(float x, float y) {
    sf::CircleShape pawn(10);
    pawn.setOrigin(10,10);
    pawn.setPosition(x, y);
    pawn.setFillColor(sf::Color::Red);
    return pawn;
}
std::vector<AxialCoords> team1() {
    const std::vector<AxialCoords> startTeam1 = {{0,4},{-5,1},{-5,4}};

    return startTeam1;
}
std::vector<AxialCoords> team2(){
    const std::vector<AxialCoords> startTeam2 = {{0,-4},{5,-4},{5,-1}};
    return startTeam2;
}

bool containsCoords(AxialCoords coords, std::vector<AxialCoords> vec) {
    auto p = std::find_if(vec.begin(),vec.end(),[&](AxialCoords a) {
        return a == coords;
    });

    if(p != vec.end()) {
        return true;
    }else{
        return false;
    }
}
auto logicForComputer(std::unordered_map<AxialCoords, sf::CircleShape>& map,std::vector<AxialCoords>& team,std::vector<AxialCoords>& otherTeam,int& count) {
    if (team.empty()) {
        return;
    }

    int n = team.size() - 1;
    int random_number = std::rand() % (n + 1);
    auto computerPawn = team[random_number];
    auto choicesFirstCircle = neighboursAxial1(computerPawn);
    auto choicesSecondCircle = neighboursAxial2(computerPawn);
    std::vector<AxialCoords> validMoves;
    for(auto choice: choicesFirstCircle) {
        if (map.find(choice) != map.end() && !containsCoords(choice, team) && !containsCoords(choice, otherTeam)) {
            validMoves.push_back(choice);
        }
    }for(auto choice: choicesSecondCircle) {
        if (map.find(choice) != map.end() && !containsCoords(choice, team) && !containsCoords(choice, otherTeam)) {
            validMoves.push_back(choice);
        }
    }
    if (validMoves.empty()) return;
    n = validMoves.size() - 1;
    auto random_number2 = std::rand() % (n + 1);
    auto move = validMoves[random_number2];
    if(containsCoords(move,choicesSecondCircle)) {
        team.push_back(move);
        team.erase(std::remove(team.begin(), team.end(), computerPawn), team.end());
        count++;
    }else {
        team.push_back(validMoves[random_number2]);
        count++;
    }
    auto neighbours = neighboursAxial1(move);
    for (const auto& neighbour : neighbours) {
        if (containsCoords(neighbour, otherTeam)) {
            team.push_back(neighbour);
            otherTeam.erase(std::remove(otherTeam.begin(), otherTeam.end(), neighbour), otherTeam.end());
        }
    }



}
auto logicForTeam(std::unordered_map<AxialCoords, sf::CircleShape>& map,std::vector<AxialCoords>& highlightedHexes,
     AxialCoords selectedHexCoords,std::vector<AxialCoords>& n1,std::vector<AxialCoords>& n2,std::vector<AxialCoords>& team,std::vector<AxialCoords>& otherTeam,int& count,AxialCoords& originalHexCoords)-> void {

    sf::Color customColor(79,0,171);
    if (containsCoords(selectedHexCoords, team)) {

        for (auto& hex : highlightedHexes) {
            map[hex].setOutlineColor(customColor);
        }
        highlightedHexes.clear();


        originalHexCoords = selectedHexCoords;


        for (auto& i : n1) {
            if (map.find(i) != map.end() && !containsCoords(i, team) && !containsCoords(i, otherTeam)) {
                map[i].setOutlineColor(sf::Color::Green);
                highlightedHexes.push_back(i);
            }
        }
        for (auto& i : n2) {
            if (map.find(i) != map.end() && !containsCoords(i, team) && !containsCoords(i, otherTeam)) {
                map[i].setOutlineColor(sf::Color::Yellow);
                highlightedHexes.push_back(i);
            }
        }
    } else if (containsCoords(selectedHexCoords, highlightedHexes)) {
        if (map[selectedHexCoords].getOutlineColor() == sf::Color::Yellow) {
            // If the selected hex is yellow, perform the jump
            team.erase(std::remove(team.begin(), team.end(), originalHexCoords), team.end());
        }


        team.push_back(selectedHexCoords);

        for (auto& coord : n1) {
            if (containsCoords(coord, otherTeam)) {
                team.push_back(coord);
                otherTeam.erase(std::remove(otherTeam.begin(), otherTeam.end(), coord), otherTeam.end());
            }
        }

        for (auto& I : highlightedHexes) {
            map[I].setOutlineColor(customColor);
        }
        highlightedHexes.clear();
        count++;
    }
}
bool checkEndCondition(const std::vector<AxialCoords>& teamRed, const std::vector<AxialCoords>& teamGreen) {
    if (teamRed.empty() || teamGreen.empty()) {
        // A team has captured all opponent pawns
        return true;
    }

    if (teamRed.size() + teamGreen.size() == 66) {
        // All hexagons are filled
        return true;
    }

    return false;
}