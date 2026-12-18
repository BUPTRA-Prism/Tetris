#pragma once

#include <cstdint>

class Setting {
public:
    enum class GameType : std::uint8_t {
        TypeA,
        TypeB
    };
    enum class MusicType : std::uint8_t {
        Music1,
        Music2,
        Music3,
        Off
    };

private:
    GameType m_gameType;
    MusicType m_musicType;

public:
    Setting();
    ~Setting() = default;

    Setting(const Setting& setting) = delete;
    Setting& operator=(const Setting& setting) = delete;
    Setting(Setting&& setting) = delete;
    Setting& operator=(Setting&& setting) = delete;

    [[nodiscard]] GameType getGameType() const;
    [[nodiscard]] MusicType getMusicType() const;
    void setGameType(GameType gameType);
    void setMusicType(MusicType musicType);
};