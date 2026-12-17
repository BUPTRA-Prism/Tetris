#include "entity/optionicon.hpp"

#include "animation/blinkanimation.hpp"
#include "config/ui.hpp"

#include <SFML/Graphics/RenderStates.hpp>
#include <SFML/Graphics/RenderTarget.hpp>

#include <utility>

OptionIcon::OptionIcon(sf::Sprite sprite)
    : m_sprite(std::move(sprite))
    , m_anim({UI::Common::OptionIconVisibleTotalFrame, UI::Common::OptionIconHiddenTotalFrame}) {}

void OptionIcon::playAnim() {
    m_anim.play();
}

void OptionIcon::stopAnim() {
    m_anim.stop();
}

void OptionIcon::update() {
    m_anim.update();
}

void OptionIcon::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    if (m_anim.isVisible()) {
        states.transform *= getTransform();
        target.draw(m_sprite, states);
    }
}