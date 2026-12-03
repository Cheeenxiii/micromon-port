#include "game/PROBattleSkillSelector.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[PROBattleSkillSelector init]
// PORT-AUTO
bool PROBattleSkillSelector::init()
{
    if (!ax::Node::init())
        return false;
    {
        this->loadBackground();
        this->loadBackMenu();
    }
    return true;
}

// PORT: -[PROBattleSkillSelector onEnter]
// PORT-AUTO
void PROBattleSkillSelector::onEnter()
{
    ax::Node::onEnter();
    this->loadSkillsMenu();
    this->loadStaminaLabel();
    return;
}

// PORT: -[PROBattleSkillSelector loadBackground]  @ 0x001193bc
void PROBattleSkillSelector::loadBackground()
{
    _background = Sprite::create("PROBattleSkillSelectorBG.png");
    _background->setPosition(Vec2(240.0f, 160.0f));
    addChild(_background, 0);
    _background->setOpacity(0xa0);
}

// PORT: -[PROBattleSkillSelector loadSkillsMenu]  @ 0x00119444
void PROBattleSkillSelector::loadSkillsMenu()
{
    _skillsMenu = Menu::create();
    _skillsMenu->setPosition(Vec2::ZERO);
    // Two rows of two slots, centred on the background; slot positions are truncated to whole points.
    for (int row = 0; row < 2; row++)
    {
        for (int col = 0; col < 2; col++)
        {
            const int index = row * 2 + col;
            if (index >= static_cast<int>(backMonsterSkills().size()))
                continue;
            auto* slot = skillSlotForSkillName(at(backMonsterSkills(), index).asString());
            if (!slot)
                continue;
            const Size bg   = _background->getContentSize();
            const Size size = slot->getContentSize();
            const float x0  = static_cast<float>(static_cast<int>(bg.width * 0.5f - size.width * 0.5f));
            const float x   = static_cast<float>(static_cast<int>(col * size.width + x0));
            const float y0  = static_cast<float>(static_cast<int>(bg.height * 0.5f + size.height * 0.5f));
            const float y   = static_cast<float>(static_cast<int>(y0 - row * size.height));
            slot->setOpacity(0xd2);
            slot->setPosition(Vec2(x, y));
            _skillsMenu->addChild(slot);
            if (slot->getTag() != -100)
                slot->setTag(index);
        }
    }
    _background->addChild(_skillsMenu, 0);
}

// PORT: -[PROBattleSkillSelector loadStaminaLabel]  @ 0x00119738
void PROBattleSkillSelector::loadStaminaLabel()
{
    const auto& stats = asMap(at(battleScene()->getMonsterInstanceDataForDirection("Back"), "Stats"));
    const int ep      = at(stats, "EP").asInt();
    const int maxEp   = at(stats, "MAXEP").asInt();
    auto* label       = Label::createWithSystemFont(nsformat("%d / %d", ep, maxEp), "Arial", 40.0f);
    label->setColor(Color3B(0xff, 0xdc, 0x00));
    label->setPosition(Vec2(240.0f, 35.0f));
    addChild(label, 1000);
}

