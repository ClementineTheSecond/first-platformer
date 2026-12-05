#pragma once
#include <SFML/Graphics.hpp>
#include <string>


class Game {
public:
    Game();
    void run();
private:
    // View
    static constexpr sf::Vector2f viewSize = {192.f, 108.f}; // 128x72 * 1.5, 24x13.5 players
    static constexpr float scale = 4.f;
    sf::View gameView;

    // Window
    static constexpr sf::Vector2f windowSize = viewSize * scale;
    sf::RenderWindow window;


    // Square Player
    static constexpr sf::Vector2f playerSize = {8.f, 8.f};
    sf::Vector2f playerPos = {8.f, windowSize.y - (8.f + playerSize.y)};
    sf::Vector2f playerVelocity = {0.f, 0.f};
    sf::RectangleShape player;


    // Button Bools
    bool leftPressed = false;
    bool rightPressed = false;
    bool upPressed = false;


    // Friction
    static constexpr float groundFriction = 50.f;
    static constexpr float airFriction = 10.f;
    float friction = 0.f;
    

    // Gravity and Jumping
    bool isGrounded = false;

    // Accelerations
    static constexpr float gravity = 800.f;
    static constexpr float runningAccel = 3000.f;

    // Clock
    static constexpr sf::Time deltaTime = sf::seconds(1.f / 60.f);
    static constexpr float dt = deltaTime.asSeconds();

    sf::Clock clock;
    sf::Time accumulator = sf::Time::Zero;
};