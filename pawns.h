//
// Created by Diana Tarhoniy on 04/06/2024.
//

#pragma once
#ifndef PAWNS_H
#define PAWNS_H
sf::CircleShape createPawn(float x, float y);
std::vector<AxialCoords> team1();
std::vector<AxialCoords> team2();
bool containsCoords(AxialCoords coords, std::vector<AxialCoords> vec);
void logicForTeam(std::unordered_map<AxialCoords, sf::CircleShape>& map,std::vector<AxialCoords>& highlightedHexes,
    AxialCoords selectedHexCoords,std::vector<AxialCoords>& n1,std::vector<AxialCoords>& n2,std::vector<AxialCoords>& team,std::vector<AxialCoords>& otherTeam,int& count,AxialCoords& originalHexCoords);
void logicForComputer(std::unordered_map<AxialCoords, sf::CircleShape>& map,std::vector<AxialCoords>& team,std::vector<AxialCoords>& otherTeam,int& count);
bool checkEndCondition(const std::vector<AxialCoords>& teamRed, const std::vector<AxialCoords>& teamGreen);
#endif //PAWNS_H