// PORT: -[PROBattleSkillSelector skillSlotForSkillName:]  @ 0x00119880
ax::MenuItemImage* PROBattleSkillSelector::skillSlotForSkillName(const std::string& name0)
{
    const auto& skill = asMap(at(GameData::sharedData()->skillsData(), name0));
    const auto& stats = asMap(at(battleScene()->getMonsterInstanceDataForDirection("Back"), "Stats"));
    const int ep      = at(stats, "EP").asInt();
    const int cost    = at(skill, "EP").asInt();
    // Slots the monster can't afford are dimmed and can't be chosen (tag -100).
    const bool tooCostly = ep < cost;

    auto* slot = MenuItemImage::create("PROBattleSkillSelectorSlot1.png", "PROBattleSkillSelectorSlot2.png",
                                       [this](ax::Object* sender) { skillSlotChosen(sender); });
    slot->setPosition(Vec2::ZERO);
    if (tooCostly)
        slot->setOpacity(100);
    const Size slotSize = slot->getContentSize();

    auto* icon = Sprite::create(at(skill, "Icon").asString());
    if (icon)
    {
        icon->setPosition(Vec2(icon->getContentSize().width * 0.5f, slotSize.height * 0.5f));
        slot->addChild(icon, 0);
        if (tooCostly)
            icon->setOpacity(100);
    }

    auto* nameLabel = Label::createWithSystemFont(name0, "Arial", 15.0f);
    nameLabel->setAnchorPoint(Vec2(0.0f, 0.5f));
    nameLabel->setPosition(Vec2(55.0f, slotSize.height - 11.0f));
    nameLabel->setColor(Color3B::BLACK);
    slot->addChild(nameLabel, 0);
    if (tooCostly)
        nameLabel->setOpacity(100);

    // Word-wrap the description into lines of at most 22 characters.
    std::vector<std::string> lines{""};
    for (const auto& word : split(at(skill, "Description").asString(), " "))
    {
        if (lines.back().size() + word.size() > 22)
            lines.push_back("");
        lines.back() = nsformat("%@ %@", lines.back(), word);
    }
    int lineIndex = 0;
    for (const auto& line : lines)
    {
        auto* lineLabel = Label::createWithSystemFont(line, "Arial", 9.5f);
        lineLabel->setAnchorPoint(Vec2(0.0f, 0.5f));
        lineLabel->setPosition(Vec2(70.0f, static_cast<float>((slotSize.height - 25.0f) + lineIndex * -9.5)));
        lineLabel->setColor(Color3B::BLACK);
        slot->addChild(lineLabel, 0);
        if (tooCostly)
            lineLabel->setOpacity(100);
        lineIndex++;
    }

    auto* costLabel = Label::createWithSystemFont(nsformat("Requires %d stamina", cost), "Arial", 9.5f);
    costLabel->setAnchorPoint(Vec2(0.0f, 0.5f));
    costLabel->setPosition(Vec2(70.0f, 15.0f));
    costLabel->setColor(Color3B(0xbe, 0x6e, 0x00));
    slot->addChild(costLabel, 0);
    if (tooCostly)
    {
        costLabel->setColor(Color3B(0xdc, 0x00, 0x00));
        slot->setTag(-100);
    }
    return slot;
}

// PORT: -[PROBattleSkillSelector skillSlotChosen:]  @ 0x00119f90
void PROBattleSkillSelector::skillSlotChosen(ax::Object* chosen0)
{
    auto* item = dynamic_cast<ax::Node*>(chosen0);
    if (!item || item->getTag() == -100)
        return;
    const std::string skill = at(backMonsterSkills(), item->getTag()).asString();
    if (auto* menu = battleMenu())
        menu->skillChosen(skill);
}

// PORT: -[PROBattleSkillSelector loadBackMenu]  @ 0x0011a00c
void PROBattleSkillSelector::loadBackMenu()
{
    auto* menu = Menu::create();
    menu->setPosition(Vec2::ZERO);
    auto* back      = MenuItemImage::create("PROBattleSkillSelectorBack1.png", "PROBattleSkillSelectorBack2.png",
                                            [this](ax::Object* sender) { backButtonPressed(sender); });
    const Size size = back->getContentSize();
    back->setPosition(Vec2(480.0f - size.width * 0.5f, 320.0f - size.height * 0.5f));
    menu->addChild(back, 0);
    back->setScale(0.0f);
    back->runAction(ScaleTo::create(0.3f, 1.0f));
    addChild(menu, 1);
}

// PORT: -[PROBattleSkillSelector backButtonPressed:]
// PORT-AUTO
void PROBattleSkillSelector::backButtonPressed(ax::Object* pressed0)
{
    return;
}

// PORT: -[PROBattleSkillSelector battleMenu]
// PORT-AUTO
PROBattleMenu* PROBattleSkillSelector::battleMenu()
{
    auto IVar1 = this->getParent();
    return dynamic_cast<PROBattleMenu*>(IVar1);
}

// PORT: -[PROBattleSkillSelector battleScene]
// PORT-AUTO
PROBattleScene* PROBattleSkillSelector::battleScene()
{
    auto IVar1 = this->getParent();
    IVar1      = (IVar1)->getParent();
    return dynamic_cast<PROBattleScene*>(IVar1);
}

// PORT: -[PROBattleSkillSelector backMonsterSkills]  @ 0x0011a1cc
ax::ValueVector PROBattleSkillSelector::backMonsterSkills()
{
    return asList(at(battleScene()->getMonsterInstanceDataForDirection("Back"), "Skills"));
}

// PORT: -[PROBattleSkillSelector getMenu]
// PORT-AUTO
ax::Menu* PROBattleSkillSelector::getMenu()
{
    return _skillsMenu;
}

}  // namespace mm
