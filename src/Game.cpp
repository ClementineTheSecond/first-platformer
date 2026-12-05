#include <SFML/Graphics.hpp>
#include <optional>
#include <cmath>

#include "Game.hpp"

Game::Game()
    : window(sf::VideoMode(static_cast<sf::Vector2u>(windowSize)), "Game Template"),
    gameView(sf::FloatRect({0.f, 0.f}, viewSize)),
    player(playerSize)
{
    // Window
    window.setFramerateLimit(120);
    

    // View
    window.setView(gameView);


    // Player
    player.setPosition(playerPos);
    player.setFillColor(sf::Color::White);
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
            if (leftPressed) {
                if (!rightPressed) {
                    playerVelocity.x = std::max(-200.f, playerVelocity.x - runningAccel * dt);
                }
            } else {
                if (rightPressed) {
                    playerVelocity.x = std::min(200.f, playerVelocity.x + runningAccel * dt);
                } else {
                    // use a function here instead
                    if (isGrounded) {
                        friction = groundFriction;
                    } else {
                        friction = airFriction;
                    }
                    if (playerVelocity.x > 0.f) {
                        playerVelocity.x = std::max(0.f, playerVelocity.x - friction);
                    }
                    if (playerVelocity.x < 0.f) {
                        playerVelocity.x = std::min(0.f, playerVelocity.x + friction);
                    }
                }
            }

            playerPos.x += playerVelocity.x * dt;

            // Y
            if (isGrounded) {
                if (upPressed) {
                    isGrounded = false;
                    playerVelocity.y = -200.f; // goes up
                }
            } else {
                // gravity
                playerVelocity.y += gravity * dt; // goes down
            }

            playerPos.y += playerVelocity.y * dt;
            
            // Ground
            if (playerPos.y > (viewSize.y - playerSize.y)) {
                playerPos.y = viewSize.y - playerSize.y;
                playerVelocity.y = 0.f;
                isGrounded = true;
            }


            // Visuals
            player.setPosition(playerPos);

            // Resetting
            leftPressed = false;
            rightPressed = false;
            upPressed = false;
        }


        // Render
        window.clear(sf::Color::Black);
        window.draw(player);
        window.display();
    }
}