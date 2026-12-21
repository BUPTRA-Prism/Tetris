#include "ui/label.hpp"

#include <SFML/Graphics/RenderTarget.hpp>

#include <utility>

Label::Label(TextDesc textDesc, std::vector<FrameDesc> frameDesc)
    : m_text(std::move(textDesc.text)) {
    m_text.setPosition(textDesc.pos);
    m_text.setFillColor(textDesc.color);

    m_frames.reserve(frameDesc.size());
    for (auto& desc : frameDesc) {
        desc.frame.setPosition(desc.pos);
        desc.frame.setColor(desc.color);
        m_frames.emplace_back(std::move(desc.frame));
    }
}

void Label::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    states.transform *= getTransform();
    for (const auto& frame : m_frames) {
        target.draw(frame, states);
    }
    target.draw(m_text, states);
}