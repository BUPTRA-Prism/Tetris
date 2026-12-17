#pragma once

#include <SFML/Graphics/Color.hpp>

#include <functional>
#include <string_view>

struct Context;

class Scene {
protected:
    Context& m_ctx;
    std::function<void(std::string_view)> m_loadSceneCallback;
    sf::Color m_bgColor;

public:
    Scene(Context& ctx,
          std::function<void(std::string_view)> loadSceneCallback,
          sf::Color bgColor = sf::Color::Black);
    virtual ~Scene() = default;

    Scene(const Scene& scene) = delete;
    Scene& operator=(const Scene& scene) = delete;
    Scene(Scene&& scene) = delete;
    Scene& operator=(Scene&& scene) = delete;

    sf::Color getBGColor() const;

    virtual void onEnter() = 0;
    virtual void onExit() = 0;
    virtual void onUpdate() = 0;
    virtual void onDraw() = 0;
};