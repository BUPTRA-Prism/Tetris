#include "game/setting.hpp"

Setting::Setting()
    : m_gameType(GameType::TypeA)
    , m_musicType(MusicType::Music1) {}

Setting::GameType Setting::getGameType() const {
    return m_gameType;
}

Setting::MusicType Setting::getMusicType() const {
    return m_musicType;
}