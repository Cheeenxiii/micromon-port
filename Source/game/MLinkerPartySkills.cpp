#include "game/MLinkerPartySkills.h"

#include "core/Audio.h"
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

const ValueMap& monsterInfo(const ValueMap& data)
{
    return asMap(at(GameData::sharedData()->mobimon(), at(data, "Name").asString()));
}

void setAlphaFormat(bool lowQuality, backend::PixelFormat format)
{
    if (lowQuality)
        Texture2D::setDefaultAlphaPixelFormat(format);
}
}  // namespace

// PORT: -[MLinkerPartySkills initWithData:]  @ 0x0018a260
bool MLinkerPartySkills::initWithData(ax::ValueMap& data0)
{
    if (!ax::Layer::init())
        return false;
    _data = &data0;
    _descriptionLabels.clear();
    _loadedActiveSkills.clear();
    _loadedPassiveSkills.clear();
    _activeSkillPermissions.clear();
    _passiveSkillPermissions.clear();
    _activeIndex  = -1;
    _passiveIndex = -1;
    _usingIPad    = GameData::sharedData()->ipad();
    loadLeftPanel();
    loadDialog();
    loadSystemLabels();
    loadDescriptionWithText("Tap a skill to see description.");
    loadActiveSkillsMenu();
    loadPassiveSkillsMenu();
    return true;
}

// PORT: -[MLinkerPartySkills onEnter]  @ 0x0018a458
void MLinkerPartySkills::onEnter()
{
    ax::Layer::onEnter();
    auto* party = getParent();
    if (auto* linker = party ? dynamic_cast<MLinker*>(party->getParent()) : nullptr)
        linker->setComment("");
}

// PORT: -[MLinkerPartySkills loadLeftPanel]  @ 0x0018a4c0
void MLinkerPartySkills::loadLeftPanel()
{
    auto* gd      = GameData::sharedData();
    const float s = _usingIPad ? 2.0f : 1.0f;

    setAlphaFormat(gd->lowQualityMode(), backend::PixelFormat::RGBA8);
    _panel = Sprite::create("MLinkerPartySkillsLeftPanel.png");
    setAlphaFormat(gd->lowQualityMode(), backend::PixelFormat::RGB5A1);
    _panel->setAnchorPoint(Vec2::ZERO);
    _panel->setPosition(_usingIPad ? Vec2(18.0f, 125.0f) : Vec2(6.0f, 32.0f));
    addChild(_panel, 0);

    auto* monster = new PROBattleMonster();
    if (monster->initWithDataAndDirection(*_data, "Front"))
    {
        // The sprite outlives the monster that created it.
        Sprite* sprite = monster->sprite();
        AX_SAFE_RETAIN(sprite);
        sprite->setAnchorPoint(Vec2(0.5f, 0.0f));
        if (gd->ultraLowQualityMode())
        {
            // Without animation frames the still sprite breathes by stretching.
            sprite->stopAllActions();
            sprite->setScale(0.4f);
            sprite->runAction(RepeatForever::create(
                Sequence::create(ScaleTo::create(0.5f, 0.4f, 0.42f), ScaleTo::create(0.8f, 0.4f, 0.4f), nullptr)));
        }
        const Value& phone = at(monster->getCoreData(), "PhonePosition");
        if (phone.getType() != Value::Type::NONE)
        {
            const std::vector<std::string> parts = split(phone.asString(), ",");
            const float x                        = objc::floatValue(parts.size() > 0 ? parts[0] : std::string());
            const float y                        = objc::floatValue(parts.size() > 1 ? parts[1] : std::string());
            sprite->setPosition(Vec2(static_cast<float>(static_cast<double>(x) * 0.9 * s + 0.0),
                                     static_cast<float>(20.0 * s + static_cast<double>(y) * 0.62 * s)));
        }
        monster->release();
        sprite->setScale(0.4f);
        _panel->addChild(sprite, 0);
        sprite->release();
    }
    else
    {
        delete monster;
    }

    auto* nickname = Label::createWithBMFont("KarnivoreBlack22.fnt", lowercase(at(*_data, "Nickname").asString()));
    nickname->setAnchorPoint(Vec2::ZERO);
    nickname->setPosition(Vec2(4.0f * s, 232.0f * s));
    _panel->addChild(nickname, 0);
    setPaddingForLabelTo(nickname, _usingIPad ? 14.0f : 7.0f);

    auto* level = Label::createWithBMFont("Akashi24.fnt", nsformat("%d", objc::intValue(at(stats(*_data), "LEVEL"))));
    level->setAnchorPoint(Vec2::ZERO);
    level->setPosition(Vec2(108.0f * s, 230.0f * s));
    _panel->addChild(level, 0);
    setPaddingForLabelTo(level, _usingIPad ? 14.0f : 7.0f);
}

