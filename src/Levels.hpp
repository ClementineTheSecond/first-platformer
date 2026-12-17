#pragma once

#include <SFML/Graphics.hpp>
#include <vector>

class Levels {
public:
    struct Level {
        std::vector<int> map;
        std::vector<sf::VertexArray> arrays;
        int textures;
        int cols;
        int rows;

        Level(int cols, int rows, int textures);
    };


    Levels();


    float tileSize = 8.f;
    

    Level testing;
};