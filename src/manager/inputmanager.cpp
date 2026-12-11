#include "manager/inputmanager.hpp"

void InputManager::beginFrame() {
    m_preKey = m_curKey;
}

void InputManager::pressKey(sf::Keyboard::Key key) {
    m_curKey.insert(key);
}

void InputManager::releaseKey(sf::Keyboard::Key key) {
    m_curKey.erase(key);
}

bool InputManager::isKeyPressed(sf::Keyboard::Key key) const {
    return m_curKey.count(key) != 0;
}

bool InputManager::isKeyJustPressed(sf::Keyboard::Key key) const {
    return m_preKey.count(key) == 0 && m_curKey.count(key) != 0;
}

bool InputManager::isKeyReleased(sf::Keyboard::Key key) const {
    return m_preKey.count(key) != 0 && m_curKey.count(key) == 0;
}