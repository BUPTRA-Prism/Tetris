#pragma once

#include "scene/scene.hpp"

class SettingScene : public Scene {
public:
    SettingScene(Context& ctx, std::function<void(std::string_view)> loadSceneCallback);
    ~SettingScene() = default;

    void onEnter() override;
    void onExit() override;
    void onUpdate() override;
    void onDraw() override;
};