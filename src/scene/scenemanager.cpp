#include "scene/scenemanager.hpp"

#include "config/ui.hpp"
#include "framework/context.hpp"
#include "scene/countscene.hpp"
#include "scene/gamescene.hpp"
#include "scene/menuscene.hpp"
#include "scene/rankscene.hpp"
#include "scene/settingscene.hpp"
#include "scene/titlescene.hpp"

#include <SFML/Graphics/RenderWindow.hpp>

#include <stdexcept>

SceneManager::SceneManager(Context& ctx)
    : m_ctx(ctx)
    , m_curScene(nullptr) {
    auto loadSceneCallback = [this](std::string_view name) {
        loadScene(name);
    };

    registerScene(UI::TitleScene::Name, std::make_unique<TitleScene>(ctx, loadSceneCallback));
    registerScene(UI::MenuScene::Name, std::make_unique<MenuScene>(ctx, loadSceneCallback));
    registerScene(UI::SettingScene::Name, std::make_unique<SettingScene>(ctx, loadSceneCallback));
    registerScene(UI::GameScene::Name, std::make_unique<GameScene>(ctx, loadSceneCallback));
    registerScene(UI::CountScene::Name, std::make_unique<CountScene>(ctx, loadSceneCallback));
    registerScene(UI::RankScene::Name, std::make_unique<RankScene>(ctx, loadSceneCallback));

    loadScene(UI::TitleScene::Name);
}

void SceneManager::onUpdate() {
    if (m_curScene) {
        m_curScene->onUpdate();
    }
}

void SceneManager::onDraw() {
    m_ctx.window.clear(m_curScene ? m_curScene->getBGColor() : sf::Color::Black);

    if (m_curScene) {
        m_curScene->onDraw();
    }

    m_ctx.window.display();
}

void SceneManager::registerScene(std::string_view sceneName, std::unique_ptr<Scene> scene) {
    if (!m_scenes.try_emplace(sceneName, std::move(scene)).second) {
        throw std::logic_error("Scene already exists: " + std::string(sceneName));
    }
}

void SceneManager::loadScene(std::string_view sceneName) {
    if (m_curScene) {
        m_curScene->onExit();
    }

    auto it = m_scenes.find(sceneName);
    m_curScene = it != m_scenes.end() ? it->second.get() : nullptr;

    if (m_curScene) {
        m_curScene->onEnter();
    }
}