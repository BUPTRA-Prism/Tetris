#include "scene/menuscene.hpp"

#include "config/assets.hpp"
#include "config/key.hpp"
#include "config/ui.hpp"
#include "entity/optionicon.hpp"
#include "framework/context.hpp"
#include "framework/manager.hpp"
#include "manager/assetmanager.hpp"
#include "manager/inputmanager.hpp"

#include <SFML/Graphics/RenderWindow.hpp>

#include <utility>

MenuScene::MenuScene(Context& ctx, std::function<void(std::string_view)> loadSceneCallback)
    : Scene(ctx, std::move(loadSceneCallback))
    , m_menuImg(ctx.mgr.assetMgr.getTexture(Assets::Image::MenuImg))
    , m_optionIconImg(ctx.mgr.assetMgr.getTexture(Assets::Image::MenuOptionIconImg))
    , m_gameTypeTitleText(ctx.mgr.assetMgr.getFont(Assets::Font::DefaultFont),
                          UI::MenuScene::GameTypeTitleStr,
                          UI::Common::FontSize)
    , m_gameTypeOptionText(
          {std::make_pair(Setting::GameType::TypeA,
                          sf::Text(ctx.mgr.assetMgr.getFont(Assets::Font::DefaultFont),
                                   UI::Common::GameTypeATextStr,
                                   UI::Common::FontSize)),
           std::make_pair(Setting::GameType::TypeB,
                          sf::Text(ctx.mgr.assetMgr.getFont(Assets::Font::DefaultFont),
                                   UI::Common::GameTypeBTextStr,
                                   UI::Common::FontSize))})
    , m_gameTypeOptionIcon(OptionIcon(m_optionIconImg), OptionIcon(m_optionIconImg))
    , m_gameTypeOptionIdx(0)
    , m_musicTypeTitleText(ctx.mgr.assetMgr.getFont(Assets::Font::DefaultFont),
                           UI::MenuScene::MusicTypeTitleStr,
                           UI::Common::FontSize)
    , m_musicTypeOptionText(
          {std::make_pair(Setting::MusicType::Music1,
                          sf::Text(ctx.mgr.assetMgr.getFont(Assets::Font::DefaultFont),
                                   UI::MenuScene::Music1TextStr,
                                   UI::Common::FontSize)),
           std::make_pair(Setting::MusicType::Music2,
                          sf::Text(ctx.mgr.assetMgr.getFont(Assets::Font::DefaultFont),
                                   UI::MenuScene::Music2TextStr,
                                   UI::Common::FontSize)),
           std::make_pair(Setting::MusicType::Music3,
                          sf::Text(ctx.mgr.assetMgr.getFont(Assets::Font::DefaultFont),
                                   UI::MenuScene::Music3TextStr,
                                   UI::Common::FontSize)),
           std::make_pair(Setting::MusicType::Off,
                          sf::Text(ctx.mgr.assetMgr.getFont(Assets::Font::DefaultFont),
                                   UI::MenuScene::MusicOffTextStr,
                                   UI::Common::FontSize))})
    , m_musicTypeOptionIcon(OptionIcon(m_optionIconImg), OptionIcon(m_optionIconImg))
    , m_musicTypeOptionIdx(0)
    , m_loadSceneChunk(ctx.mgr.assetMgr.getSoundBuffer(Assets::Audio::LoadSceneChunk)) {
    m_gameTypeTitleText.setPosition(UI::MenuScene::GameTypeTitlePos);
    for (size_t idx = 0; idx < m_gameTypeOptionText.size(); ++idx) {
        m_gameTypeOptionText[idx].second.setPosition(
            UI::MenuScene::GameTypeOptionAnchorPos +
            sf::Vector2f(UI::MenuScene::GameTypeOptionOffsetX, 0) * static_cast<float>(idx));
    }
    m_gameTypeOptionIcon.second.setScale({-1, 1});

    m_musicTypeTitleText.setPosition(UI::MenuScene::MusicTypeTitlePos);
    for (size_t idx = 0; idx < m_musicTypeOptionText.size(); ++idx) {
        m_musicTypeOptionText[idx].second.setPosition(
            UI::MenuScene::MusicTypeOptionAnchorPos +
            sf::Vector2f(0, UI::MenuScene::MusicTypeOptionOffsetY) * static_cast<float>(idx));
    }
    m_musicTypeOptionIcon.second.setScale({-1, 1});
}

void MenuScene::onEnter() {
    auto gameOptionPos = UI::MenuScene::GameTypeOptionAnchorPos +
                         sf::Vector2f(UI::MenuScene::GameTypeOptionOffsetX, 0) *
                             static_cast<float>(m_gameTypeOptionIdx);
    auto musicOptionPos = UI::MenuScene::MusicTypeOptionAnchorPos +
                          sf::Vector2f(0, UI::MenuScene::MusicTypeOptionOffsetY) *
                              static_cast<float>(m_musicTypeOptionIdx);

    m_gameTypeOptionIcon.first.setPosition(
        gameOptionPos + sf::Vector2f(UI::MenuScene::GameTypeOptionIconOffsetX, 0));
    m_gameTypeOptionIcon.second.setPosition(
        gameOptionPos + sf::Vector2f(UI::MenuScene::GameTypeOptionIconFlipOffsetX, 0));
    m_gameTypeOptionIcon.first.playAnim();
    m_gameTypeOptionIcon.second.playAnim();

    m_musicTypeOptionIcon.first.setPosition(
        musicOptionPos + sf::Vector2f(UI::MenuScene::MusicTypeOptionIconOffsetX, 0));
    m_musicTypeOptionIcon.second.setPosition(
        musicOptionPos + sf::Vector2f(UI::MenuScene::MusicTypeOptionIconFlipOffsetX, 0));
    m_musicTypeOptionIcon.first.playAnim();
    m_musicTypeOptionIcon.second.playAnim();
}

void MenuScene::onExit() {
    m_loadSceneChunk.play();

    m_gameTypeOptionIcon.first.stopAnim();
    m_gameTypeOptionIcon.second.stopAnim();
    m_musicTypeOptionIcon.first.stopAnim();
    m_musicTypeOptionIcon.second.stopAnim();
}

void MenuScene::onUpdate() {
    m_gameTypeOptionIcon.first.update();
    m_gameTypeOptionIcon.second.update();
    m_musicTypeOptionIcon.first.update();
    m_musicTypeOptionIcon.second.update();

    if (m_ctx.mgr.inputMgr.isKeyJustPressed(Key::NextSceneKey)) {
        m_loadSceneCallback(UI::SettingScene::Name);
        return;
    }
    if (m_ctx.mgr.inputMgr.isKeyJustPressed(Key::LastSceneKey)) {
        m_loadSceneCallback(UI::TitleScene::Name);
        return;
    }
}

void MenuScene::onDraw() {
    m_ctx.window.draw(m_menuImg);

    m_ctx.window.draw(m_gameTypeTitleText);
    for (size_t idx = 0; idx < m_gameTypeOptionText.size(); ++idx) {
        m_ctx.window.draw(m_gameTypeOptionText[idx].second);
    }
    m_ctx.window.draw(m_gameTypeOptionIcon.first);
    m_ctx.window.draw(m_gameTypeOptionIcon.second);

    m_ctx.window.draw(m_musicTypeTitleText);
    for (size_t idx = 0; idx < m_musicTypeOptionText.size(); ++idx) {
        m_ctx.window.draw(m_musicTypeOptionText[idx].second);
    }
    m_ctx.window.draw(m_musicTypeOptionIcon.first);
    m_ctx.window.draw(m_musicTypeOptionIcon.second);
}