// PORT: -[MLinkerPartySkills setPaddingForLabel:to:]  @ 0x0018aaa8
void MLinkerPartySkills::setPaddingForLabelTo(ax::Label* label0, float to1)
{
    // The original walks the label's character sprites (its children) and puts each one `to` points
    // right of the previous one, keeping its y: the text gets a fixed advance per character. Axmol
    // exposes the character sprites through getLetter().
    const int count = label0->getStringLength();
    if (count < 2)
        return;
    Sprite* first = label0->getLetter(0);
    float prevX   = first ? first->getPositionX() : 0.0f;
    for (int i = 1; i < count; ++i)
    {
        const float x = prevX + to1;
        if (Sprite* cur = label0->getLetter(i))
            cur->setPosition(Vec2(x, cur->getPositionY()));
        prevX = x;
    }
}

// PORT: -[MLinkerPartySkills loadDialog]  @ 0x0018abc8
void MLinkerPartySkills::loadDialog()
{
    auto* gd = GameData::sharedData();
    setAlphaFormat(gd->lowQualityMode(), backend::PixelFormat::RGBA4);
    auto* dialog = Sprite::create("MLinkerPartySkillsDialog.png");
    setAlphaFormat(gd->lowQualityMode(), backend::PixelFormat::RGB5A1);
    dialog->setPosition(Vec2(winSize().width * 0.5f + (_usingIPad ? 42.0f : 21.0f),
                             winSize().height * 0.5f - (_usingIPad ? 12.0f : 6.0f)));
    addChild(dialog, 0);
}

// PORT: -[MLinkerPartySkills loadSystemLabels]  @ 0x0018ad88
void MLinkerPartySkills::loadSystemLabels()
{
    auto* gd      = GameData::sharedData();
    const float s = _usingIPad ? 2.0f : 1.0f;

    auto* fight = Sprite::create("MLinkerPartySkillsFightBox.png");
    auto* faint = Sprite::create("MLinkerPartySkillsFaintBox.png");
    auto* stage = Sprite::create("MLinkerPartySkillsStageBox.png");
    stage->setAnchorPoint(Vec2::ZERO);
    faint->setAnchorPoint(Vec2::ZERO);
    fight->setAnchorPoint(Vec2::ZERO);
    fight->setPosition(Vec2(10.0f, s));
    float stageX;
    if (!_usingIPad)
    {
        faint->setPosition(Vec2(gd->iphone5() ? 190.0f : 150.0f, s));
        stageX = gd->iphone5() ? 360.0f : 290.0f;
    }
    else
    {
        faint->setPosition(Vec2(340.0f, s));
        stageX = 660.0f;
    }
    stage->setPosition(Vec2(stageX, s));
    addChild(fight);
    addChild(faint);
    addChild(stage);

    const float padding = _usingIPad ? 16.0f : 8.0f;
    auto addCount       = [&](Sprite* box, const std::string& text, float x) {
        auto* label = Label::createWithBMFont("KarnivoreBlack22.fnt", text);
        label->setAnchorPoint(Vec2::ZERO);
        label->setPosition(Vec2(x * s, s));
        box->addChild(label, 0);
        setPaddingForLabelTo(label, padding);
    };
    addCount(fight, nsformat("%d", objc::intValue(at(*_data, "Battles"))), 98.0f);
    addCount(faint, nsformat("%d", objc::intValue(at(*_data, "Lost"))), 98.0f);
    addCount(stage, nsformat("%d", objc::intValue(at(monsterInfo(*_data), "Stage"))), 65.0f);
}

