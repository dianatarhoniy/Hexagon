
#include <SFML/Graphics.hpp>
#include <fmt/core.h>
sf::CircleShape createHex(float finalX, float finalY) {
    sf::CircleShape hexagon(40,6);
    hexagon.setOrigin(40,40);
    hexagon.setPosition(finalX,finalY);
    hexagon.setRotation(30);
    sf::Color customColor2(100,0,204);
    sf::Color customColor(79,0,171);
    hexagon.setOutlineColor(customColor);
    hexagon.setOutlineThickness(5);
    hexagon.setFillColor(customColor2);
    return hexagon;
}
//formulas from https://www.redblobgames.com/grids/hexagons/
sf::Vector2f axialToPixel(int q, int r) {
    float x = (40 * 1.5f + 11) * q + 850 / 2;
    float y = (40 * std::sqrt(3.0f)+ 13) * (r + q * 0.5f) + 740 / 2;
    return sf::Vector2f(x, y);
}
sf::Vector2f pixelToAxial(int x, int y) {
    float q = (2.0f / 3.0f * x) / 40;
    float r = (-1.0f / 3.0f * x + std::sqrt(3.0f) / 3.0f * y) / 40;
    return sf::Vector2f(q, r);
}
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

std::vector<AxialCoords> neighboursAxial1(const AxialCoords& hex) {
    const std::vector<AxialCoords> neighbours= {
        {1,0},{1,-1},{0,-1},{-1,1},{0,1},{-1, 0}};
    std::vector<AxialCoords> axialNeighbours;
    for(const auto& n : neighbours ) {
        AxialCoords neighbour = {hex.q + n.q, hex.r + n.r};
        axialNeighbours.push_back(neighbour);
    }
    return axialNeighbours;
}

std::vector<AxialCoords> neighboursAxial2(const AxialCoords& hex) {
    const std::vector<AxialCoords> neighbours= {{0,-2},{1,-2},{2,-2},{2,-1},{2,0},{1,1},{0,2},{-1,2},{-2,2},{-2,0},{-1,-1},{-2,1}};
    std::vector<AxialCoords> axialNeighbours;
    for(const auto& n : neighbours ) {
        AxialCoords neighbour = {hex.q + n.q, hex.r + n.r};
        axialNeighbours.push_back(neighbour);
    }
    return axialNeighbours;
}




