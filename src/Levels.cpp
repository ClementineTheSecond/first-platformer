#include "Levels.hpp"

Levels::Level::Level(int cols, int rows, int textures)
    : textures(textures), cols(cols), rows(rows)
 {
    for (int i = 0; i < textures; i++) {
        sf::VertexArray quadArray(sf::PrimitiveType::Triangles, cols * rows * 6);
        visual.push_back(quadArray);
    }
}

void Levels::Level::addVisuals() {
    for (int i = 0; i < textures; i++) {
        for (std::size_t j = 0; j < data.size(); j++) {
            if (data[j] == i + 1) {
                unsigned int y = j / cols;
                unsigned int x = j - y * cols;
                
                float leftPos = x * tileSize;
                float rightPos = leftPos + tileSize;
                float upPos = y * tileSize;
                float downPos = upPos + tileSize;

                float leftTex = i * tileSize;
                float rightTex = leftTex + tileSize;
                float upTex = 0;
                float downTex = upTex + tileSize;

                visual[i][6 * j] = {{leftPos, upPos}, sf::Color::White, {leftTex, upTex}};
                visual[i][6 * j + 1] = {{rightPos, upPos}, sf::Color::White, {rightTex, upTex}};
                visual[i][6 * j + 2] = {{leftPos, downPos}, sf::Color::White, {leftTex, downTex}};
                visual[i][6 * j + 3] = {{leftPos, downPos}, sf::Color::White, {leftTex, downTex}};
                visual[i][6 * j + 4] = {{rightPos, upPos}, sf::Color::White, {rightTex, upTex}};
                visual[i][6 * j + 5] = {{rightPos, downPos}, sf::Color::White, {rightTex, downTex}};
            }
        }
    }
}

Levels::Levels() 
    : testing(24, 14, 1), daniver1(26, 15, 2)
{
    // Testing
    testing.data = {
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
    testing.addVisuals();


    // Daniver 1
    daniver1.data = {
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,1,1,0,0,0,0,0,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,0,1,0,0,1,0,0,0,0,0,0,0,0,0,0,1,1,1,
        1,1,1,1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
        2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2
    };
    daniver1.addVisuals();
}