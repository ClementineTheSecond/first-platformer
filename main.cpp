#include <SFML/Graphics.hpp>
#include <optional>

int main() {
    // Window
    constexpr sf::Vector2f windowSize = {200.f, 200.f};
    sf::RenderWindow window(sf::VideoMode(static_cast<sf::Vector2u>(windowSize)), "Game Template");


    // View
    constexpr sf::Vector2f viewSize = windowSize / 4.f;
    sf::View gameView(sf::FloatRect({0.f, 0.f}, viewSize));
    window.setView(gameView);


    // Square Player
    constexpr sf::Vector2f playerSize = {};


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


        // Tick Loop
        while (accumulator >= dt) {
            accumulator -= dt;

        }


        // Render
        window.clear(sf::Color::Black);
        // window.draw();
        window.display();
    }
    return 0;
}