// PORT: -[MLinkerPartySkills loadDescriptionWithText:]  @ 0x0018b244
void MLinkerPartySkills::loadDescriptionWithText(const std::string& text0)
{
    for (Label* label : _descriptionLabels)
        label->removeFromParentAndCleanup(true);
    _descriptionLabels.clear();

    // The description is wrapped into lines of about 20 characters.
    const std::vector<std::string> words = split(text0, " ");
    std::vector<std::string> lines{""};
    for (const std::string& word : words)
    {
        if (lines.back().size() + word.size() > 0x14)
            lines.push_back("");
        lines.back() = nsformat("%@ %@", lines.back(), word);
    }
    const int s = _usingIPad ? 2 : 1;
    int y       = 0x46;
    for (const std::string& line : lines)
    {
        auto* label = Label::createWithBMFont("KarnivoreBlack22.fnt", lowercase(line));
        label->setAnchorPoint(Vec2::ZERO);
        label->setPosition(Vec2(static_cast<float>(s * 4), static_cast<float>(s * y)));
        _panel->addChild(label, 0);
        setPaddingForLabelTo(label, _usingIPad ? 16.0f : 8.0f);
        _descriptionLabels.pushBack(label);
        label->setScale(0.75f);
        y -= 12;
    }
}

// PORT: -[MLinkerPartySkills loadActiveSkillsMenu]  @ 0x0018b618
void MLinkerPartySkills::loadActiveSkillsMenu()
{
    auto* gd = GameData::sharedData();
    setAlphaFormat(gd->lowQualityMode(), backend::PixelFormat::RGBA4);
    _activeSkillsMenu = Menu::create();
    _activeSkillsMenu->setPosition(Vec2::ZERO);
    addChild(_activeSkillsMenu, 10);

    // Twelve slots in four rows of three, from the top down.
    for (int row = 0; row < 4; ++row)
    {
        for (int col = 0; col < 3; ++col)
        {
            auto* slot      = MenuItemImage::create("MLinkerPartySkillsSlot1.png", "MLinkerPartySkillsSlot2.png",
                                                    [this](ax::Object* sender) { activeSkillSlotPressed(sender); });
            const Size size = slot->getContentSize();
            if (!_usingIPad)
            {
                slot->setPosition(
                    Vec2((gd->iphone5() ? 222.0f : 180.0f) + static_cast<float>(col) * (size.width + 6.0f),
                         240.0f - static_cast<float>(row) * (size.height + 6.0f)));
            }
            else
            {
                slot->setPosition(Vec2(390.0f + static_cast<float>(col) * (size.width + 12.0f),
                                       540.0f - static_cast<float>(row) * (size.height + 12.0f)));
            }
            _activeSkillsMenu->addChild(slot, 0);
            slot->setTag(row * 3 + col);
            auto* empty = Sprite::create("EmptySkill.png");
            empty->setPosition(Vec2(size.width * 0.5f, size.height * 0.5f));
            empty->setTag(0x7b);
            slot->addChild(empty);
        }
    }

    // The skill tree maps the level that unlocks skills to a comma separated list of them.
    const ValueMap& tree = asMap(at(monsterInfo(*_data), "SkillTree"));
    int index            = 0;
    for (int level = 0; level < 100; ++level)
    {
        auto it = tree.find(nsformat("%d", level));
        if (it == tree.end())
            continue;
        for (const std::string& skill : split(objc::str(it->second), ","))
        {
            _loadedActiveSkills.push_back(Value(skill));
            auto* slot = dynamic_cast<MenuItem*>(_activeSkillsMenu->getChildByTag(index));
            populateSkillSlotWithSkillAndLevelRequirementAndActive(slot, skill, level, true);
            if (objc::containsObject(asList(at(*_data, "Skills")), Value(skill)))
                activateSkillAtSlotIndex(index);
            if (slot)
                slot->setTag(index);
            ++index;
        }
    }
    setAlphaFormat(gd->lowQualityMode(), backend::PixelFormat::RGB5A1);
}

