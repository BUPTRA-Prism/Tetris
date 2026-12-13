#include "scene/rankscene.hpp"

#include <utility>

RankScene::RankScene(Context& ctx, std::function<void(std::string_view)> loadSceneCallback)
    : Scene(ctx, std::move(loadSceneCallback)) {}

void RankScene::onEnter() {}
void RankScene::onExit() {}
void RankScene::onUpdate() {}
void RankScene::onDraw() {}