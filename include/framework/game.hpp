#pragma once

class Setting;

struct Game {
    Setting& setting;

    Game(Setting& setting)
        : setting(setting) {}
};