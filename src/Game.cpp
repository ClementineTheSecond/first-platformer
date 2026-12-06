#include "Game.hpp"

#include <optional>
#include <cmath>

Game::Game()
    : window(sf::VideoMode(static_cast<sf::Vector2u>(windowSize)), "First Platformer"),
    gameView(sf::FloatRect({0.f, 0.f}, viewSize)),
    player(windowSize.y, am.playerSpr)
{
    // Window
    window.setFramerateLimit(120);
    

    // View
    window.setView(gameView);
}

void Game::run() {
    // Main Loop
    while (window.isOpen()) {
        sf::Time elapsedTime = clock.restart();
        accumulator += elapsedTime;


        // Input Loop
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) window.close();
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::Left)) {
            leftPressed = true;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::Right)) {
            rightPressed = true;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::Up)) {
            upPressed = true;
        }


        // Tick Loop
        while (accumulator >= deltaTime) {
            accumulator -= deltaTime;


            // X
            player.moveX(dt, leftPressed, rightPressed, isGrounded);

            // Y
            player.moveY(dt, upPressed, isGrounded);
            
            // Ground
            isGrounded = player.hasHitGround(viewSize.y);


            // Visuals
            player.setPosition();

            // Resetting
            leftPressed = false;
            rightPressed = false;
            upPressed = false;
        }


        // Render
        window.clear(sf::Color::Black);

        window.draw(player.getSprite());

        window.display();
    }
}