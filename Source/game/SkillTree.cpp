#include "game/SkillTree.h"

#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
namespace
{
const ValueMap& stats(const ValueMap& data)
{
    return asMap(at(data, "Stats"));
}
}  // namespace

// PORT: -[SkillTree init]  @ 0x0014dd9c
bool SkillTree::init()
{
    if (!ax::Layer::init())
        return false;
    // The screen works on the first monster of the party.
    auto& data = GameData::sharedData()->playerData();
    auto it    = data.find("PlayerMobimon");
    if (it == data.end() || it->second.getType() != Value::Type::VECTOR)
        return true;
    ValueVector& party = it->second.asValueVector();
    if (party.empty() || party[0].getType() != Value::Type::MAP)
        return true;
    _data = &party[0].asValueMap();
    _descriptionLabels.clear();
    _loadedActiveSkills.clear();
    _loadedPassiveSkills.clear();
    _activeSkillPermissions.clear();
    _passiveSkillPermissions.clear();
    loadBackground();
    loadMonsterSprite();
    loadSystemLabels();
    loadDescriptionWithText("Tap a skill to see description.");
    loadActiveSkillsMenu();
    loadPassiveSkillsMenu();
    return true;
}

// PORT: -[SkillTree initWithMicromonData:]  @ 0x0014df74
bool SkillTree::initWithMicromonData(ax::ValueMap& data0)
{
    if (!ax::Layer::init())
        return false;
    _data = &data0;
    loadBackground();
    return true;
}

// PORT: -[SkillTree loadBackground]  @ 0x0014dfdc
void SkillTree::loadBackground()
{
    auto* white = Sprite::create("WHITE.png");
    white->setPosition(Vec2(240.0f, 160.0f));
    addChild(white, 0);
    white->setColor(Color3B(0x3c, 0x96, 0xb4));
    _background = Sprite::create("SkillTreeBG.png");
    _background->setPosition(Vec2(240.0f, 160.0f));
    addChild(_background, 1);
}

// PORT: -[SkillTree loadMonsterSprite]  @ 0x0014e0b8
void SkillTree::loadMonsterSprite()
{
    _monsterSprite =
        mm::create<PROBattleMonster>([&](PROBattleMonster* o) { return o->initWithDataAndDirection(*_data, "Front"); });
    if (!_monsterSprite)
        return;
    _monsterSprite->setPosition(Vec2(-15.0f, -5.0f));
    addChild(_monsterSprite, 2);
    _monsterSprite->sprite()->setPosition(Vec2(75.0f, 50.0f));
    _monsterSprite->sprite()->setAnchorPoint(Vec2(0.5f, 0.0f));
    _monsterSprite->sprite()->setScale(0.75f);
    _monsterSprite->playIdleAnimation();
}

// PORT: -[SkillTree loadSystemLabels]  @ 0x0014e1d8
void SkillTree::loadSystemLabels()
{
    const Color3B white(255, 255, 255);
    addChild(labelWithSizeAndColorAt("M-LINKER SKILL TREE", 25.0f, white, Vec2(8.0f, 287.0f)), 4);
    addChild(labelWithSizeAndColorAt(at(*_data, "Name").asString(), 15.0f, white, Vec2(8.0f, 262.0f)), 4);
    addChild(labelWithSizeAndColorAt(nsformat("LV %d", objc::intValue(at(stats(*_data), "LEVEL"))), 15.0f, white,
                                     Vec2(80.0f, 262.0f)),
             4);
    addChild(labelWithSizeAndColorAt("ACTIVE SKILLS", 15.0f, white, Vec2(143.0f, 262.0f)), 4);
    addChild(labelWithSizeAndColorAt("PASSIVE", 15.0f, white, Vec2(335.0f, 262.0f)), 4);
    addChild(labelWithSizeAndColorAt(nsformat("Battles fought: %d", objc::intValue(at(*_data, "Battles"))), 12.0f,
                                     white, Vec2(8.0f, 7.0f)),
             4);
    addChild(labelWithSizeAndColorAt(nsformat("Times fainted: %d", objc::intValue(at(*_data, "Lost"))), 12.0f, white,
                                     Vec2(165.0f, 7.0f)),
             4);
    const ValueMap& info = asMap(at(GameData::sharedData()->mobimon(), at(*_data, "Name").asString()));
    addChild(labelWithSizeAndColorAt(nsformat("Stage: %d", objc::intValue(at(info, "Stage"))), 12.0f, white,
                                     Vec2(310.0f, 7.0f)),
             4);
}

