#include "AssetManager.hpp"
#include <stdexcept>

AssetManager::AssetManager()
    : playerTex(),
    playerSpr(playerTex)
{
    
    if (!playerTex.loadFromFile("../assets/textures/fox-sitting.png")) {
        throw std::runtime_error("Failed to load texture");
    }
    playerSpr.setTexture(playerTex, true);

    if (!testingTileset.loadFromFile("../assets/tilesets/testing-tileset.png")) {
        throw std::runtime_error("Failed to load texture");
    }
}