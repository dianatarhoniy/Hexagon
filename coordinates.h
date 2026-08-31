//
// Created by Diana Tarhoniy on 01/06/2024.
//
#pragma once


#ifndef COORDINATES_H
#define COORDINATES_H

#include <SFML/Graphics.hpp>
#include <vector>

#include <cmath>
#include <functional>



sf::CircleShape createHex(float finalX, float finalY);

sf::Vector2f axialToPixel(int q, int r);
sf::Vector2f pixelToAxial(int x, int y);

struct AxialCoords {
    int q, r;
    bool operator==(const AxialCoords& other) const {
        return q == other.q && r == other.r;
    }
};
namespace std {
    template <>
    //represents coordinates in an axial coordinate system
    struct hash<AxialCoords> {
        size_t operator()(const AxialCoords& coords) const {
            return hash<int>()(coords.q) ^ hash<int>()(coords.r);
        }
    };
}
std::vector<AxialCoords> neighboursAxial1(const AxialCoords& hex);
std::vector<AxialCoords> neighboursAxial2(const AxialCoords& hex);
#endif //COORDINATES_H



