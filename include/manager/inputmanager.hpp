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

    InputManager(const InputManager& manager) = delete;
    InputManager& operator=(const InputManager& manager) = delete;
    InputManager(InputManager&& manager) = delete;
    InputManager& operator=(InputManager&& manager) = delete;

    void beginFrame();
    void pressKey(sf::Keyboard::Key key);
    void releaseKey(sf::Keyboard::Key key);

    bool isKeyPressed(sf::Keyboard::Key key) const;
    bool isKeyJustPressed(sf::Keyboard::Key key) const;
    bool isKeyReleased(sf::Keyboard::Key key) const;
};