// PORT: -[SkillTree loadDescriptionWithText:]  @ 0x0014e53c
void SkillTree::loadDescriptionWithText(const std::string& text0)
{
    for (Label* label : _descriptionLabels)
        label->removeFromParentAndCleanup(true);
    _descriptionLabels.clear();

    // The description is wrapped into lines of about 24 characters.
    std::vector<std::string> lines{""};
    for (const std::string& word : split(text0, " "))
    {
        if (lines.back().size() + word.size() > 0x18)
            lines.push_back("");
        lines.back() = nsformat("%@ %@", lines.back(), word);
    }
    int y = 0x73;
    for (const std::string& line : lines)
    {
        auto* label = labelWithSizeAndColorAt(line, 10.0f, Color3B(0, 0, 0), Vec2(4.0f, static_cast<float>(y)));
        addChild(label, 4);
        _descriptionLabels.pushBack(label);
        y -= 15;
    }
}

// PORT: -[SkillTree loadActiveSkillsMenu]  @ 0x0014e83c
void SkillTree::loadActiveSkillsMenu()
{
    _activeSkillsMenu = Menu::create();
    _activeSkillsMenu->setPosition(Vec2::ZERO);
    addChild(_activeSkillsMenu, 10);

    // Twelve slots in four rows of three, from the top down.
    for (int row = 0; row < 4; ++row)
    {
        for (int col = 0; col < 3; ++col)
        {
            auto* slot      = MenuItemImage::create("SkillTreeSlot1.png", "SkillTreeSlot2.png",
                                                    [this](ax::Object* sender) { activeSkillSlotPressed(sender); });
            const Size size = slot->getContentSize();
            slot->setPosition(Vec2(static_cast<float>(col) * (size.width + 6.0f) + 170.0f,
                                   234.0f - static_cast<float>(row) * (size.height + 1.0f)));
            _activeSkillsMenu->addChild(slot, 0);
            slot->setTag(row * 3 + col);
        }
    }

    // The skill tree maps the level that unlocks skills to a comma separated list of them.
    const ValueMap& info = asMap(at(GameData::sharedData()->mobimon(), at(*_data, "Name").asString()));
    const ValueMap& tree = asMap(at(info, "SkillTree"));
    int index            = 0;
    for (int level = 0; level < 100; ++level)
    {
        auto it = tree.find(nsformat("%d", level));
        if (it == tree.end())
            continue;
        for (const std::string& skill : split(objc::str(it->second), ","))
        {
            _loadedActiveSkills.push_back(Value(skill));
            populateSkillSlotWithSkillAndLevelRequirementAndActive(_activeSkillsMenu->getChildByTag(index), skill,
                                                                   level, true);
            if (objc::containsObject(asList(at(*_data, "Skills")), Value(skill)))
                activateSkillAtSlotIndex(index);
            ++index;
        }
    }
}

// PORT: -[SkillTree loadPassiveSkillsMenu]  @ 0x0014eca0
void SkillTree::loadPassiveSkillsMenu()
{
    _passiveSkillsMenu = Menu::create();
    _passiveSkillsMenu->setPosition(Vec2::ZERO);
    addChild(_passiveSkillsMenu, 10);

    // Three slots in a column.
    for (int i = 0; i < 3; ++i)
    {
        auto* slot      = MenuItemImage::create("SkillTreeSlot1.png", "SkillTreeSlot2.png",
                                                [this](ax::Object* sender) { passiveSkillSlotPressed(sender); });
        const Size size = slot->getContentSize();
        slot->setPosition(Vec2(365.0f, 234.0f - static_cast<float>(i) * (size.height + 1.0f)));
        _passiveSkillsMenu->addChild(slot, 0);
        slot->setTag(i);
    }

    const ValueMap& info = asMap(at(GameData::sharedData()->mobimon(), at(*_data, "Name").asString()));
    const ValueMap& tree = asMap(at(info, "PassiveSkillTree"));
    int index            = 0;
    for (int level = 0; level < 100; ++level)
    {
        auto it = tree.find(nsformat("%d", level));
        if (it == tree.end())
            continue;
        for (const std::string& skill : split(objc::str(it->second), ","))
        {
            _loadedPassiveSkills.push_back(Value(skill));
            populateSkillSlotWithSkillAndLevelRequirementAndActive(_passiveSkillsMenu->getChildByTag(index), skill,
                                                                   level, false);
            if (objc::str(at(*_data, "PassiveSkill")) == skill)
                activatePassiveSkillAtSlotIndex(index);
            ++index;
        }
    }
}

