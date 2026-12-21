#pragma once

#include "animation/blinkanimation.hpp"

#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Drawable.hpp>
#include <SFML/Graphics/RenderStates.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Transformable.hpp>
#include <SFML/System/Vector2.hpp>

class OptionIcon : public sf::Drawable, public sf::Transformable {
public:
    struct IconDesc {
        sf::Sprite sprite;
        sf::Color color = sf::Color::White;
        sf::Vector2f scale = {1, 1};
    };

private:
    sf::Sprite m_sprite;
    BlinkAnimation m_anim;

public:
    explicit OptionIcon(IconDesc desc);

    void playAnim();
    void stopAnim();

    void update();

private:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};