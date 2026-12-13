#pragma once

#include "scene/scene.hpp"

class GameScene : public Scene {
public:
    GameScene(Context& ctx, std::function<void(std::string_view)> loadSceneCallback);
    ~GameScene() = default;

    void onEnter() override;
    void onExit() override;
    void onUpdate() override;
    void onDraw() override;
};