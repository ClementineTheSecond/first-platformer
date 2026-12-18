#pragma once

#include <SFML/Graphics.hpp>

class AssetManager {
public:
    AssetManager();

    void loadFile(sf::Texture& tileset, std::string fileName);

    sf::Texture playerTex;
    sf::Sprite playerSpr;

    sf::Texture testingTileset;
    sf::Texture basicKillTileset;

    sf::Texture grassTEMPORARY;
};