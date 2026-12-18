#include "scene/menuscene.hpp"

#include "config/assets.hpp"
#include "config/key.hpp"
#include "config/ui.hpp"
#include "entity/optionicon.hpp"
#include "framework/context.hpp"
#include "framework/game.hpp"
#include "framework/manager.hpp"
#include "manager/assetmanager.hpp"
#include "manager/inputmanager.hpp"

#include <SFML/Graphics/RenderWindow.hpp>

#include <cassert>
#include <cstddef>
#include <utility>

namespace {
struct IconOffsetX {
    float normal;
    float flip;
};

void setOptionIconPosition(std::pair<OptionIcon, OptionIcon>& icons,
                           sf::Vector2f optionPos,
                           IconOffsetX offsetX) {
    icons.first.setPosition(optionPos + sf::Vector2f(offsetX.normal, 0));
    icons.second.setPosition(optionPos + sf::Vector2f(offsetX.flip, 0));
}

template <typename T> [[nodiscard]] int clampIndex(int idx, const std::vector<T>& items) {
    assert(!items.empty());
    if (idx < 0) {
        return 0;
    }
    const int maxIdx = static_cast<int>(items.size()) - 1;
    return idx > maxIdx ? maxIdx : idx;
}
} // namespace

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
    , m_musicTypeOptionIcon(OptionIcon(m_optionIconImg), OptionIcon(m_optionIconImg))
    , m_musicTypeOptionIdx(0)
    , m_loadSceneChunk(ctx.mgr.assetMgr.getSoundBuffer(Assets::Audio::LoadSceneChunk))
    , m_optionChunk(ctx.mgr.assetMgr.getSoundBuffer(Assets::Audio::OptionChunk)) {
    m_musicTypeOption.emplace_back(
        Setting::MusicType::Music1,
        MusicTypeOptionContent{
            sf::Text(ctx.mgr.assetMgr.getFont(Assets::Font::DefaultFont),
                     UI::MenuScene::Music1TextStr,
                     UI::Common::FontSize),
            sf::Music(std::filesystem::path(Assets::Audio::Folder) / Assets::Audio::BGM1)});
    m_musicTypeOption.emplace_back(
        Setting::MusicType::Music2,
        MusicTypeOptionContent{
            sf::Text(ctx.mgr.assetMgr.getFont(Assets::Font::DefaultFont),
                     UI::MenuScene::Music2TextStr,
                     UI::Common::FontSize),
            sf::Music(std::filesystem::path(Assets::Audio::Folder) / Assets::Audio::BGM2)});
    m_musicTypeOption.emplace_back(
        Setting::MusicType::Music3,
        MusicTypeOptionContent{
            sf::Text(ctx.mgr.assetMgr.getFont(Assets::Font::DefaultFont),
                     UI::MenuScene::Music3TextStr,
                     UI::Common::FontSize),
            sf::Music(std::filesystem::path(Assets::Audio::Folder) / Assets::Audio::BGM3)});
    m_musicTypeOption.emplace_back(
        Setting::MusicType::Off,
        MusicTypeOptionContent{sf::Text(ctx.mgr.assetMgr.getFont(Assets::Font::DefaultFont),
                                        UI::MenuScene::MusicOffTextStr,
                                        UI::Common::FontSize),
                               std::nullopt});

    assert(!m_gameTypeOption.empty());
    assert(!m_musicTypeOption.empty());

    m_gameTypeTitleText.setPosition(UI::MenuScene::GameTypeTitlePos);
    for (std::size_t idx = 0; idx < m_gameTypeOption.size(); ++idx) {
        m_gameTypeOption[idx].second.setPosition(
            UI::MenuScene::GameTypeOptionAnchorPos +
            sf::Vector2f(UI::MenuScene::GameTypeOptionOffsetX, 0) * static_cast<float>(idx));
    }
    m_gameTypeOptionIcon.second.setScale({-1, 1});

    m_musicTypeTitleText.setPosition(UI::MenuScene::MusicTypeTitlePos);
    for (std::size_t idx = 0; idx < m_musicTypeOption.size(); ++idx) {
        m_musicTypeOption[idx].second.text.setPosition(
            UI::MenuScene::MusicTypeOptionAnchorPos +
            sf::Vector2f(0, UI::MenuScene::MusicTypeOptionOffsetY) * static_cast<float>(idx));
    }
    m_musicTypeOptionIcon.second.setScale({-1, 1});

    for (auto& option : m_musicTypeOption) {
        if (option.second.bgm) {
            option.second.bgm->setLooping(true);
        }
    }
}

