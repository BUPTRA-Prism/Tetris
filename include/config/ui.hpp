#pragma once

#include <SFML/Graphics/Color.hpp>
#include <SFML/System/Vector2.hpp>

#include <string_view>

namespace UI {
namespace Common {
inline constexpr unsigned FontSize = 32;
} // namespace Common

namespace TitleScene {
inline constexpr std::string_view Name = "title";

inline constexpr sf::Color CopyrightColor(188, 190, 0, 255);
inline constexpr sf::Vector2f CopyrightPos(288, 768);

inline constexpr std::string_view StartTextStr = "PUSH START";
inline constexpr sf::Vector2f StartTextPos(224, 608);

inline constexpr std::string_view YearTextStr = "1989";
inline constexpr sf::Vector2f YearTextPos(352, 768);
} // namespace TitleScene

namespace MenuScene {
inline constexpr std::string_view Name = "menu";
} // namespace MenuScene

namespace SettingScene {
inline constexpr std::string_view Name = "setting";
} // namespace SettingScene

namespace GameScene {
inline constexpr std::string_view Name = "game";
} // namespace GameScene

namespace CountScene {
inline constexpr std::string_view Name = "count";
} // namespace CountScene

namespace RankScene {
inline constexpr std::string_view Name = "rank";
} // namespace RankScene
} // namespace UI