#pragma once

#include <SFML/Window/Keyboard.hpp>

#include <unordered_set>

class InputManager {
private:
    std::unordered_set<sf::Keyboard::Key> m_preKey;
    std::unordered_set<sf::Keyboard::Key> m_curKey;

public:
    InputManager() = default;
    ~InputManager() = default;

    InputManager(const InputManager& mgr) = delete;
    InputManager& operator=(const InputManager& mgr) = delete;
    InputManager(InputManager&& mgr) = delete;
    InputManager& operator=(InputManager&& mgr) = delete;

    void beginFrame();
    void pressKey(sf::Keyboard::Key key);
    void releaseKey(sf::Keyboard::Key key);

    [[nodiscard]] bool isKeyPressed(sf::Keyboard::Key key) const;
    [[nodiscard]] bool isKeyJustPressed(sf::Keyboard::Key key) const;
    [[nodiscard]] bool isKeyReleased(sf::Keyboard::Key key) const;
};