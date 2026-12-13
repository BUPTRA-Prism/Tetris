#pragma once

#include "scene/scene.hpp"

class CountScene : public Scene {
public:
    CountScene(Context& ctx, std::function<void(std::string_view)> loadSceneCallback);
    ~CountScene() = default;

    void onEnter() override;
    void onExit() override;
    void onUpdate() override;
    void onDraw() override;
};