// PORT: -[MLinkerPartySkills loadPassiveSkillsMenu]  @ 0x0018bc7c
void MLinkerPartySkills::loadPassiveSkillsMenu()
{
    auto* gd = GameData::sharedData();
    setAlphaFormat(gd->lowQualityMode(), backend::PixelFormat::RGBA4);
    _passiveSkillsMenu = Menu::create();
    _passiveSkillsMenu->setPosition(Vec2::ZERO);
    addChild(_passiveSkillsMenu, 10);

    // Three slots in a column.
    for (int i = 0; i < 3; ++i)
    {
        auto* slot      = MenuItemImage::create("MLinkerPartySkillsSlot1.png", "MLinkerPartySkillsSlot2.png",
                                                [this](ax::Object* sender) { passiveSkillSlotPressed(sender); });
        const Size size = slot->getContentSize();
        if (!_usingIPad)
            slot->setPosition(
                Vec2(gd->iphone5() ? 390.0f : 350.0f, 240.0f - static_cast<float>(i) * (size.height + 6.0f)));
        else
            slot->setPosition(Vec2(730.0f, 540.0f - static_cast<float>(i) * (size.height + 12.0f)));
        _passiveSkillsMenu->addChild(slot, 0);
        slot->setTag(i);
        auto* empty = Sprite::create("EmptySkill.png");
        empty->setPosition(Vec2(size.width * 0.5f, size.height * 0.5f));
        empty->setTag(0x7b);
        slot->addChild(empty);
    }

    const ValueMap& tree = asMap(at(monsterInfo(*_data), "PassiveSkillTree"));
    int index            = 0;
    for (int level = 0; level < 100; ++level)
    {
        auto it = tree.find(nsformat("%d", level));
        if (it == tree.end())
            continue;
        for (const std::string& skill : split(objc::str(it->second), ","))
        {
            _loadedPassiveSkills.push_back(Value(skill));
            auto* slot = dynamic_cast<MenuItem*>(_passiveSkillsMenu->getChildByTag(index));
            populateSkillSlotWithSkillAndLevelRequirementAndActive(slot, skill, level, false);
            if (objc::str(at(*_data, "PassiveSkill")) == skill)
                activatePassiveSkillAtSlotIndex(index);
            if (slot)
                slot->setTag(index);
            ++index;
        }
    }
    setAlphaFormat(gd->lowQualityMode(), backend::PixelFormat::RGB5A1);
}

// PORT: -[MLinkerPartySkills label:withSize:andColor:at:]  @ 0x0018c298
ax::Label* MLinkerPartySkills::labelWithSizeAndColorAt(const std::string& label0,
                                                       float size1,
                                                       const ax::Color3B& color2,
                                                       const ax::Vec2& at3)
{
    // The original uses a CCLabelTTF in Arial; nothing in the game calls this method.
    auto* label = Label::createWithSystemFont(label0, "Arial", size1);
    label->setAnchorPoint(Vec2::ZERO);
    label->setPosition(at3);
    label->setColor(color2);
    return label;
}

