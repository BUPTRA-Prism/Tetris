#pragma once

struct Manager;
struct Game;

namespace sf {
class RenderWindow;
}

struct Context {
    Manager& mgr;
    Game& game;
    sf::RenderWindow& window;

    Context(Manager& mgr, Game& game, sf::RenderWindow& window)
        : mgr(mgr)
        , game(game)
        , window(window) {}
};