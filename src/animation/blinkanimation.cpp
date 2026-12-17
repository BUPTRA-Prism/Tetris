#include "animation/blinkanimation.hpp"

BlinkAnimation::BlinkAnimation(BlinkPeriod period, bool initVisible, unsigned totalLoop)
    : Animation(totalLoop)
    , m_period(period)
    , m_curFrame(0)
    , m_initVisible(initVisible)
    , m_curVisible(initVisible) {}

bool BlinkAnimation::isVisible() const {
    return m_curVisible;
}

void BlinkAnimation::onUpdate() {
    unsigned totalFrame = m_curVisible ? m_period.visibleTotalFrame : m_period.hiddenTotalFrame;
    if (m_curFrame >= totalFrame) {
        if (m_curVisible == !m_initVisible) {
            ++m_curLoop;
        }
        m_curVisible = !m_curVisible;
        m_curFrame = 1;
    } else {
        ++m_curFrame;
    }
}

void BlinkAnimation::onReset() {
    m_curVisible = m_initVisible;
    m_curFrame = 0;
}