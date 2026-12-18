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

#include <cassert>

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

void SceneManager::update() {
    if (m_curScene) {
        m_curScene->onUpdate();
    }
}

void SceneManager::draw() {
    m_ctx.window.clear(m_curScene ? m_curScene->getBGColor() : sf::Color::Black);

    if (m_curScene) {
        m_curScene->onDraw();
    }

    m_ctx.window.display();
}

void SceneManager::registerScene(std::string_view sceneName, std::unique_ptr<Scene> scene) {
    assert(scene != nullptr && "Cannot register null scene");
    [[maybe_unused]] const bool inserted = m_scenes.try_emplace(sceneName, std::move(scene)).second;
    assert(inserted && "Scene already exists");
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