#pragma once

#include <cstdint>

class Animation {
protected:
    enum class State : std::uint8_t {
        Stopped,
        Playing,
        Paused,
        Finished
    };

    State m_curState;

    unsigned m_totalLoop;
    unsigned m_curLoop;

public:
    explicit Animation(unsigned totalLoop = 0);
    virtual ~Animation() = default;

    Animation(const Animation& anim) = delete;
    Animation& operator=(const Animation& anim) = delete;

    void update();

    void play();
    void stop();
    void pause();

protected:
    Animation(Animation&& anim) noexcept = default;
    Animation& operator=(Animation&& anim) noexcept = default;

    virtual void onUpdate() = 0;
    virtual void onReset() = 0;
};