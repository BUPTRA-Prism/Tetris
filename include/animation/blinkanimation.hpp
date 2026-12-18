#pragma once

#include "animation/animation.hpp"

class BlinkAnimation : public Animation {
public:
    struct BlinkPeriod {
        unsigned visibleTotalFrame;
        unsigned hiddenTotalFrame;
    };

private:
    BlinkPeriod m_period;
    unsigned m_curFrame;

    bool m_initVisible;
    bool m_curVisible;

public:
    BlinkAnimation(BlinkPeriod period, bool initVisible = true, unsigned totalLoop = 0);

    [[nodiscard]] bool isVisible() const;

private:
    void onUpdate() override;
    void onReset() override;
};