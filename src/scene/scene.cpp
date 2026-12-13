#include "scene/scene.hpp"

#include <utility>

Scene::Scene(Context& ctx,
             std::function<void(std::string_view)> loadSceneCallback,
             sf::Color bgColor)
    : m_ctx(ctx)
    , m_loadSceneCallback(std::move(loadSceneCallback))
    , m_bgColor(bgColor) {}

sf::Color Scene::getBGColor() const {
    return m_bgColor;
}