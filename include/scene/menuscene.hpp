#pragma once

#include "game/setting.hpp"
#include "scene/scene.hpp"
#include "ui/optiongroup.hpp"

#include <SFML/Audio/Music.hpp>
#include <SFML/Audio/Sound.hpp>
#include <SFML/Graphics/Sprite.hpp>

#include <optional>
#include <utility>
#include <vector>

class MenuScene : public Scene {
private:
    sf::Sprite m_menuImg;

    OptionGroup m_gameTypeOptionGroup;
    std::vector<Setting::GameType> m_gameTypeOption;
    int m_gameTypeOptionIdx;

    OptionGroup m_musicTypeOptionGroup;
    std::vector<std::pair<Setting::MusicType, std::optional<sf::Music>>> m_musicTypeOption;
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