// PORT: -[MLinkerPartySkills populateSkillSlot:withSkill:andLevelRequirement:andActive:]  @ 0x0018c314
void MLinkerPartySkills::populateSkillSlotWithSkillAndLevelRequirementAndActive(ax::MenuItem* slot0,
                                                                                const std::string& skill1,
                                                                                int requirement2,
                                                                                bool active3)
{
    auto* gd = GameData::sharedData();
    if (slot0)
        slot0->removeChildByTag(0x7b, true);
    const ValueMap& skills = active3 ? gd->skillsData() : gd->passiveSkillsData();
    auto* icon             = Sprite::create(at(asMap(at(skills, skill1)), "Icon").asString());
    const Size size        = slot0 ? slot0->getContentSize() : Size::ZERO;
    icon->setPosition(Vec2(size.width * 0.5f, size.height * 0.5f));
    if (slot0)
        slot0->addChild(icon, 0);
    icon->setScale(1.0f);
    icon->setTag(10);

    ValueVector& permissions = active3 ? _activeSkillPermissions : _passiveSkillPermissions;
    if (objc::intValue(at(stats(*_data), "LEVEL")) < requirement2)
    {
        // Skills above the monster's level are locked and show their level requirement.
        permissions.push_back(Value("NO"));
        auto* lock = Sprite::create("SkillTreeLock.png");
        lock->setPosition(Vec2(size.width * 0.5f, size.height * 0.5f));
        if (slot0)
            slot0->addChild(lock, 10);
        lock->setOpacity(220);
        auto* label   = Label::createWithBMFont("Akashi24.fnt", nsformat("%d", requirement2));
        const float s = _usingIPad ? 2.0f : 1.0f;
        label->setPosition(Vec2(18.0f * s, 14.0f * s));
        lock->addChild(label, 0);
        setPaddingForLabelTo(label, _usingIPad ? 14.0f : 7.0f);
    }
    else
    {
        permissions.push_back(Value("YES"));
    }
    icon->setOpacity(80);
}

void MLinkerPartySkills::moveHandCursorTo(ax::Node* slot)
{
    if (!_handCursor)
    {
        _handCursor = Sprite::create("HandCursor.png");
        _handCursor->setAnchorPoint(Vec2(1.0f, 0.5f));
        addChild(_handCursor, 100);
    }
    _handCursor->stopAllActions();
    const float s = _usingIPad ? 2.0f : 1.0f;
    _handCursor->runAction(RepeatForever::create(Sequence::create(
        MoveBy::create(0.4f, Vec2(7.0f * s, 0.0f)), MoveBy::create(0.4f, Vec2(-7.0f * s, 0.0f)), nullptr)));
    const Vec2 pos = slot ? slot->getPosition() : Vec2::ZERO;
    _handCursor->setPosition(Vec2(pos.x - 20.0f * s, pos.y));
}

// PORT: -[MLinkerPartySkills activeSkillSlotPressed:]  @ 0x0018c6c0
void MLinkerPartySkills::activeSkillSlotPressed(ax::Object* pressed0)
{
    auto* slot = dynamic_cast<Node*>(pressed0);
    Audio::shared().playEffect("UI Cursor.wav");
    // The tag is compared as an unsigned number, so an unfilled slot is out of range.
    const unsigned tag = static_cast<unsigned>(slot ? slot->getTag() : 0);
    if (_loadedActiveSkills.size() <= tag)
        return;
    moveHandCursorTo(slot);

    const std::string skill = at(_loadedActiveSkills, tag).asString();
    if (at(_activeSkillPermissions, tag).asString() != "YES")
    {
        loadDescriptionWithText("Information not available.");
        Audio::shared().playEffect("UI Error.wav");
    }
    else
    {
        // Tapping the selected skill again switches it on or off; a monster keeps between one and
        // four active skills.
        if (static_cast<unsigned>(_activeIndex) == tag)
        {
            const ValueVector& active = asList(at(*_data, "Skills"));
            const bool isActive       = objc::containsObject(active, Value(skill));
            if (!isActive)
            {
                if (active.size() < 4)
                    activateSkillAtSlotIndex(static_cast<int>(tag));
            }
            else if (active.size() > 1)
            {
                deactivateSkillAtSlotIndex(static_cast<int>(tag));
            }
        }
        loadDescriptionWithText(at(asMap(at(GameData::sharedData()->skillsData(), skill)), "Description").asString());
    }
    _activeIndex = slot ? slot->getTag() : 0;
}

