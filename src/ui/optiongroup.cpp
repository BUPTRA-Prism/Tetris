#include "ui/optiongroup.hpp"

#include <SFML/Graphics/RenderTarget.hpp>

#include <utility>

OptionGroup::OptionGroup(std::vector<LabelDesc> optionDesc,
                         std::vector<OptionIconDesc> optionIconDesc,
                         std::optional<LabelDesc> titleDesc,
                         std::optional<OptionFrameDesc> optionFrameDesc)
    : m_optionIconDesc(std::move(optionIconDesc))
    , m_title(std::nullopt)
    , m_optionFrame(std::nullopt) {
    m_options.reserve(optionDesc.size());
    for (auto& desc : optionDesc) {
        desc.label.setPosition(desc.pos);
        m_options.emplace_back(std::move(desc.label));
    }

    if (titleDesc) {
        m_title = std::move(titleDesc->label);
        m_title->setPosition(titleDesc->pos);
    }

    if (optionFrameDesc) {
        m_optionFrame = std::move(optionFrameDesc->frame);
        m_optionFrame->setPosition(optionFrameDesc->pos);
    }
}

std::size_t OptionGroup::getOptionCnt() const {
    return m_options.size();
}

void OptionGroup::updateIcon() {
    for (auto& desc : m_optionIconDesc) {
        desc.icon.update();
    }
}

void OptionGroup::playIconAnim() {
    for (auto& desc : m_optionIconDesc) {
        desc.icon.playAnim();
    }
}

void OptionGroup::stopIconAnim() {
    for (auto& desc : m_optionIconDesc) {
        desc.icon.stopAnim();
    }
}

void OptionGroup::setIconPos(std::size_t idx) {
    for (auto& desc : m_optionIconDesc) {
        desc.icon.setPosition(m_options.at(idx).getPosition() + desc.offsetFromOption);
    }
}

void OptionGroup::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    states.transform *= getTransform();
    if (m_title) {
        target.draw(*m_title, states);
    }
    for (const auto& desc : m_optionIconDesc) {
        target.draw(desc.icon, states);
    }
    for (const auto& option : m_options) {
        target.draw(option, states);
    }
    if (m_optionFrame) {
        target.draw(*m_optionFrame, states);
    }
}