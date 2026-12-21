#pragma once

#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Drawable.hpp>
#include <SFML/Graphics/RenderStates.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/Transformable.hpp>
#include <SFML/System/Vector2.hpp>

#include <vector>

class Label : public sf::Drawable, public sf::Transformable {
public:
    struct TextDesc {
        sf::Text text;
        sf::Vector2f pos = {};
        sf::Color color = sf::Color::White;
    };

    struct FrameDesc {
        sf::Sprite frame;
        sf::Vector2f pos = {};
        sf::Color color = sf::Color::White;
    };

private:
    sf::Text m_text;
    std::vector<sf::Sprite> m_frames;

public:
    Label(TextDesc textDesc, std::vector<FrameDesc> frameDesc = {});

private:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};