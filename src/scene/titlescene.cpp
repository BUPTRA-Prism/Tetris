#include "scene/titlescene.hpp"

#include "config/assets.hpp"
#include "config/key.hpp"
#include "config/ui.hpp"
#include "framework/context.hpp"
#include "framework/manager.hpp"
#include "manager/assetmanager.hpp"
#include "manager/inputmanager.hpp"

#include <SFML/Graphics/RenderWindow.hpp>

#include <utility>

TitleScene::TitleScene(Context& ctx, std::function<void(std::string_view)> loadSceneCallback)
    : Scene(ctx, std::move(loadSceneCallback))
    , m_titleImg(ctx.mgr.assetMgr.getTexture(Assets::Image::TitleImg))
    , m_copyrightImg(ctx.mgr.assetMgr.getTexture(Assets::Image::CopyrightImg))
    , m_startText(ctx.mgr.assetMgr.getFont(Assets::Font::DefaultFont),
                  UI::TitleScene::StartTextStr,
                  UI::Common::FontSize)
    , m_yearText(ctx.mgr.assetMgr.getFont(Assets::Font::DefaultFont),
                 UI::TitleScene::YearTextStr,
                 UI::Common::FontSize)
    , m_loadSceneChunk(ctx.mgr.assetMgr.getSoundBuffer(Assets::Audio::LoadSceneChunk)) {
    m_copyrightImg.setColor(UI::TitleScene::CopyrightColor);
    m_copyrightImg.setPosition(UI::TitleScene::CopyrightPos);
    m_startText.setPosition(UI::TitleScene::StartTextPos);
    m_yearText.setPosition(UI::TitleScene::YearTextPos);
}

void TitleScene::onEnter() {}

void TitleScene::onExit() {
    m_loadSceneChunk.play();
}

void TitleScene::onUpdate() {
    if (m_ctx.mgr.inputMgr.isKeyJustPressed(Key::NextSceneKey)) {
        m_loadSceneCallback(UI::MenuScene::Name);
    }
}

void TitleScene::onDraw() {
    m_ctx.window.draw(m_titleImg);
    m_ctx.window.draw(m_copyrightImg);
    m_ctx.window.draw(m_startText);
    m_ctx.window.draw(m_yearText);
}