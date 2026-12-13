#pragma once

#include <string_view>
namespace UI {
namespace Common {} // namespace Common

namespace TitleScene {
inline constexpr std::string_view Name = "title";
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