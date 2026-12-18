#include "manager/assetmanager.hpp"

#include "config/assets.hpp"

#include <cassert>
#include <filesystem>
#include <stdexcept>
#include <vector>

AssetManager::AssetManager() {
    std::vector<std::string_view> texturePath = {Assets::Image::TitleImg,
                                                 Assets::Image::CopyrightImg,
                                                 Assets::Image::MenuImg,
                                                 Assets::Image::MenuOptionIconImg};
    std::vector<std::string_view> fontPath = {Assets::Font::DefaultFont};
    std::vector<std::string_view> soundBufferPath = {Assets::Audio::LoadSceneChunk,
                                                     Assets::Audio::OptionChunk,
                                                     Assets::Audio::BGM1,
                                                     Assets::Audio::BGM2,
                                                     Assets::Audio::BGM3};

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
    auto it = m_texture.find(path);
    if (it == m_texture.end()) {
        throw std::runtime_error("Texture not found: " + std::string(path));
    }
    return it->second;
}

const sf::Font& AssetManager::getFont(std::string_view path) const {
    auto it = m_font.find(path);
    if (it == m_font.end()) {
        throw std::runtime_error("Font not found: " + std::string(path));
    }
    return it->second;
}

const sf::SoundBuffer& AssetManager::getSoundBuffer(std::string_view path) const {
    auto it = m_soundBuffer.find(path);
    if (it == m_soundBuffer.end()) {
        throw std::runtime_error("SoundBuffer not found: " + std::string(path));
    }
    return it->second;
}

void AssetManager::loadTexture(std::string_view path) {
    [[maybe_unused]] const bool inserted =
        m_texture.try_emplace(path, std::filesystem::path(Assets::Image::Folder) / path).second;
    assert(inserted && "Texture already exists");
}

void AssetManager::loadFont(std::string_view path) {
    [[maybe_unused]] const bool inserted =
        m_font.try_emplace(path, std::filesystem::path(Assets::Font::Folder) / path).second;
    assert(inserted && "Font already exists");
}

void AssetManager::loadSoundBuffer(std::string_view path) {
    [[maybe_unused]] const bool inserted =
        m_soundBuffer.try_emplace(path, std::filesystem::path(Assets::Audio::Folder) / path).second;
    assert(inserted && "SoundBuffer already exists");
}