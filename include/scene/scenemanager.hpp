#pragma once

#include "scene/scene.hpp"

#include <memory>
#include <string_view>
#include <unordered_map>

struct Context;

class SceneManager {
private:
    Context& m_ctx;
    std::unordered_map<std::string_view, std::unique_ptr<Scene>> m_scenes;
    Scene* m_curScene;

public:
    explicit SceneManager(Context& ctx);
    ~SceneManager() = default;

    SceneManager(const SceneManager& mgr) = delete;
    SceneManager& operator=(const SceneManager& mgr) = delete;
    SceneManager(SceneManager&& mgr) = delete;
    SceneManager& operator=(SceneManager&& mgr) = delete;

    void onUpdate();
    void onDraw();

private:
    void registerScene(std::string_view sceneName, std::unique_ptr<Scene> scene);
    void loadScene(std::string_view sceneName);
};