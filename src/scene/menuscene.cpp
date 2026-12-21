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
#include <filesystem>

namespace {
struct OptionIconOffset {
    sf::Vector2f normal;
    sf::Vector2f flip;
};

std::vector<OptionGroup::OptionIconDesc> makeOptionIconDesc(Context& ctx, OptionIconOffset offset) {
    auto optionIconWithScale = [&](sf::Vector2f scale = {1, 1}) {
        return OptionIcon(
            {sf::Sprite(ctx.mgr.assetMgr.getTexture(Assets::Image::MenuOptionIconImg)),
             sf::Color::White,
             scale});
    };

    OptionIcon icon = optionIconWithScale();
    OptionIcon flipIcon = optionIconWithScale({-1, 1});

    return std::vector{OptionGroup::OptionIconDesc{std::move(icon), offset.normal},
                       OptionGroup::OptionIconDesc{std::move(flipIcon), offset.flip}};
}

OptionGroup::LabelDesc makeOptionGroupTitleDesc(Context& ctx, std::string_view titleStr) {
    Label::TextDesc titleTextDesc{sf::Text(ctx.mgr.assetMgr.getFont(Assets::Font::DefaultFont),
                                           titleStr,
                                           UI::Common::FontSize),
                                  UI::MenuScene::TitleTextPos};
    Label::FrameDesc titleFrameDesc{
        sf::Sprite(ctx.mgr.assetMgr.getTexture(Assets::Image::MenuTitleFrameImg))};

    return OptionGroup::LabelDesc{Label(std::move(titleTextDesc), {std::move(titleFrameDesc)})};
}

OptionGroup makeGameTypeOptionGroup(Context& ctx) {
    auto optionLabelTextDesc = [&](std::string_view str) {
        return Label::TextDesc{sf::Text(ctx.mgr.assetMgr.getFont(Assets::Font::DefaultFont),
                                        str,
                                        UI::Common::FontSize),
                               UI::MenuScene::GameTypeOptionLabelTextPos};
    };

    auto optionLabelFrameDesc = [&](sf::Color color) {
        return std::vector{
            Label::FrameDesc{
                sf::Sprite(ctx.mgr.assetMgr.getTexture(Assets::Image::GameTypeOptionLabelFrameImg)),
                {},
                color},
            Label::FrameDesc{sf::Sprite(ctx.mgr.assetMgr.getTexture(
                                 Assets::Image::GameTypeOptionLabelFrameHighlightImg)),
                             UI::MenuScene::GameTypeOptionLabelFrameHighlightPos}};
    };

    std::vector optionLabelTextAndFrameColor{
        std::pair{UI::Common::GameTypeATextStr, UI::Common::GameTypeAFrameColor},
        std::pair{UI::Common::GameTypeBTextStr, UI::Common::GameTypeBFrameColor}};
    std::vector<OptionGroup::LabelDesc> optionDesc;
    optionDesc.reserve(optionLabelTextAndFrameColor.size());
    for (std::size_t idx = 0; idx < optionLabelTextAndFrameColor.size(); ++idx) {
        Label label(optionLabelTextDesc(optionLabelTextAndFrameColor[idx].first),
                    optionLabelFrameDesc(optionLabelTextAndFrameColor[idx].second));
        optionDesc.emplace_back(OptionGroup::LabelDesc{
            std::move(label),
            UI::MenuScene::GameTypeOptionAnchorPos +
                sf::Vector2f(UI::MenuScene::GameTypeOptionOffsetX, 0) * static_cast<float>(idx)});
    }

    OptionIconOffset offset{UI::MenuScene::GameTypeOptionIconOffset,
                            UI::MenuScene::GameTypeOptionIconFlipOffset};

    return OptionGroup(std::move(optionDesc),
                       makeOptionIconDesc(ctx, offset),
                       makeOptionGroupTitleDesc(ctx, UI::MenuScene::GameTypeTitleStr));
}

OptionGroup makeMusicTypeOptionGroup(Context& ctx) {
    auto optionLabelTextDesc = [&](std::string_view str) {
        return Label::TextDesc{sf::Text(ctx.mgr.assetMgr.getFont(Assets::Font::DefaultFont),
                                        str,
                                        UI::Common::FontSize)};
    };

    std::vector optionLabelText{UI::MenuScene::Music1TextStr,
                                UI::MenuScene::Music2TextStr,
                                UI::MenuScene::Music3TextStr,
                                UI::MenuScene::MusicOffTextStr};
    std::vector<OptionGroup::LabelDesc> optionDesc;
    optionDesc.reserve(optionLabelText.size());
    for (std::size_t idx = 0; idx < optionLabelText.size(); ++idx) {
        Label label(optionLabelTextDesc(optionLabelText[idx]));
        optionDesc.emplace_back(OptionGroup::LabelDesc{
            std::move(label),
            UI::MenuScene::MusicTypeOptionAnchorPos +
                sf::Vector2f(0, UI::MenuScene::MusicTypeOptionOffsetY) * static_cast<float>(idx)});
    }

    OptionIconOffset offset{sf::Vector2f(UI::MenuScene::MusicTypeOptionIconOffsetX, 0),
                            sf::Vector2f(UI::MenuScene::MusicTypeOptionIconFlipOffsetX, 0)};

    OptionGroup::OptionFrameDesc optionFrameDesc{
        sf::Sprite(ctx.mgr.assetMgr.getTexture(Assets::Image::MusicTypeOptionFrameImg)),
        UI::MenuScene::MusicTypeOptionFramePos};

    return OptionGroup(std::move(optionDesc),
                       makeOptionIconDesc(ctx, offset),
                       makeOptionGroupTitleDesc(ctx, UI::MenuScene::MusicTypeTitleStr),
                       std::move(optionFrameDesc));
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
    , m_gameTypeOptionGroup(makeGameTypeOptionGroup(ctx))
    , m_gameTypeOption({Setting::GameType::TypeA, Setting::GameType::TypeB})
    , m_gameTypeOptionIdx(0)
    , m_musicTypeOptionGroup(makeMusicTypeOptionGroup(ctx))
    , m_musicTypeOptionIdx(0)
    , m_loadSceneChunk(ctx.mgr.assetMgr.getSoundBuffer(Assets::Audio::LoadSceneChunk))
    , m_optionChunk(ctx.mgr.assetMgr.getSoundBuffer(Assets::Audio::OptionChunk)) {
    m_gameTypeOptionGroup.setPosition(UI::MenuScene::GameTypeOptionGroupPos);
    m_musicTypeOptionGroup.setPosition(UI::MenuScene::MusicTypeOptionGroupPos);

    auto insertBGM = [&](Setting::MusicType type, std::optional<std::string_view> path) {
        std::optional<sf::Music> bgm = std::nullopt;
        if (path) {
            bgm = sf::Music(std::filesystem::path(Assets::Audio::Folder) / *path);
            bgm->setLooping(true);
        }
        m_musicTypeOption.emplace_back(type, std::move(bgm));
    };

    std::vector<std::pair<Setting::MusicType, std::optional<std::string_view>>> bgmMsg{
        std::pair{Setting::MusicType::Music1, Assets::Audio::BGM1},
        std::pair{Setting::MusicType::Music2, Assets::Audio::BGM2},
        std::pair{Setting::MusicType::Music3, Assets::Audio::BGM3},
        std::pair{Setting::MusicType::Off, std::nullopt}};
    for (auto& [type, path] : bgmMsg) {
        insertBGM(type, path);
    }

    assert(!m_gameTypeOption.empty() &&
           m_gameTypeOption.size() == m_gameTypeOptionGroup.getOptionCnt() &&
           "Game type option count mismatch");
    assert(!m_musicTypeOption.empty() &&
           m_musicTypeOption.size() == m_musicTypeOptionGroup.getOptionCnt() &&
           "Music type option count mismatch");
}

void MenuScene::onEnter() {
    m_gameTypeOptionGroup.setIconPos(static_cast<std::size_t>(m_gameTypeOptionIdx));
    m_gameTypeOptionGroup.playIconAnim();

    m_musicTypeOptionGroup.setIconPos(static_cast<std::size_t>(m_musicTypeOptionIdx));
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