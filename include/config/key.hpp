#pragma once

#include <SFML/Window/Keyboard.hpp>

namespace Key {
inline constexpr sf::Keyboard::Key NextSceneKey = sf::Keyboard::Key::Enter;
inline constexpr sf::Keyboard::Key LastSceneKey = sf::Keyboard::Key::Escape;
inline constexpr sf::Keyboard::Key UpKey = sf::Keyboard::Key::W;
inline constexpr sf::Keyboard::Key DownKey = sf::Keyboard::Key::S;
inline constexpr sf::Keyboard::Key LeftKey = sf::Keyboard::Key::A;
inline constexpr sf::Keyboard::Key RightKey = sf::Keyboard::Key::D;
inline constexpr sf::Keyboard::Key SwitchSettingKey = sf::Keyboard::Key::I;
inline constexpr sf::Keyboard::Key CWKey = sf::Keyboard::Key::J;
inline constexpr sf::Keyboard::Key CCWKey = sf::Keyboard::Key::L;
} // namespace Key