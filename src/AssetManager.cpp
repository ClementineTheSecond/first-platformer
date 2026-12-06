#include "AssetManager.hpp"
#include <stdexcept>

AssetManager::AssetManager()
    : playerTex(),
    playerSpr(playerTex)
{
    
    if (!playerTex.loadFromFile("assets/fox-sitting.png")) {
        throw std::runtime_error("Failed to lead texture assets/fox-sitting.png");
    }
    playerSpr.setTexture(playerTex, true);
}