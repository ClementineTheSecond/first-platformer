#include "Player.hpp"

#include <cmath>


Player::Player(float windowSizeY, sf::Sprite& spr)
    : pos({100.f, windowSizeY - size.y}),
    sprite(spr)
{
    // Sprite
    sprite.setPosition(pos);
}


void Player::moveX(float dt, bool leftPressed, bool rightPressed) {
    if (leftPressed) {
        if (!rightPressed) {
            velocity.x = std::max(-200.f, velocity.x - runningAccel * dt);
        }
    } else {
        if (rightPressed) {
            velocity.x = std::min(200.f, velocity.x + runningAccel * dt);
        } else {
            if (isGrounded) {
                applyFriction(dt, groundFriction);
            } else {
                applyFriction(dt, airFriction);
            }
        }
    }

    pos.x += velocity.x * dt;
}

void Player::applyFriction(float dt, float friction) {
    if (velocity.x > 0.f) {
        velocity.x = std::max(0.f, velocity.x - friction * dt);
    }
    if (velocity.x < 0.f) {
        velocity.x = std::min(0.f, velocity.x + friction * dt);
    }
}

float Player::findCollisionX(float dt, const std::vector<int>& map, int cols) {
    for (std::size_t i = 0; i < map.size(); ++i) {
        if (map[i] != 0) {
            float tileX = (i % cols) * 8.f;
            float tileY = (i / cols) * 8.f;
            
            float nextPosX = pos.x + velocity.x * dt;
            if (velocity.x > 0.f) {
                if (nextPosX + size.x > tileX
                    && pos.x + size.x <= tileX
                    && pos.y + size.y > tileY
                    && pos.y < tileY + size.y)
                {
                    return (tileX - (pos.x + size.x)) / velocity.x;
                }
            } else if (velocity.x < 0.f) {
                if (nextPosX < tileX + size.x
                    && pos.x >= tileX + size.x
                    && pos.y + size.y > tileY
                    && pos.y < tileY + size.y)
                {
                    return (tileX + size.x - pos.x) / velocity.x;
                }
            }
        }
    }
    return -1.f; // No collision
}

void Player::handleCollisionX() {
    velocity.x = 0.f;
}


void Player::moveY(float dt, bool upPressed) {
    if (isGrounded) {
        if (upPressed) {
            isGrounded = false;
            velocity.y = jump; // goes up
        }
    } else {
        // Gravity
        velocity.y += gravity * dt; // goes down
    }

    pos.y += velocity.y * dt;
}

float Player::findCollisionY(float dt, const std::vector<int>& map, int cols) {
    for (std::size_t i = 0; i < map.size(); ++i) {
        if (map[i] != 0) {
            float tileX = (i % cols) * 8.f;
            float tileY = (i / cols) * 8.f;
            
            float nextPosY = pos.y + velocity.y * dt;
            if (velocity.y > 0.f) {
                if (nextPosY + size.y > tileY
                    && pos.y + size.y <= tileY
                    && pos.x + size.x > tileX
                    && pos.x < tileX + size.x)
                {
                    
                    return (tileY - (pos.y + size.y)) / velocity.y;
                }
            } else if (velocity.y < 0.f) {
                if (nextPosY < tileY + size.y
                    && pos.y >= tileY + size.y
                    && pos.x + size.x > tileX
                    && pos.x < tileX + size.x)
                {
                    return (tileY + size.y - pos.y) / velocity.y;
                }
            }
        }
    }
    return -1.f; // No collision
}

float Player::handleCollisionY() {
    if (velocity.y > 0.f) {
        isGrounded = true;
    }
    velocity.y = 0.f;
}


void Player::setPosition() {
    sprite.setPosition(pos);
}


sf::Vector2f Player::getCenter() {
    return pos + size / 2.f;
}

sf::Sprite Player::getSprite() {
    return sprite;
}