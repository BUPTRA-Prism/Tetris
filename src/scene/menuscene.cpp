#include "scene/menuscene.hpp"

#include <utility>

MenuScene::MenuScene(Context& ctx, std::function<void(std::string_view)> loadSceneCallback)
    : Scene(ctx, std::move(loadSceneCallback)) {}

void MenuScene::onEnter() {}
void MenuScene::onExit() {}
void MenuScene::onUpdate() {}
void MenuScene::onDraw() {}