// PORT: -[SkillTree label:withSize:andColor:at:]  @ 0x0014f0c8
ax::Label* SkillTree::labelWithSizeAndColorAt(const std::string& label0,
                                              float size1,
                                              const ax::Color3B& color2,
                                              const ax::Vec2& at3)
{
    auto* label = Label::createWithSystemFont(label0, "Arial", size1);
    label->setAnchorPoint(Vec2::ZERO);
    label->setPosition(at3);
    label->setColor(color2);
    return label;
}

// PORT: -[SkillTree populateSkillSlot:withSkill:andLevelRequirement:andActive:]  @ 0x0014f144
void SkillTree::populateSkillSlotWithSkillAndLevelRequirementAndActive(ax::Node* slot0,
                                                                       const std::string& skill1,
                                                                       int requirement2,
                                                                       bool active3)
{
    auto* gd               = GameData::sharedData();
    const ValueMap& skills = active3 ? gd->skillsData() : gd->passiveSkillsData();
    auto* icon             = Sprite::create(at(asMap(at(skills, skill1)), "Icon").asString());
    const Size size        = slot0 ? slot0->getContentSize() : Size::ZERO;
    icon->setPosition(Vec2(size.width * 0.5f, size.height * 0.5f));
    if (slot0)
        slot0->addChild(icon, 0);
    icon->setScale(0.5f);
    icon->setTag(10);

    if (slot0)
        slot0->addChild(labelWithSizeAndColorAt(skill1, 7.0f, Color3B(0, 0, 0), Vec2(3.0f, size.height - 10.0f)));

    ValueVector& permissions = active3 ? _activeSkillPermissions : _passiveSkillPermissions;
    if (objc::intValue(at(stats(*_data), "LEVEL")) < requirement2)
    {
        // Skills above the monster's level are locked and show their level requirement.
        permissions.push_back(Value("NO"));
        auto* lock = Sprite::create("SkillTreeLock.png");
        lock->setPosition(Vec2(size.width * 0.5f, size.height * 0.5f - 3.0f));
        if (slot0)
            slot0->addChild(lock, 10);
        lock->setOpacity(220);
        auto* label = Label::createWithSystemFont(nsformat("%d", requirement2), "Arial", 12.0f);
        label->setPosition(Vec2(16.0f, 14.0f));
        label->setColor(Color3B(0, 0, 0));
        lock->addChild(label, 0);
    }
    else
    {
        permissions.push_back(Value("YES"));
        if (slot0)
            slot0->addChild(
                labelWithSizeAndColorAt(nsformat("Level: %d", requirement2), 7.0f, Color3B(0, 0, 0), Vec2(3.0f, 0.0f)));
    }
    icon->setOpacity(80);
}

// PORT: -[SkillTree activeSkillSlotPressed:]  @ 0x0014f560
void SkillTree::activeSkillSlotPressed(ax::Object* pressed0)
{
    auto* slot         = dynamic_cast<Node*>(pressed0);
    const unsigned tag = static_cast<unsigned>(slot ? slot->getTag() : 0);
    if (_loadedActiveSkills.size() <= tag)
        return;
    const std::string skill = at(_loadedActiveSkills, tag).asString();
    if (at(_activeSkillPermissions, tag).asString() != "YES")
    {
        loadDescriptionWithText("Information not available.");
        return;
    }
    // A monster keeps between one and four active skills.
    const ValueVector& active = asList(at(*_data, "Skills"));
    if (!objc::containsObject(active, Value(skill)))
    {
        if (active.size() < 4)
            activateSkillAtSlotIndex(static_cast<int>(tag));
    }
    else if (active.size() > 1)
    {
        deactivateSkillAtSlotIndex(static_cast<int>(tag));
    }
    loadDescriptionWithText(at(asMap(at(GameData::sharedData()->skillsData(), skill)), "Description").asString());
}

