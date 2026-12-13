#include "scene/gamescene.hpp"

#include <utility>

GameScene::GameScene(Context& ctx, std::function<void(std::string_view)> loadSceneCallback)
    : Scene(ctx, std::move(loadSceneCallback)) {}

void GameScene::onEnter() {}
void GameScene::onExit() {}
void GameScene::onUpdate() {}
void GameScene::onDraw() {}