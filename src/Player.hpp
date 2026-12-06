#pragma once
#include <SFML/Graphics.hpp>


class Player {
public:
    Player(float windowSizeY);
    
    void moveX(float dt, bool leftPressed, bool rightPressed, bool isGrounded);
    void applyFriction(float dt, float friction);
    
    void moveY(float dt, bool upPressed, bool& isGrounded);

    bool hasHitGround(float viewSizeY);

    void setPosition();

    sf::RectangleShape getSprite() const;
private:
    static constexpr sf::Vector2f size = {8.f, 8.f};
    sf::Vector2f pos;
    sf::Vector2f velocity;
    sf::RectangleShape rect; // rectangle for now; sprite later


    // Friction
    static constexpr float groundFriction = 3000.f;
    static constexpr float airFriction = 600.f;


    // Velocities
    static constexpr float jump = -300.f;


    // Accelerations
    static constexpr float gravity = 800.f;
    static constexpr float runningAccel = 3000.f;
};