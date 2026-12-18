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

#include <cassert>
#include <utility>

MenuScene::MenuScene(Context& ctx, std::function<void(std::string_view)> loadSceneCallback)
    : Scene(ctx, std::move(loadSceneCallback))
    , m_menuImg(ctx.mgr.assetMgr.getTexture(Assets::Image::MenuImg))
    , m_optionIconImg(ctx.mgr.assetMgr.getTexture(Assets::Image::MenuOptionIconImg))
    , m_gameTypeTitleText(ctx.mgr.assetMgr.getFont(Assets::Font::DefaultFont),
                          UI::MenuScene::GameTypeTitleStr,
                          UI::Common::FontSize)
    , m_gameTypeOption({std::make_pair(Setting::GameType::TypeA,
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
    , m_musicTypeOption(
          {std::make_pair(
               Setting::MusicType::Music1,
               MusicTypeContent{sf::Text(ctx.mgr.assetMgr.getFont(Assets::Font::DefaultFont),
                                         UI::MenuScene::Music1TextStr,
                                         UI::Common::FontSize),
                                sf::Sound(ctx.mgr.assetMgr.getSoundBuffer(Assets::Audio::BGM1))}),
           std::make_pair(
               Setting::MusicType::Music2,
               MusicTypeContent{sf::Text(ctx.mgr.assetMgr.getFont(Assets::Font::DefaultFont),
                                         UI::MenuScene::Music2TextStr,
                                         UI::Common::FontSize),
                                sf::Sound(ctx.mgr.assetMgr.getSoundBuffer(Assets::Audio::BGM2))}),
           std::make_pair(
               Setting::MusicType::Music3,
               MusicTypeContent{sf::Text(ctx.mgr.assetMgr.getFont(Assets::Font::DefaultFont),
                                         UI::MenuScene::Music3TextStr,
                                         UI::Common::FontSize),
                                sf::Sound(ctx.mgr.assetMgr.getSoundBuffer(Assets::Audio::BGM3))}),
           std::make_pair(
               Setting::MusicType::Off,
               MusicTypeContent{sf::Text(ctx.mgr.assetMgr.getFont(Assets::Font::DefaultFont),
                                         UI::MenuScene::MusicOffTextStr,
                                         UI::Common::FontSize),
                                std::nullopt})})
    , m_musicTypeOptionIcon(OptionIcon(m_optionIconImg), OptionIcon(m_optionIconImg))
    , m_musicTypeOptionIdx(0)
    , m_loadSceneChunk(ctx.mgr.assetMgr.getSoundBuffer(Assets::Audio::LoadSceneChunk))
    , m_optionChunk(ctx.mgr.assetMgr.getSoundBuffer(Assets::Audio::OptionChunk)) {
    assert(!m_gameTypeOption.empty());
    assert(!m_musicTypeOption.empty());

    m_gameTypeTitleText.setPosition(UI::MenuScene::GameTypeTitlePos);
    for (size_t idx = 0; idx < m_gameTypeOption.size(); ++idx) {
        m_gameTypeOption[idx].second.setPosition(
            UI::MenuScene::GameTypeOptionAnchorPos +
            sf::Vector2f(UI::MenuScene::GameTypeOptionOffsetX, 0) * static_cast<float>(idx));
    }
    m_gameTypeOptionIcon.second.setScale({-1, 1});

    m_musicTypeTitleText.setPosition(UI::MenuScene::MusicTypeTitlePos);
    for (size_t idx = 0; idx < m_musicTypeOption.size(); ++idx) {
        m_musicTypeOption[idx].second.text.setPosition(
            UI::MenuScene::MusicTypeOptionAnchorPos +
            sf::Vector2f(0, UI::MenuScene::MusicTypeOptionOffsetY) * static_cast<float>(idx));
    }
    m_musicTypeOptionIcon.second.setScale({-1, 1});

    for (size_t idx = 0; idx < m_musicTypeOption.size(); ++idx) {
        if (m_musicTypeOption[idx].second.bgm.has_value()) {
            m_musicTypeOption[idx].second.bgm.value().setLooping(true);
        }
    }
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

    if (m_musicTypeOption[m_musicTypeOptionIdx].second.bgm.has_value()) {
        m_musicTypeOption[m_musicTypeOptionIdx].second.bgm.value().play();
    }
}

void MenuScene::onExit() {
    m_loadSceneChunk.play();

    m_gameTypeOptionIcon.first.stopAnim();
    m_gameTypeOptionIcon.second.stopAnim();
    m_musicTypeOptionIcon.first.stopAnim();
    m_musicTypeOptionIcon.second.stopAnim();

    if (m_musicTypeOption[m_musicTypeOptionIdx].second.bgm.has_value()) {
        m_musicTypeOption[m_musicTypeOptionIdx].second.bgm.value().stop();
    }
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

    int gameTypeOptionDelta = 0;
    int musicTypeOptionDelta = 0;
    if (m_ctx.mgr.inputMgr.isKeyJustPressed(Key::LeftKey)) {
        --gameTypeOptionDelta;
    }
    if (m_ctx.mgr.inputMgr.isKeyJustPressed(Key::RightKey)) {
        ++gameTypeOptionDelta;
    }
    if (m_ctx.mgr.inputMgr.isKeyJustPressed(Key::UpKey)) {
        --musicTypeOptionDelta;
    }
    if (m_ctx.mgr.inputMgr.isKeyJustPressed(Key::DownKey)) {
        ++musicTypeOptionDelta;
    }

    if (gameTypeOptionDelta != 0 || musicTypeOptionDelta != 0) {
        m_optionChunk.play();
    }

    m_gameTypeOptionIdx += gameTypeOptionDelta;
    if (m_gameTypeOptionIdx < 0) {
        m_gameTypeOptionIdx = 0;
    } else if (m_gameTypeOptionIdx >= static_cast<int>(m_gameTypeOption.size())) {
        m_gameTypeOptionIdx = static_cast<int>(m_gameTypeOption.size()) - 1;
    }

    auto gameOptionPos = UI::MenuScene::GameTypeOptionAnchorPos +
                         sf::Vector2f(UI::MenuScene::GameTypeOptionOffsetX, 0) *
                             static_cast<float>(m_gameTypeOptionIdx);
    m_gameTypeOptionIcon.first.setPosition(
        gameOptionPos + sf::Vector2f(UI::MenuScene::GameTypeOptionIconOffsetX, 0));
    m_gameTypeOptionIcon.second.setPosition(
        gameOptionPos + sf::Vector2f(UI::MenuScene::GameTypeOptionIconFlipOffsetX, 0));

    int preMusicTypeOptionIdx = m_musicTypeOptionIdx;
    m_musicTypeOptionIdx += musicTypeOptionDelta;
    if (m_musicTypeOptionIdx < 0) {
        m_musicTypeOptionIdx = 0;
    } else if (m_musicTypeOptionIdx >= static_cast<int>(m_musicTypeOption.size())) {
        m_musicTypeOptionIdx = static_cast<int>(m_musicTypeOption.size()) - 1;
    }
    int curMusicTypeOptionIdx = m_musicTypeOptionIdx;

    auto musicOptionPos = UI::MenuScene::MusicTypeOptionAnchorPos +
                          sf::Vector2f(0, UI::MenuScene::MusicTypeOptionOffsetY) *
                              static_cast<float>(m_musicTypeOptionIdx);
    m_musicTypeOptionIcon.first.setPosition(
        musicOptionPos + sf::Vector2f(UI::MenuScene::MusicTypeOptionIconOffsetX, 0));
    m_musicTypeOptionIcon.second.setPosition(
        musicOptionPos + sf::Vector2f(UI::MenuScene::MusicTypeOptionIconFlipOffsetX, 0));

    if (preMusicTypeOptionIdx != curMusicTypeOptionIdx) {
        if (m_musicTypeOption[preMusicTypeOptionIdx].second.bgm.has_value()) {
            m_musicTypeOption[preMusicTypeOptionIdx].second.bgm.value().stop();
        }
        if (m_musicTypeOption[curMusicTypeOptionIdx].second.bgm.has_value()) {
            m_musicTypeOption[curMusicTypeOptionIdx].second.bgm.value().play();
        }
    }
}

void MenuScene::onDraw() {
    m_ctx.window.draw(m_menuImg);

    m_ctx.window.draw(m_gameTypeTitleText);
    for (size_t idx = 0; idx < m_gameTypeOption.size(); ++idx) {
        m_ctx.window.draw(m_gameTypeOption[idx].second);
    }
    m_ctx.window.draw(m_gameTypeOptionIcon.first);
    m_ctx.window.draw(m_gameTypeOptionIcon.second);

    m_ctx.window.draw(m_musicTypeTitleText);
    for (size_t idx = 0; idx < m_musicTypeOption.size(); ++idx) {
        m_ctx.window.draw(m_musicTypeOption[idx].second.text);
    }
    m_ctx.window.draw(m_musicTypeOptionIcon.first);
    m_ctx.window.draw(m_musicTypeOptionIcon.second);
}