#include "scene/countscene.hpp"

#include <utility>

CountScene::CountScene(Context& ctx, std::function<void(std::string_view)> loadSceneCallback)
    : Scene(ctx, std::move(loadSceneCallback)) {}

void CountScene::onEnter() {}
void CountScene::onExit() {}
void CountScene::onUpdate() {}
void CountScene::onDraw() {}