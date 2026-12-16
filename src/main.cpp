#include "config/basic.hpp"
#include "framework/context.hpp"
#include "framework/game.hpp"
#include "framework/manager.hpp"
#include "game/setting.hpp"
#include "manager/assetmanager.hpp"
#include "manager/inputmanager.hpp"
#include "scene/scenemanager.hpp"

#include <SFML/Graphics/RenderWindow.hpp>

#include <exception>
#include <iostream>
#include <optional>


int main() {
    try {
        sf::RenderWindow window(
            sf::VideoMode({Config::Basic::WindowWidth, Config::Basic::WindowHeight}),
            Config::Basic::WindowTitle);

        window.setFramerateLimit(Config::Basic::FPS);
        window.setKeyRepeatEnabled(false);

        AssetManager assetMgr;
        InputManager inputMgr;
        Manager mgr(assetMgr, inputMgr);

        Setting setting;
        Game game(setting);
        Context ctx(mgr, game, window);

        SceneManager sceneMgr(ctx);

        while (window.isOpen()) {
            inputMgr.beginFrame();

            while (const std::optional event = window.pollEvent()) {
                if (event->is<sf::Event::Closed>()) {
                    window.close();
                }

                if (const auto* pressEvent = event->getIf<sf::Event::KeyPressed>()) {
                    inputMgr.pressKey(pressEvent->code);
                } else if (const auto* releaseEvent = event->getIf<sf::Event::KeyReleased>()) {
                    inputMgr.releaseKey(releaseEvent->code);
                }
            }

            sceneMgr.onUpdate();
            sceneMgr.onDraw();
        }
    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << '\n';
        return 1;
    }
}