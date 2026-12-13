#include "scene/titlescene.hpp"

#include <utility>

TitleScene::TitleScene(Context& ctx, std::function<void(std::string_view)> loadSceneCallback)
    : Scene(ctx, std::move(loadSceneCallback)) {}

void TitleScene::onEnter() {}
void TitleScene::onExit() {}
void TitleScene::onUpdate() {}
void TitleScene::onDraw() {}