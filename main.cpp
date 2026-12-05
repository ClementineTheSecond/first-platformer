#include <SFML/Graphics.hpp>
#include <optional>

int main() {
    // Window and View
    constexpr sf::Vector2f viewSize = {160.f, 90.f};
    constexpr float scale = 4.f;
    constexpr sf::Vector2f windowSize = viewSize * scale;
    sf::RenderWindow window(sf::VideoMode(static_cast<sf::Vector2u>(windowSize)), "Game Template");
    sf::View gameView(sf::FloatRect({0.f, 0.f}, viewSize));
    window.setView(gameView);


    // Square Player
    constexpr sf::Vector2f playerSize = {8.f, 8.f};
    constexpr sf::Vector2f playerPos = {8.f, 8.f};
    sf::Vector2f playerVelocity = {0.f, 0.f};
    sf::RectangleShape player(playerSize);
    player.setPosition(playerPos);
    player.setFillColor(sf::Color::White);


    // Button Bools
    bool leftPressed = false;
    bool rightPressed = false;
    bool upPressed = false;


    // idk
    bool isGrounded = false;


    // Clock
    constexpr sf::Time dt = sf::seconds(1.f / 60.f);

    sf::Clock clock;
    sf::Time accumulator = sf::Time::Zero;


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
        while (accumulator >= dt) {
            accumulator -= dt;


            // X
            if (leftPressed) {
                playerVelocity.x = -200.f;
            }
            if (rightPressed) {
                playerVelocity.x = 200.f;
            }

            // Y
            if (upPressed) {
                if (isGrounded) {
                    isGrounded = false;
                    playerVelocity.y = 200.f;
                }
            }

        }


        // Render
        window.clear(sf::Color::Black);
        // window.draw();
        window.display();
    }
    return 0;
}