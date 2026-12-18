#pragma once

#include <string_view>

namespace Assets {
namespace Image {
inline constexpr std::string_view Folder = "assets/image";

inline constexpr std::string_view TitleImg = "title.png";
inline constexpr std::string_view CopyrightImg = "copyright.png";

inline constexpr std::string_view MenuImg = "menu.png";
inline constexpr std::string_view MenuOptionIconImg = "menu_option_icon.png";
} // namespace Image
namespace Font {
inline constexpr std::string_view Folder = "assets/font";

inline constexpr std::string_view DefaultFont = "PressStart2P-Regular.ttf";
} // namespace Font
namespace Audio {
inline constexpr std::string_view Folder = "assets/audio";

inline constexpr std::string_view LoadSceneChunk = "load_scene.ogg";
inline constexpr std::string_view OptionChunk = "option.ogg";

inline constexpr std::string_view BGM1 = "bgm_1.ogg";
inline constexpr std::string_view BGM2 = "bgm_2.ogg";
inline constexpr std::string_view BGM3 = "bgm_3.ogg";
} // namespace Audio
} // namespace Assets