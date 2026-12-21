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

    void update();

    void play();
    void stop();
    void pause();

protected:
    Animation(const Animation& anim) = default;
    Animation& operator=(const Animation& anim) = default;
    Animation(Animation&& anim) noexcept = default;
    Animation& operator=(Animation&& anim) noexcept = default;

    virtual void onUpdate() = 0;
    virtual void onReset() = 0;
};