#include "Game.hpp"

#include <optional>
#include <cmath>

Game::Game()
    : window(sf::VideoMode(static_cast<sf::Vector2u>(windowSize)), "First Platformer"),
    view(sf::FloatRect({0.f, 0.f}, viewSize)),
    player(viewSize.y, am.playerSpr)
{
    // Window
    window.setFramerateLimit(120);
    

    // View
    window.setView(view);
}

void Game::run() {
    // Main Loop
    while (window.isOpen()) {
        sf::Time elapsedTime = clock.restart();
        accumulator += elapsedTime;


        // Input Loop
        input();


        // Tick Loop
        while (accumulator >= deltaTime) {
            update();
        }


        // Render
        render();
    }
}

void Game::input() {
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
}

void Game::update() {
    accumulator -= deltaTime;


    // X
    float remainingTimeX = dt;
    while (remainingTimeX > 0.f) {
        player.velocityX(dt, leftPressed, rightPressed);
        float timeStep = player.findCollisionX(remainingTimeX, levels.daniver1.data, levels.daniver1.cols);
        if (timeStep < 0.f) {
            if (timeStep < -5.f) {
                // Kill Player
                window.close();
            }
            // No Collision
            player.moveX(remainingTimeX);
            break;
        } else {
            player.moveX(timeStep);
            player.handleCollisionX();
            remainingTimeX -= timeStep;
        }
    }


    // Y
    float remainingTimeY = dt;
    while (remainingTimeY > 0.f) {
        player.velocityY(dt, upPressed);
        float timeStep = player.findCollisionY(remainingTimeY, levels.daniver1.data, levels.daniver1.cols);
        if (timeStep < 0.f) {
            if (timeStep < -5.f) {
                // Kill Player
                window.close();
            }
            // No Collision
            player.allowFall();
            player.moveY(remainingTimeY);
            break;
        } else {
            player.moveY(timeStep);
            player.handleCollisionY();
            remainingTimeY -= timeStep;
        }
    }


    // Visuals
    player.setPosition();

    
    // View
    sf::Vector2f playerCenter = player.getCenter();
    sf::Vector2f viewCenter = view.getCenter();
    if (viewCenter.x - playerCenter.x > viewSize.x * 0.4f) {
        viewCenter.x = playerCenter.x + viewSize.x * 0.4f;
    }
    if (playerCenter.x - viewCenter.x > viewSize.x * 0.4f) {
        viewCenter.x = playerCenter.x - viewSize.x * 0.4f;
    }
    view.setCenter(viewCenter);


    // Resetting
    leftPressed = false;
    rightPressed = false;
    upPressed = false;
}

void Game::render() {
    window.clear(sf::Color::Black);

    window.setView(view);

    for (const auto& item : levels.daniver1.visual) {
        window.draw(item, &am.basicKillTileset);
    }

    window.draw(player.getSprite());

    window.display();
}