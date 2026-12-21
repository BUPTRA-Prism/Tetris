#pragma once

#include <SFML/Audio/SoundBuffer.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/Texture.hpp>

#include <string_view>
#include <unordered_map>

class AssetManager {
private:
    std::unordered_map<std::string_view, sf::Texture> m_textures;
    std::unordered_map<std::string_view, sf::Font> m_fonts;
    std::unordered_map<std::string_view, sf::SoundBuffer> m_soundBuffers;

public:
    AssetManager();
    ~AssetManager() = default;

    AssetManager(const AssetManager& mgr) = delete;
    AssetManager& operator=(const AssetManager& mgr) = delete;
    AssetManager(AssetManager&& mgr) = delete;
    AssetManager& operator=(AssetManager&& mgr) = delete;

    [[nodiscard]] const sf::Texture& getTexture(std::string_view path) const;
    [[nodiscard]] const sf::Font& getFont(std::string_view path) const;
    [[nodiscard]] const sf::SoundBuffer& getSoundBuffer(std::string_view path) const;

private:
    void loadTexture(std::string_view path);
    void loadFont(std::string_view path);
    void loadSoundBuffer(std::string_view path);
};