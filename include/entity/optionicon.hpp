#pragma once

#include "animation/blinkanimation.hpp"

#include <SFML/Graphics/Drawable.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Transformable.hpp>

class OptionIcon : public sf::Drawable, public sf::Transformable {
private:
    sf::Sprite m_sprite;
    BlinkAnimation m_anim;

public:
    explicit OptionIcon(sf::Sprite sprite);

    void playAnim();
    void stopAnim();

    void update();

private:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};