void MenuScene::onEnter() {
    setOptionIconPosition(
        m_gameTypeOptionIcon,
        m_gameTypeOption.at(static_cast<std::size_t>(m_gameTypeOptionIdx)).second.getPosition(),
        {UI::MenuScene::GameTypeOptionIconOffsetX, UI::MenuScene::GameTypeOptionIconFlipOffsetX});
    m_gameTypeOptionIcon.first.playAnim();
    m_gameTypeOptionIcon.second.playAnim();

    auto& musicTypeOptionContent =
        m_musicTypeOption.at(static_cast<std::size_t>(m_musicTypeOptionIdx)).second;

    setOptionIconPosition(
        m_musicTypeOptionIcon,
        musicTypeOptionContent.text.getPosition(),
        {UI::MenuScene::MusicTypeOptionIconOffsetX, UI::MenuScene::MusicTypeOptionIconFlipOffsetX});

    m_musicTypeOptionIcon.first.playAnim();
    m_musicTypeOptionIcon.second.playAnim();

    if (musicTypeOptionContent.bgm) {
        musicTypeOptionContent.bgm->play();
    }
}

void MenuScene::onExit() {
    m_ctx.game.setting.setGameType(
        m_gameTypeOption.at(static_cast<std::size_t>(m_gameTypeOptionIdx)).first);

    m_gameTypeOptionIcon.first.stopAnim();
    m_gameTypeOptionIcon.second.stopAnim();

    auto& musicTypeOption = m_musicTypeOption.at(static_cast<std::size_t>(m_musicTypeOptionIdx));
    m_ctx.game.setting.setMusicType(musicTypeOption.first);

    m_musicTypeOptionIcon.first.stopAnim();
    m_musicTypeOptionIcon.second.stopAnim();

    if (musicTypeOption.second.bgm) {
        musicTypeOption.second.bgm->stop();
    }

    m_loadSceneChunk.play();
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

    m_gameTypeOptionIdx = clampIndex(m_gameTypeOptionIdx + gameTypeOptionDelta, m_gameTypeOption);

    setOptionIconPosition(
        m_gameTypeOptionIcon,
        m_gameTypeOption.at(static_cast<std::size_t>(m_gameTypeOptionIdx)).second.getPosition(),
        {UI::MenuScene::GameTypeOptionIconOffsetX, UI::MenuScene::GameTypeOptionIconFlipOffsetX});

    int preMusicTypeOptionIdx = m_musicTypeOptionIdx;
    m_musicTypeOptionIdx =
        clampIndex(m_musicTypeOptionIdx + musicTypeOptionDelta, m_musicTypeOption);
    int curMusicTypeOptionIdx = m_musicTypeOptionIdx;

    auto& preBGM = m_musicTypeOption.at(static_cast<std::size_t>(preMusicTypeOptionIdx)).second.bgm;
    auto& curMusicTypeOptionContent =
        m_musicTypeOption.at(static_cast<std::size_t>(curMusicTypeOptionIdx)).second;
    auto& curBGM = curMusicTypeOptionContent.bgm;

    setOptionIconPosition(
        m_musicTypeOptionIcon,
        curMusicTypeOptionContent.text.getPosition(),
        {UI::MenuScene::MusicTypeOptionIconOffsetX, UI::MenuScene::MusicTypeOptionIconFlipOffsetX});

    if (preMusicTypeOptionIdx != curMusicTypeOptionIdx) {
        if (preBGM) {
            preBGM->stop();
        }
        if (curBGM) {
            curBGM->play();
        }
    }
}

void MenuScene::onDraw() {
    m_ctx.window.draw(m_menuImg);

    m_ctx.window.draw(m_gameTypeTitleText);
    for (auto& option : m_gameTypeOption) {
        m_ctx.window.draw(option.second);
    }
    m_ctx.window.draw(m_gameTypeOptionIcon.first);
    m_ctx.window.draw(m_gameTypeOptionIcon.second);

    m_ctx.window.draw(m_musicTypeTitleText);
    for (auto& option : m_musicTypeOption) {
        m_ctx.window.draw(option.second.text);
    }
    m_ctx.window.draw(m_musicTypeOptionIcon.first);
    m_ctx.window.draw(m_musicTypeOptionIcon.second);
}