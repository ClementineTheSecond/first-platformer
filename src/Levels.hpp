#pragma once

#include <SFML/Graphics.hpp>
#include <vector>

class Levels {
public:
    struct Level {
        std::vector<int> data;
        std::vector<sf::VertexArray> visual;
        int textures;
        int cols;
        int rows;

        Level(int cols, int rows, int textures);
        void addVisuals();
    };


    Levels();


    static constexpr float tileSize = 8.f;
    

    Level testing;

    Level daniver1;
};