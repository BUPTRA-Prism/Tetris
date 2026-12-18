#pragma once

#include "entity/optionicon.hpp"
#include "game/setting.hpp"
#include "scene/scene.hpp"

#include <SFML/Audio/Music.hpp>
#include <SFML/Audio/Sound.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Text.hpp>

#include <optional>
#include <utility>
#include <vector>

class MenuScene : public Scene {
private:
    sf::Sprite m_menuImg;
    sf::Sprite m_optionIconImg;

    sf::Text m_gameTypeTitleText;
    std::vector<std::pair<Setting::GameType, sf::Text>> m_gameTypeOption;
    std::pair<OptionIcon, OptionIcon> m_gameTypeOptionIcon;
    int m_gameTypeOptionIdx;

    struct MusicTypeOptionContent {
        sf::Text text;
        std::optional<sf::Music> bgm;
    };
    sf::Text m_musicTypeTitleText;
    std::vector<std::pair<Setting::MusicType, MusicTypeOptionContent>> m_musicTypeOption;
    std::pair<OptionIcon, OptionIcon> m_musicTypeOptionIcon;
    int m_musicTypeOptionIdx;

    sf::Sound m_loadSceneChunk;
    sf::Sound m_optionChunk;

public:
    MenuScene(Context& ctx, std::function<void(std::string_view)> loadSceneCallback);

    void onEnter() override;
    void onExit() override;
    void onUpdate() override;
    void onDraw() override;
};