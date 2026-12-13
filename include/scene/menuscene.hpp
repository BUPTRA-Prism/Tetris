#pragma once

#include "scene/scene.hpp"

class MenuScene : public Scene {
public:
    MenuScene(Context& ctx, std::function<void(std::string_view)> loadSceneCallback);
    ~MenuScene() = default;

    void onEnter() override;
    void onExit() override;
    void onUpdate() override;
    void onDraw() override;
};