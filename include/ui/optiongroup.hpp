#pragma once

#include "ui/label.hpp"
#include "ui/optionicon.hpp"

#include <SFML/Graphics/Drawable.hpp>
#include <SFML/Graphics/RenderStates.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Transformable.hpp>
#include <SFML/System/Vector2.hpp>

#include <cstddef>
#include <optional>
#include <vector>

class OptionGroup : public sf::Drawable, public sf::Transformable {
public:
    struct LabelDesc {
        Label label;
        sf::Vector2f pos = {};
    };

    struct OptionIconDesc {
        OptionIcon icon;
        sf::Vector2f offsetFromOption;
    };

    struct OptionFrameDesc {
        sf::Sprite frame;
        sf::Vector2f pos;
    };

private:
    std::vector<Label> m_options;
    std::vector<OptionIconDesc> m_optionIconDesc;
    std::optional<Label> m_title;
    std::optional<sf::Sprite> m_optionFrame;

public:
    OptionGroup(std::vector<LabelDesc> optionDesc,
                std::vector<OptionIconDesc> optionIconDesc,
                std::optional<LabelDesc> titleDesc = std::nullopt,
                std::optional<OptionFrameDesc> optionFrameDesc = std::nullopt);

    std::size_t getOptionCnt() const;

    void updateIcon();
    void playIconAnim();
    void stopIconAnim();
    void setIconPos(std::size_t idx);

private:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};