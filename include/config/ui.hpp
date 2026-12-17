#pragma once

#include <SFML/Graphics/Color.hpp>
#include <SFML/System/Vector2.hpp>

#include <string_view>

namespace UI {
namespace Common {
inline constexpr unsigned FontSize = 32;

inline constexpr std::string_view GameTypeATextStr = "A-TYPE";
inline constexpr std::string_view GameTypeBTextStr = "B-TYPE";

inline constexpr unsigned OptionIconVisibleTotalFrame = 3;
inline constexpr unsigned OptionIconHiddenTotalFrame = 1;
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

inline constexpr std::string_view GameTypeTitleStr = "GAME  TYPE";
inline constexpr sf::Vector2f GameTypeTitlePos(160, 96);

inline constexpr sf::Vector2f GameTypeOptionAnchorPos(288, 224);
inline constexpr float GameTypeOptionOffsetX = 384;

inline constexpr float GameTypeOptionIconOffsetX = -36;
inline constexpr float GameTypeOptionIconFlipOffsetX = 228;

inline constexpr std::string_view MusicTypeTitleStr = "MUSIC TYPE";
inline constexpr sf::Vector2f MusicTypeTitlePos(160, 384);

inline constexpr std::string_view Music1TextStr = "MUSIC  1";
inline constexpr std::string_view Music2TextStr = "MUSIC  2";
inline constexpr std::string_view Music3TextStr = "MUSIC  3";
inline constexpr std::string_view MusicOffTextStr = "  OFF";
inline constexpr sf::Vector2f MusicTypeOptionAnchorPos(448, 544);
inline constexpr float MusicTypeOptionOffsetY = 64;

inline constexpr float MusicTypeOptionIconOffsetX = -36;
inline constexpr float MusicTypeOptionIconFlipOffsetX = 292;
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