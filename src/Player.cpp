#include "Player.hpp"

#include <cmath>


Player::Player(float viewSizeY, sf::Sprite& spr)
    : pos({8.f, 0.f}),
    sprite(spr)
{
    // Sprite
    sprite.setPosition(pos);
}


void Player::moveX(float dt) {
    pos.x += velocity.x * dt;
}

void Player::velocityX(float dt, bool leftPressed, bool rightPressed) {
    if (hitWall) {
        velocity.x = 0.f;
        hitWall = false;
    } else {
        if (leftPressed) {
            if (!rightPressed) {
                velocity.x = std::max(-runningSpeed, velocity.x - runningAccel * dt);
            }
        } else {
            if (rightPressed) {
                velocity.x = std::min(runningSpeed, velocity.x + runningAccel * dt);
            } else {
                // No Buttons Pressed
                if (isGrounded) {
                    applyFriction(dt, groundFriction);
                } else {
                    applyFriction(dt, airFriction);
                }
            }
        }
    }
}

void Player::applyFriction(float dt, float friction) {
    if (velocity.x > 0.f) {
        velocity.x = std::max(0.f, velocity.x - friction * dt);
    }
    if (velocity.x < 0.f) {
        velocity.x = std::min(0.f, velocity.x + friction * dt);
    }
}

float Player::findCollisionX(float dt, const std::vector<int>& data, int cols) {
    for (std::size_t i = 0; i < data.size(); ++i) {
        if (data[i] != 0) {
            float tileX = (i % cols) * tileSize;
            float tileY = (i / cols) * tileSize;
            
            float nextPosX = pos.x + velocity.x * dt;
            if (velocity.x > 0.f) {
                if (nextPosX + size.x > tileX
                    && pos.x + size.x <= tileX
                    && pos.y + size.y > tileY + eps
                    && pos.y < tileY + tileSize - eps)
                {
                    if (data[i] == 1) {
                        return (tileX - (pos.x + size.x)) / velocity.x;
                    } else if (data[i] == 2) {
                        return -10.f; // Kill Player
                    }
                }
            } else if (velocity.x < 0.f) {
                if (nextPosX < tileX + tileSize
                    && pos.x >= tileX + tileSize
                    && pos.y + size.y > tileY + eps
                    && pos.y < tileY + tileSize - eps)
                {
                    if (data[i] == 1) {
                        return ((tileX + tileSize) - pos.x) / velocity.x;
                    } else if (data[i] == 2) {
                        return -10.f; // Kill Player
                    }
                }
            }
        }
    }
    return -1.f; // No collision
}

void Player::handleCollisionX() {
    hitWall = true;
    velocity.x = 0.f;
}


void Player::moveY(float dt) {
    pos.y += velocity.y * dt;
}

void Player::velocityY(float dt, bool upPressed) {
    if (isGrounded) {
        if (upPressed) {
            isGrounded = false;
            velocity.y = jump; // goes up
        }
    } else {
        // Gravity
        velocity.y += gravity * dt; // goes down
    }
}


float Player::findCollisionY(float dt, const std::vector<int>& data, int cols) {
    for (std::size_t i = 0; i < data.size(); ++i) {
        if (data[i] != 0) {
            float tileX = (i % cols) * tileSize;
            float tileY = (i / cols) * tileSize;
            
            float nextPosY = pos.y + velocity.y * dt;
            if (velocity.y > 0.f) {
                if (nextPosY + size.y > tileY
                    && pos.y + size.y <= tileY
                    && pos.x + size.x > tileX + eps
                    && pos.x < tileX + tileSize - eps)
                {
                    if (data[i] == 1) {
                        return (tileY - (pos.y + size.y)) / velocity.y;
                    } else if (data[i] == 2) {
                        return -10.f; // Kill Player
                    }
                }
            } else if (velocity.y < 0.f) {
                if (nextPosY < tileY + tileSize
                    && pos.y >= tileY + tileSize
                    && pos.x + size.x > tileX + eps
                    && pos.x < tileX + tileSize - eps)
                {
                    if (data[i] == 1) {
                        return ((tileY + tileSize) - pos.y) / velocity.y;
                    } else if (data[i] == 2) {
                        return -10.f; // Kill Player
                    }
                }
            }
        }
    }
    return -1.f; // No collision
}

void Player::handleCollisionY() {
    if (velocity.y > 0.f) {
        isGrounded = true;
    }
    velocity.y = 0.f;
}

void Player::allowFall() {
    isGrounded = false;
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