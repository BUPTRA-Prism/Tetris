#include "scene/menuscene.hpp"

#include "config/assets.hpp"
#include "config/key.hpp"
#include "config/ui.hpp"
#include "framework/context.hpp"
#include "framework/game.hpp"
#include "framework/manager.hpp"
#include "game/setting.hpp"
#include "manager/assetmanager.hpp"
#include "manager/inputmanager.hpp"
#include "ui/optionicon.hpp"

#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RenderWindow.hpp>

#include <cassert>
#include <cstddef>

namespace {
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
    , m_gameTypeOptionGroup(
          {OptionGroup::LabelDesc{
               Label(Label::TextDesc{sf::Text(ctx.mgr.assetMgr.getFont(Assets::Font::DefaultFont),
                                              UI::Common::GameTypeATextStr,
                                              UI::Common::FontSize),
                                     UI::MenuScene::GameTypeOptionLabelTextPos},
                     {Label::FrameDesc{sf::Sprite(ctx.mgr.assetMgr.getTexture(
                                           Assets::Image::GameTypeOptionLabelFrameImg)),
                                       {0, 0},
                                       UI::Common::GameTypeAFrameColor},
                      Label::FrameDesc{sf::Sprite(ctx.mgr.assetMgr.getTexture(
                                           Assets::Image::GameTypeOptionLabelFrameHighlightImg)),
                                       UI::MenuScene::GameTypeOptionLabelFrameHighlightPos}}),
               UI::MenuScene::GameTypeOptionAnchorPos},
           OptionGroup::LabelDesc{
               Label(Label::TextDesc{sf::Text(ctx.mgr.assetMgr.getFont(Assets::Font::DefaultFont),
                                              UI::Common::GameTypeBTextStr,
                                              UI::Common::FontSize),
                                     UI::MenuScene::GameTypeOptionLabelTextPos},
                     {Label::FrameDesc{sf::Sprite(ctx.mgr.assetMgr.getTexture(
                                           Assets::Image::GameTypeOptionLabelFrameImg)),
                                       {0, 0},
                                       UI::Common::GameTypeBFrameColor},
                      Label::FrameDesc{sf::Sprite(ctx.mgr.assetMgr.getTexture(
                                           Assets::Image::GameTypeOptionLabelFrameHighlightImg)),
                                       UI::MenuScene::GameTypeOptionLabelFrameHighlightPos}}),
               UI::MenuScene::GameTypeOptionAnchorPos +
                   sf::Vector2f(UI::MenuScene::GameTypeOptionOffsetX, 0)}},
          {OptionGroup::OptionIconDesc{OptionIcon({sf::Sprite(ctx.mgr.assetMgr.getTexture(
                                           Assets::Image::MenuOptionIconImg))}),
                                       UI::MenuScene::GameTypeOptionIconOffset},
           OptionGroup::OptionIconDesc{OptionIcon({sf::Sprite(ctx.mgr.assetMgr.getTexture(
                                                       Assets::Image::MenuOptionIconImg)),
                                                   sf::Color::White,
                                                   {-1, 1}}),
                                       UI::MenuScene::GameTypeOptionIconFlipOffset}},
          OptionGroup::LabelDesc{
              Label(Label::TextDesc{sf::Text(ctx.mgr.assetMgr.getFont(Assets::Font::DefaultFont),
                                             UI::MenuScene::GameTypeTitleStr,
                                             UI::Common::FontSize),
                                    UI::MenuScene::TitleLabelTextPos},
                    {Label::FrameDesc{
                        sf::Sprite(ctx.mgr.assetMgr.getTexture(Assets::Image::MenuTitleFrameImg)),
                        {0, 0}}}),
              UI::MenuScene::GameTypeTitleLabelPos})
    , m_gameTypeOption({Setting::GameType::TypeA, Setting::GameType::TypeB})
    , m_gameTypeOptionIdx(0)
    , m_musicTypeOptionGroup(
          {
              OptionGroup::LabelDesc{Label(Label::TextDesc{sf::Text(ctx.mgr.assetMgr.getFont(
                                                                        Assets::Font::DefaultFont),
                                                                    UI::MenuScene::Music1TextStr,
                                                                    UI::Common::FontSize),
                                                           {0, 0}}),
                                     UI::MenuScene::MusicTypeOptionAnchorPos},
              OptionGroup::LabelDesc{Label(Label::TextDesc{sf::Text(ctx.mgr.assetMgr.getFont(
                                                                        Assets::Font::DefaultFont),
                                                                    UI::MenuScene::Music2TextStr,
                                                                    UI::Common::FontSize),
                                                           {0, 0}}),
                                     UI::MenuScene::MusicTypeOptionAnchorPos +
                                         sf::Vector2f(0, UI::MenuScene::MusicTypeOptionOffsetY)},
              OptionGroup::LabelDesc{
                  Label(
                      Label::TextDesc{sf::Text(ctx.mgr.assetMgr.getFont(Assets::Font::DefaultFont),
                                               UI::MenuScene::Music3TextStr,
                                               UI::Common::FontSize),
                                      {0, 0}}),
                  UI::MenuScene::MusicTypeOptionAnchorPos +
                      sf::Vector2f(0, UI::MenuScene::MusicTypeOptionOffsetY) * 2.0f},
              OptionGroup::LabelDesc{
                  Label(
                      Label::TextDesc{sf::Text(ctx.mgr.assetMgr.getFont(Assets::Font::DefaultFont),
                                               UI::MenuScene::MusicOffTextStr,
                                               UI::Common::FontSize),
                                      {0, 0}}),
                  UI::MenuScene::MusicTypeOptionAnchorPos +
                      sf::Vector2f(0, UI::MenuScene::MusicTypeOptionOffsetY) * 3.0f},
          },
          {OptionGroup::OptionIconDesc{OptionIcon({sf::Sprite(ctx.mgr.assetMgr.getTexture(
                                           Assets::Image::MenuOptionIconImg))}),
                                       sf::Vector2f(UI::MenuScene::MusicTypeOptionIconOffsetX, 0)},
           OptionGroup::OptionIconDesc{
               OptionIcon(
                   {sf::Sprite(ctx.mgr.assetMgr.getTexture(Assets::Image::MenuOptionIconImg)),
                    sf::Color::White,
                    {-1, 1}}),
               sf::Vector2f(UI::MenuScene::MusicTypeOptionIconFlipOffsetX, 0)}},
          OptionGroup::LabelDesc{
              Label(Label::TextDesc{sf::Text(ctx.mgr.assetMgr.getFont(Assets::Font::DefaultFont),
                                             UI::MenuScene::MusicTypeTitleStr,
                                             UI::Common::FontSize),
                                    UI::MenuScene::TitleLabelTextPos},
                    {Label::FrameDesc{
                        sf::Sprite(ctx.mgr.assetMgr.getTexture(Assets::Image::MenuTitleFrameImg)),
                        {0, 0}}}),
              UI::MenuScene::MusicTypeTitleLabelPos},
          OptionGroup::OptionFrameDesc{
              sf::Sprite(ctx.mgr.assetMgr.getTexture(Assets::Image::MusicTypeOptionFrameImg)),
              UI::MenuScene::MusicTypeOptionFramePos})
    , m_musicTypeOptionIdx(0)
    , m_loadSceneChunk(ctx.mgr.assetMgr.getSoundBuffer(Assets::Audio::LoadSceneChunk))
    , m_optionChunk(ctx.mgr.assetMgr.getSoundBuffer(Assets::Audio::OptionChunk)) {
    m_musicTypeOption.emplace_back(
        Setting::MusicType::Music1,
        sf::Music(std::filesystem::path(Assets::Audio::Folder) / Assets::Audio::BGM1));
    m_musicTypeOption.emplace_back(
        Setting::MusicType::Music2,
        sf::Music(std::filesystem::path(Assets::Audio::Folder) / Assets::Audio::BGM2));
    m_musicTypeOption.emplace_back(
        Setting::MusicType::Music3,
        sf::Music(std::filesystem::path(Assets::Audio::Folder) / Assets::Audio::BGM3));
    m_musicTypeOption.emplace_back(Setting::MusicType::Off, std::nullopt);

    assert(!m_gameTypeOption.empty());
    assert(!m_musicTypeOption.empty());

    for (auto& option : m_musicTypeOption) {
        if (option.second) {
            option.second->setLooping(true);
        }
    }
}

void MenuScene::onEnter() {
    m_gameTypeOptionGroup.setIconPos(m_gameTypeOptionIdx);
    m_gameTypeOptionGroup.playIconAnim();

    m_musicTypeOptionGroup.setIconPos(m_musicTypeOptionIdx);
    m_musicTypeOptionGroup.playIconAnim();

    auto& bgm = m_musicTypeOption.at(static_cast<std::size_t>(m_musicTypeOptionIdx)).second;
    if (bgm) {
        bgm->play();
    }
}

void MenuScene::onExit() {
    m_ctx.game.setting.setGameType(
        m_gameTypeOption.at(static_cast<std::size_t>(m_gameTypeOptionIdx)));

    m_gameTypeOptionGroup.stopIconAnim();

    auto& musicTypeOption = m_musicTypeOption.at(static_cast<std::size_t>(m_musicTypeOptionIdx));
    m_ctx.game.setting.setMusicType(musicTypeOption.first);

    m_musicTypeOptionGroup.stopIconAnim();
    if (musicTypeOption.second) {
        musicTypeOption.second->stop();
    }

    m_loadSceneChunk.play();
}

void MenuScene::onUpdate() {
    m_gameTypeOptionGroup.updateIcon();
    m_gameTypeOptionGroup.updateIcon();
    m_musicTypeOptionGroup.updateIcon();
    m_musicTypeOptionGroup.updateIcon();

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
    m_gameTypeOptionGroup.setIconPos(static_cast<std::size_t>(m_gameTypeOptionIdx));

    int preMusicTypeOptionIdx = m_musicTypeOptionIdx;
    m_musicTypeOptionIdx =
        clampIndex(m_musicTypeOptionIdx + musicTypeOptionDelta, m_musicTypeOption);
    int curMusicTypeOptionIdx = m_musicTypeOptionIdx;
    m_musicTypeOptionGroup.setIconPos(static_cast<std::size_t>(curMusicTypeOptionIdx));

    auto& preBGM = m_musicTypeOption.at(static_cast<std::size_t>(preMusicTypeOptionIdx)).second;
    auto& curBGM = m_musicTypeOption.at(static_cast<std::size_t>(curMusicTypeOptionIdx)).second;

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
    m_ctx.window.draw(m_gameTypeOptionGroup);
    m_ctx.window.draw(m_musicTypeOptionGroup);
}