// PORT: -[SkillTree passiveSkillSlotPressed:]  @ 0x0014f708
void SkillTree::passiveSkillSlotPressed(ax::Object* pressed0)
{
    auto* slot         = dynamic_cast<Node*>(pressed0);
    const unsigned tag = static_cast<unsigned>(slot ? slot->getTag() : 0);
    if (_loadedPassiveSkills.size() <= tag)
        return;
    const std::string skill = at(_loadedPassiveSkills, tag).asString();
    std::string text;
    if (at(_passiveSkillPermissions, tag).asString() != "YES")
    {
        text = "Information not available.";
    }
    else
    {
        // Only one passive skill can be active: choosing another one switches the others off.
        if (objc::str(at(*_data, "PassiveSkill")) != skill)
        {
            for (size_t i = 0; i < _loadedPassiveSkills.size(); ++i)
                deactivatePassiveSkillAtSlotIndex(static_cast<int>(i));
            activatePassiveSkillAtSlotIndex(static_cast<int>(tag));
        }
        else
        {
            deactivatePassiveSkillAtSlotIndex(static_cast<int>(tag));
        }
        text = at(asMap(at(GameData::sharedData()->passiveSkillsData(), skill)), "Description").asString();
    }
    loadDescriptionWithText(text);
}

// PORT: -[SkillTree activateSkillAtSlotIndex:]  @ 0x0014f8c8
void SkillTree::activateSkillAtSlotIndex(int index0)
{
    Node* slot              = _activeSkillsMenu->getChildByTag(index0);
    const std::string skill = at(_loadedActiveSkills, static_cast<size_t>(index0)).asString();
    if (slot)
        if (auto* icon = slot->getChildByTag(10))
            icon->setOpacity(255);
    ValueVector active = asList(at(*_data, "Skills"));
    if (!objc::containsObject(active, Value(skill)))
        active.push_back(Value(skill));
    (*_data)["Skills"] = Value(active);
}

// PORT: -[SkillTree activatePassiveSkillAtSlotIndex:]  @ 0x0014f9dc
void SkillTree::activatePassiveSkillAtSlotIndex(int index0)
{
    Node* slot              = _passiveSkillsMenu->getChildByTag(index0);
    const std::string skill = at(_loadedPassiveSkills, static_cast<size_t>(index0)).asString();
    if (slot)
        if (auto* icon = slot->getChildByTag(10))
            icon->setOpacity(255);
    if (objc::str(at(*_data, "PassiveSkill")) != skill)
        (*_data)["PassiveSkill"] = Value(skill);
}

// PORT: -[SkillTree deactivateSkillAtSlotIndex:]  @ 0x0014fabc
void SkillTree::deactivateSkillAtSlotIndex(int index0)
{
    Node* slot              = _activeSkillsMenu->getChildByTag(index0);
    const std::string skill = at(_loadedActiveSkills, static_cast<size_t>(index0)).asString();
    if (slot)
        if (auto* icon = slot->getChildByTag(10))
            icon->setOpacity(0x50);
    ValueVector active = asList(at(*_data, "Skills"));
    if (objc::containsObject(active, Value(skill)))
        objc::removeObject(active, Value(skill));
    (*_data)["Skills"] = Value(active);
}

// PORT: -[SkillTree deactivatePassiveSkillAtSlotIndex:]  @ 0x0014fbd0
void SkillTree::deactivatePassiveSkillAtSlotIndex(int index0)
{
    Node* slot              = _passiveSkillsMenu->getChildByTag(index0);
    const std::string skill = at(_loadedPassiveSkills, static_cast<size_t>(index0)).asString();
    if (slot)
        if (auto* icon = slot->getChildByTag(10))
            icon->setOpacity(0x50);
    if (objc::str(at(*_data, "PassiveSkill")) == skill)
        (*_data)["PassiveSkill"] = Value("");
}

// PORT: +[SkillTree scene]  @ 0x0014dd4c
ax::Scene* SkillTree::scene()
{
    auto* scene = Scene::create();
    scene->addChild(mm::create<SkillTree>());
    return scene;
}

}  // namespace mm
