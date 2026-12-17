#include "animation/animation.hpp"

Animation::Animation(unsigned totalLoop)
    : m_curState(State::Stopped)
    , m_totalLoop(totalLoop)
    , m_curLoop(0) {}

void Animation::update() {
    if (m_curState == State::Playing) {
        onUpdate();
        if (m_totalLoop != 0 && m_curLoop >= m_totalLoop) {
            m_curState = State::Finished;
        }
    }
}

void Animation::play() {
    if (m_curState == State::Finished) {
        m_curLoop = 0;
        onReset();
    }
    m_curState = State::Playing;
}

void Animation::stop() {
    m_curState = State::Stopped;
    m_curLoop = 0;
    onReset();
}

void Animation::pause() {
    if (m_curState == State::Playing) {
        m_curState = State::Paused;
    }
}