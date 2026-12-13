#include "scene/settingscene.hpp"

#include <utility>

SettingScene::SettingScene(Context& ctx, std::function<void(std::string_view)> loadSceneCallback)
    : Scene(ctx, std::move(loadSceneCallback)) {}

void SettingScene::onEnter() {}
void SettingScene::onExit() {}
void SettingScene::onUpdate() {}
void SettingScene::onDraw() {}