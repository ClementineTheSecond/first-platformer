#include <SFML/Graphics.hpp>
#include <optional>

int main() {
    // Window
    const sf::Vector2f windowSize = {200.f, 200.f};
    sf::RenderWindow window(sf::VideoMode(static_cast<sf::Vector2u>(windowSize)), "Game Template");


    // Clock
    const sf::Time dt = sf::seconds(1.f / 60.f);

    sf::Clock clock;
    sf::Time timeSinceLastUpdate = sf::Time::Zero;


    // Main Loop
    while (window.isOpen()) {
        sf::Time elapsedTime = clock.restart();
        timeSinceLastUpdate += elapsedTime;


        // Input Loop
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) window.close();
        }


        // Tick Loop
        while (timeSinceLastUpdate >= dt) {
            timeSinceLastUpdate -= dt;

        }


        // Render
        window.clear(sf::Color::Black);
        // window.draw();
        window.display();
    }
    return 0;
}