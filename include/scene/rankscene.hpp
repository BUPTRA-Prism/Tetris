#pragma once

#include "scene/scene.hpp"

class RankScene : public Scene {
public:
    RankScene(Context& ctx, std::function<void(std::string_view)> loadSceneCallback);
    ~RankScene() = default;

    void onEnter() override;
    void onExit() override;
    void onUpdate() override;
    void onDraw() override;
};