// PORT: -[MLinkerPartySkills passiveSkillSlotPressed:]  @ 0x0018cb1c
void MLinkerPartySkills::passiveSkillSlotPressed(ax::Object* pressed0)
{
    auto* slot = dynamic_cast<Node*>(pressed0);
    Audio::shared().playEffect("UI Cursor.wav");
    const unsigned tag = static_cast<unsigned>(slot ? slot->getTag() : 0);
    if (tag >= _loadedPassiveSkills.size())
        return;
    moveHandCursorTo(slot);

    const std::string skill = at(_loadedPassiveSkills, tag).asString();
    std::string text;
    if (at(_passiveSkillPermissions, tag).asString() != "YES")
    {
        text = "Information not available.";
    }
    else
    {
        // Only one passive skill can be active: choosing another one switches the others off.
        if (static_cast<unsigned>(_passiveIndex) == tag)
        {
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
        }
        text = at(asMap(at(GameData::sharedData()->passiveSkillsData(), skill)), "Description").asString();
    }
    loadDescriptionWithText(text);
    _passiveIndex = slot->getTag();
}

// PORT: -[MLinkerPartySkills activateSkillAtSlotIndex:]  @ 0x0018cf50
void MLinkerPartySkills::activateSkillAtSlotIndex(int index0)
{
    if (auto* slot = dynamic_cast<MenuItemImage*>(_activeSkillsMenu->getChildByTag(index0)))
    {
        slot->setNormalImage(Sprite::create("MLinkerPartySkillsActiveCase.png"));
        if (auto* icon = slot->getChildByTag(10))
            icon->setOpacity(255);
    }
    const std::string skill = at(_loadedActiveSkills, static_cast<size_t>(index0)).asString();
    ValueVector active      = asList(at(*_data, "Skills"));
    if (!objc::containsObject(active, Value(skill)))
        active.push_back(Value(skill));
    (*_data)["Skills"] = Value(active);
}

// PORT: -[MLinkerPartySkills activatePassiveSkillAtSlotIndex:]  @ 0x0018d0a0
void MLinkerPartySkills::activatePassiveSkillAtSlotIndex(int index0)
{
    if (auto* slot = dynamic_cast<MenuItemImage*>(_passiveSkillsMenu->getChildByTag(index0)))
    {
        slot->setNormalImage(Sprite::create("MLinkerPartySkillsActiveCase.png"));
        if (auto* icon = slot->getChildByTag(10))
            icon->setOpacity(255);
    }
    const std::string skill = at(_loadedPassiveSkills, static_cast<size_t>(index0)).asString();
    if (objc::str(at(*_data, "PassiveSkill")) != skill)
        (*_data)["PassiveSkill"] = Value(skill);
}

// PORT: -[MLinkerPartySkills deactivateSkillAtSlotIndex:]  @ 0x0018d1bc
void MLinkerPartySkills::deactivateSkillAtSlotIndex(int index0)
{
    if (auto* slot = dynamic_cast<MenuItemImage*>(_activeSkillsMenu->getChildByTag(index0)))
    {
        slot->setNormalImage(Sprite::create("MLinkerPartySkillsSlot1.png"));
        if (auto* icon = slot->getChildByTag(10))
            icon->setOpacity(0x50);
    }
    const std::string skill = at(_loadedActiveSkills, static_cast<size_t>(index0)).asString();
    ValueVector active      = asList(at(*_data, "Skills"));
    if (objc::containsObject(active, Value(skill)))
        objc::removeObject(active, Value(skill));
    (*_data)["Skills"] = Value(active);
}

// PORT: -[MLinkerPartySkills deactivatePassiveSkillAtSlotIndex:]  @ 0x0018d30c
void MLinkerPartySkills::deactivatePassiveSkillAtSlotIndex(int index0)
{
    if (auto* slot = dynamic_cast<MenuItemImage*>(_passiveSkillsMenu->getChildByTag(index0)))
    {
        slot->setNormalImage(Sprite::create("MLinkerPartySkillsSlot1.png"));
        if (auto* icon = slot->getChildByTag(10))
            icon->setOpacity(0x50);
    }
    const std::string skill = at(_loadedPassiveSkills, static_cast<size_t>(index0)).asString();
    if (objc::str(at(*_data, "PassiveSkill")) == skill)
        (*_data)["PassiveSkill"] = Value("");
}

}  // namespace mm
