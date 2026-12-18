#include "AssetManager.hpp"
#include <stdexcept>

AssetManager::AssetManager()
    : playerTex(), testingTileset(), basicKillTileset(),
    playerSpr(playerTex)
{
    loadFile(playerTex, "textures/fox-sitting.png");
    playerSpr.setTexture(playerTex, true);

    loadFile(testingTileset, "tilesets/testing-tileset.png");
    loadFile(basicKillTileset, "tilesets/basic+kill.png");
    loadFile(grassTEMPORARY, "tilesets/grass-temporary-tileset.png");
}

void AssetManager::loadFile(sf::Texture& texture, std::string fileName) {
    if (!texture.loadFromFile("../assets/" + fileName)) {
        throw std::runtime_error("Failed to load texture " + fileName);
    }
}