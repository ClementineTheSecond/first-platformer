#pragma once

#include <SFML/Graphics.hpp>

class AssetManager {
public:
    AssetManager();

    sf::Texture playerTex;
    sf::Sprite playerSpr;

    sf::Texture testingTileset;
};