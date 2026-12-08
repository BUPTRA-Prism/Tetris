#include "config/basic.hpp"

#include <SFML/Graphics/RenderWindow.hpp>

int main() {
    sf::RenderWindow window(
        sf::VideoMode({Config::Basic::WindowWidth, Config::Basic::WindowHeight}),
        Config::Basic::WindowTitle);

    window.setFramerateLimit(Config::Basic::FPS);

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        window.clear();
        window.display();
    }
}