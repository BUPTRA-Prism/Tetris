#include "manager/assetmanager.hpp"

#include "config/assets.hpp"

#include <cassert>
#include <filesystem>
#include <stdexcept>
#include <vector>

AssetManager::AssetManager() {
    std::vector texturePath = {Assets::Image::TitleImg,
                               Assets::Image::CopyrightImg,
                               Assets::Image::MenuImg,
                               Assets::Image::MenuTitleFrameImg,
                               Assets::Image::GameTypeOptionLabelFrameImg,
                               Assets::Image::GameTypeOptionLabelFrameHighlightImg,
                               Assets::Image::MusicTypeOptionFrameImg,
                               Assets::Image::MenuOptionIconImg};
    std::vector fontPath = {Assets::Font::DefaultFont};
    std::vector soundBufferPath = {Assets::Audio::LoadSceneChunk, Assets::Audio::OptionChunk};

    for (auto path : texturePath) {
        loadTexture(path);
    }
    for (auto path : fontPath) {
        loadFont(path);
    }
    for (auto path : soundBufferPath) {
        loadSoundBuffer(path);
    }
}

const sf::Texture& AssetManager::getTexture(std::string_view path) const {
    auto it = m_textures.find(path);
    if (it == m_textures.end()) {
        throw std::runtime_error("Texture not found: " + std::string(path));
    }
    return it->second;
}

const sf::Font& AssetManager::getFont(std::string_view path) const {
    auto it = m_fonts.find(path);
    if (it == m_fonts.end()) {
        throw std::runtime_error("Font not found: " + std::string(path));
    }
    return it->second;
}

const sf::SoundBuffer& AssetManager::getSoundBuffer(std::string_view path) const {
    auto it = m_soundBuffers.find(path);
    if (it == m_soundBuffers.end()) {
        throw std::runtime_error("SoundBuffer not found: " + std::string(path));
    }
    return it->second;
}

void AssetManager::loadTexture(std::string_view path) {
    [[maybe_unused]] const bool inserted =
        m_textures.try_emplace(path, std::filesystem::path(Assets::Image::Folder) / path).second;
    assert(inserted && "Texture already exists");
}

void AssetManager::loadFont(std::string_view path) {
    [[maybe_unused]] const bool inserted =
        m_fonts.try_emplace(path, std::filesystem::path(Assets::Font::Folder) / path).second;
    assert(inserted && "Font already exists");
}

void AssetManager::loadSoundBuffer(std::string_view path) {
    [[maybe_unused]] const bool inserted =
        m_soundBuffers.try_emplace(path, std::filesystem::path(Assets::Audio::Folder) / path)
            .second;
    assert(inserted && "SoundBuffer already exists");
}