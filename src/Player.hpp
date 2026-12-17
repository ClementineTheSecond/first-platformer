#pragma once
#include <SFML/Graphics.hpp>


class Player {
public:
    Player(float windowSizeY, sf::Sprite& sprite);
    
    void moveX(float dt);
    void velocityX(float dt, bool leftPressed, bool rightPressed);
    void applyFriction(float dt, float friction);
    float findCollisionX(float dt, const std::vector<int>& map, int cols);
    void handleCollisionX();
    
    void moveY(float dt);
    void velocityY(float dt, bool upPressed);
    float findCollisionY(float dt, const std::vector<int>& map, int cols);
    void handleCollisionY();
    void allowFall();

    void setPosition();

    sf::Vector2f getCenter();
    sf::Sprite getSprite();
private:
    static constexpr sf::Vector2f size = {12.f, 12.f};
    sf::Vector2f pos;
    sf::Vector2f velocity;
    sf::Sprite sprite;


    // Friction
    static constexpr float groundFriction = 3000.f;
    static constexpr float airFriction = 600.f;


    // Velocities
    static constexpr float jump = -250.f;


    // Accelerations
    static constexpr float gravity = 800.f;
    static constexpr float runningAccel = 3000.f;

    
    // Collisions
    bool isGrounded = false;
    bool hitWall = false;


    // Tile
    static constexpr float tileSize = 8.f;


    // "Skin" eps
    static constexpr float eps = 1E-2f;
};