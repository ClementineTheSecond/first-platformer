#include "Levels.hpp"

Levels::Level::Level(int cols, int rows, int textures)
    : textures(textures), cols(cols), rows(rows)
 {
    for (int i = 0; i < textures; i++) {
        sf::VertexArray quadArray(sf::PrimitiveType::Triangles, cols * rows * 6);
        arrays.push_back(quadArray);
    }
}

Levels::Levels() 
    : testing(24, 14, 1)
{
    // Testing
    testing.map = {
        1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
        1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
        1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
        1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
        1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
        1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
        1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
        1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
        1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
        1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
        1,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,0,0,0,0,0,0,1,
        1,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,0,0,0,0,0,0,1,
        1,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,0,0,0,0,0,0,1,
        1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1
    };
    for (int i = 0; i < testing.textures; i++) {
        for (std::size_t j = 0; j < testing.map.size(); j++) {
            if (testing.map[j] == i + 1) {
                unsigned int y = j / testing.cols;
                unsigned int x = j - y * testing.cols;
                
                float leftPos = x * tileSize;
                float rightPos = leftPos + tileSize;
                float upPos = y * tileSize;
                float downPos = upPos + tileSize;

                float leftTex = i * tileSize;
                float rightTex = leftTex + tileSize;
                float upTex = 0;
                float downTex = upTex + tileSize;

                testing.arrays[i][6 * j] = {{leftPos, upPos}, sf::Color::White, {leftTex, upTex}};
                testing.arrays[i][6 * j + 1] = {{rightPos, upPos}, sf::Color::White, {rightTex, upTex}};
                testing.arrays[i][6 * j + 2] = {{leftPos, downPos}, sf::Color::White, {leftTex, downTex}};
                testing.arrays[i][6 * j + 3] = {{leftPos, downPos}, sf::Color::White, {leftTex, downTex}};
                testing.arrays[i][6 * j + 4] = {{rightPos, upPos}, sf::Color::White, {rightTex, upTex}};
                testing.arrays[i][6 * j + 5] = {{rightPos, downPos}, sf::Color::White, {rightTex, downTex}};
            }
        }
    }
}