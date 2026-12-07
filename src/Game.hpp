#pragma once

#include "Player.hpp"
#include "AssetManager.hpp"
#include "Levels.hpp"

#include <SFML/Graphics.hpp>
#include <string>


class Game {
public:
    Game();
    void run();
    void input();
    void update();
    void render();
private:
    // View
    static constexpr sf::Vector2f viewSize = {192.f, 108.f}; // 128x72 * 1.5, 24x13.5 players
    static constexpr float scale = 4.f;
    sf::View view;

    // Window
    static constexpr sf::Vector2f windowSize = viewSize * scale;
    sf::RenderWindow window;


    // Asset Manager
    AssetManager am;


    // Levels
    Levels levels;
    

    // Square Player
    Player player;


    // Button Bools
    bool leftPressed = false;
    bool rightPressed = false;
    bool upPressed = false;
    

    // Gravity and Jumping
    bool isGrounded = false;

    // Clock
    static constexpr sf::Time deltaTime = sf::seconds(1.f / 60.f);
    static constexpr float dt = deltaTime.asSeconds();

    sf::Clock clock;
    sf::Time accumulator = sf::Time::Zero;
};