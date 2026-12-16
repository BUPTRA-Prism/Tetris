#pragma once

#include "game/setting.hpp"
#include "scene/scene.hpp"

#include <SFML/Audio/Sound.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Text.hpp>

#include <utility>
#include <vector>

class MenuScene : public Scene {
private:
    sf::Sprite m_menuImg;
    sf::Text m_gameTypeTitleText;
    std::vector<std::pair<Setting::GameType, sf::Text>> m_gameTypeOptionText;
    sf::Text m_musicTypeTitleText;
    std::vector<std::pair<Setting::MusicType, sf::Text>> m_musicTypeOptionText;
    sf::Sound m_loadSceneChunk;

public:
    MenuScene(Context& ctx, std::function<void(std::string_view)> loadSceneCallback);
    ~MenuScene() = default;

    void onEnter() override;
    void onExit() override;
    void onUpdate() override;
    void onDraw() override;
};