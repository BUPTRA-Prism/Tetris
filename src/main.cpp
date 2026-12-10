#include "config/basic.hpp"
#include "manager/assetmanager.hpp"

#include <SFML/Graphics/RenderWindow.hpp>

#include <exception>
#include <iostream>
#include <optional>

int main() {
    try {
        AssetManager assetMgr;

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
    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << '\n';
        return 1;
    }
}