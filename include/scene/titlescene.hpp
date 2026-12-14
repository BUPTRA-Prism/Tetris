#pragma once

#include "scene/scene.hpp"

#include <SFML/Audio/Sound.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Text.hpp>

class TitleScene : public Scene {
private:
    sf::Sprite m_titleImg;
    sf::Sprite m_copyrightImg;
    sf::Text m_startText;
    sf::Text m_yearText;
    sf::Sound m_loadSceneChunk;

public:
    TitleScene(Context& ctx, std::function<void(std::string_view)> loadSceneCallback);
    ~TitleScene() = default;

    void onEnter() override;
    void onExit() override;
    void onUpdate() override;
    void onDraw() override;
};