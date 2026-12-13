#pragma once

#include "scene/scene.hpp"

class TitleScene : public Scene {
public:
    TitleScene(Context& ctx, std::function<void(std::string_view)> loadSceneCallback);
    ~TitleScene() = default;

    void onEnter() override;
    void onExit() override;
    void onUpdate() override;
    void onDraw() override;
};