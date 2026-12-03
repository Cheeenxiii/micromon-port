#include "game/PROBattlePartySelector.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
namespace
{
// Slots whose monster can't be picked in the current mode carry this tag.
constexpr int kDisabledSlotTag      = -100;
constexpr int kConfirmationShadeTag = 0x1c8;

// [CCTexture2D setDefaultAlphaPixelFormat:n] with the cocos2d 1.x enum (1 = RGBA8888, 6 = RGBA4444, 7 = RGB5A1).
void setAlphaFormat(int n)
{
    if (n == 1)
        ax::Texture2D::setDefaultAlphaPixelFormat(ax::backend::PixelFormat::RGBA8);
    else if (n == 6)
        ax::Texture2D::setDefaultAlphaPixelFormat(ax::backend::PixelFormat::RGBA4);
    else if (n == 7)
        ax::Texture2D::setDefaultAlphaPixelFormat(ax::backend::PixelFormat::RGB5A1);
}

// The HP bar turns yellow below 60% and red below 30%.
ax::Color3B hpBarColor(int hp, int maxHp)
{
    const double percent = static_cast<double>(hp) * (100.0 / static_cast<double>(maxHp));
    if (percent < 30.0)
        return Color3B(255, 0, 0);
    if (percent < 60.0)
        return Color3B(255, 255, 0);
    return Color3B(0, 255, 0);
}

int statInt(const ValueMap& monster, const char* key)
{
    return objc::intValue(at(asMap(at(monster, "Stats")), key));
}

// One white speck of the sparkle burst used when an item or revival takes effect: it floats up while fading
// out and removes itself.
void addSparkle(PROBattlePartySelector* selector,
                ax::Node* parent,
                bool ipad,
                const ax::Color3B& color,
                const ax::Vec2& position)
{
    auto* particle = Sprite::create("WhiteParticle.png");
    particle->setPosition(position);
    parent->addChild(particle, 1000);
    particle->setOpacity(static_cast<uint8_t>(static_cast<int>(randomUniform(56)) - 56));
    const float rise = static_cast<float>((ipad ? 2 : 1) * static_cast<int>(randomUniform(60)) + (ipad ? 120 : 60));
    particle->runAction(MoveBy::create(1.5f, Vec2(0.0f, rise)));
    particle->runAction(
        Sequence::create(FadeOut::create(static_cast<float>(static_cast<double>(randomUniform(10)) * 0.05 + 1.0)),
                         CallFuncN::create([selector](ax::Node* n) { selector->killSprite(n); }), nullptr));
    particle->setScale(static_cast<float>(static_cast<double>(randomUniform(6)) * 0.1 + 0.5));
    particle->setColor(color);
}
}  // namespace

// PORT: -[PROBattlePartySelector initWithMode:]  @ 0x0011a228
bool PROBattlePartySelector::initWithMode(const std::string& mode0)
{
    if (!ax::Layer::init())
        return false;

    // [self setIsTouchEnabled:YES]: a tap dismisses the message box.
    auto* touches           = EventListenerTouchAllAtOnce::create();
    touches->onTouchesEnded = [this](const std::vector<ax::Touch*>& t, ax::Event* e) { ccTouchesEndedWithEvent(t, e); };
    getEventDispatcher()->addEventListenerWithSceneGraphPriority(touches, this);

    _mode       = mode0;
    _usingIPad  = GameData::sharedData()->ipad();
    _loadedOnce = false;
    return true;
}

// PORT: -[PROBattlePartySelector onEnter]  @ 0x0011a2dc
void PROBattlePartySelector::onEnter()
{
    ax::Layer::onEnter();
    if (!_loadedOnce)
    {
        GameData::sharedData()->setMenuToEnabledValue(battleMenu()->getPrimaryMenu(), true);
        loadBackground();
        loadMonsters();
        loadMenu();
        _loadedOnce = true;
    }
}

// PORT: -[PROBattlePartySelector loadBackground]  @ 0x0011a3b8
void PROBattlePartySelector::loadBackground()
{
    const bool lowQuality = GameData::sharedData()->lowQualityMode();
    if (lowQuality)
        setAlphaFormat(6);
    _background = Sprite::create("PROBattlePartySelectorBG.png");
    if (lowQuality)
        setAlphaFormat(7);
    const float scale = _usingIPad ? 2.0f : 1.0f;
    _background->setPosition(Vec2(winSize().width - scale * 134.0f, scale * 194.0f));
    addChild(_background, 0);
}

// PORT: -[PROBattlePartySelector loadMonsters]  @ 0x0011a538
void PROBattlePartySelector::loadMonsters()
{
    // The scene's own party list: HP, stamina and status changes made in battle show up here directly.
    _monsters = &battleScene()->getLocalPlayerPartyData();
}

// PORT: -[PROBattlePartySelector refreshBars]  @ 0x0011a588
void PROBattlePartySelector::refreshBars()
{
    const auto& children = _menu->getChildren();
    for (size_t i = 0; i < _monsters->size() && i < static_cast<size_t>(children.size()); ++i)
    {
        Node* slot              = children.at(i);
        const ValueMap& monster = asMap(at(*_monsters, i));
        const int hp            = statInt(monster, "HP");
        const int maxHp         = statInt(monster, "MAXHP");
        const int ep            = statInt(monster, "EP");
        const int maxEp         = statInt(monster, "MAXEP");

        auto* hpLabel = static_cast<Label*>(slot->getChildByTag(10));
        auto* epLabel = static_cast<Label*>(slot->getChildByTag(0xb));
        hpLabel->setString(nsformat("%d/%d", hp, maxHp));
        epLabel->setString(nsformat("%d/%d", ep, maxEp));
        auto* hpBar = static_cast<PROBar*>(slot->getChildByTag(0xc));
        auto* epBar = static_cast<PROBar*>(slot->getChildByTag(0xd));
        hpBar->setCurrentTarget(static_cast<float>(hp));
        epBar->setCurrentTarget(static_cast<float>(ep));
        hpBar->bar()->setColor(hpBarColor(hp, maxHp));

        // Fainted monsters are dimmed.
        const uint8_t opacity = hp < 1 ? 0x78 : 0xff;
        slot->setOpacity(opacity);
        hpLabel->setOpacity(opacity);
        epLabel->setOpacity(opacity);
        hpBar->bar()->setOpacity(opacity);
        epBar->bar()->setOpacity(opacity);
        for (int tag : {0xe, 0xf, 0x10, 0x12, 0x11})
        {
            if (Node* child = slot->getChildByTag(tag))
                child->setOpacity(opacity);
        }
    }
}

// PORT: -[PROBattlePartySelector killSprite:]  @ 0x0011a960
void PROBattlePartySelector::killSprite(ax::Node* sprite0)
{
    sprite0->removeFromParentAndCleanup(true);
}

// PORT: -[PROBattlePartySelector showHandCursorOnAllSlots]  @ 0x0011a974
void PROBattlePartySelector::showHandCursorOnAllSlots()
{
    for (Node* slot : _menu->getChildren())
    {
        auto* cursor = Sprite::create("HandCursor.png");
        cursor->setAnchorPoint(Vec2(1.0f, 0.0f));
        slot->addChild(cursor, 1000);
        cursor->setPosition(
            Vec2(_usingIPad ? 8.0f : 4.0f, slot->getContentSize().height - (_usingIPad ? 40.0f : 20.0f)));
        // The cursor flickers between two opacities.
        cursor->runAction(
            RepeatForever::create(Sequence::create(FadeTo::create(0.01f, 100), DelayTime::create(0.02f),
                                                   FadeTo::create(0.01f, 190), DelayTime::create(0.02f), nullptr)));
    }
}

// PORT: -[PROBattlePartySelector destroy]  @ 0x0011ac24
void PROBattlePartySelector::destroy()
{
    if (!_menu)
        return;
    _menu->removeFromParentAndCleanup(true);
    _menu = nullptr;
}

// PORT: -[PROBattlePartySelector loadMenu]  @ 0x0011ac58
void PROBattlePartySelector::loadMenu()
{
    if (_menu)
    {
        _menu->removeFromParentAndCleanup(true);
        _menu = nullptr;
    }
    _menu = Menu::create();
    _menu->setPosition(Vec2::ZERO);

    // Two columns, three rows; positions are whole points.
    const Size backgroundSize = _background->getContentSize();
    for (int row = 0; row < 3; ++row)
    {
        for (int column = 0; column < 2; ++column)
        {
            const size_t index = static_cast<size_t>(row * 2 + column);
            if (_monsters->size() <= index)
            {
                _background->addChild(_menu, 0);
                refreshBars();
                return;
            }
            auto* slot = slotForMonsterData(asMap(at(*_monsters, index)));

            const Size slotSize = slot->getContentSize();
            const int left      = static_cast<int>(backgroundSize.width * 0.5f - slotSize.width * 0.5f);
            const int top       = static_cast<int>(backgroundSize.height * 0.5f + slotSize.height);
            const int x = static_cast<int>(static_cast<float>(left) + static_cast<float>(column) * slotSize.width);
            const int y = static_cast<int>(static_cast<float>(top) - static_cast<float>(row) * slotSize.height);
            slot->setPosition(Vec2(static_cast<float>(x), static_cast<float>(y)));
            _menu->addChild(slot);
            if (slot->getTag() != kDisabledSlotTag)
                slot->setTag(static_cast<int>(index));
        }
    }
    _background->addChild(_menu, 0);
    refreshBars();
}

// PORT: -[PROBattlePartySelector slotForMonsterData:]  @ 0x0011af70
ax::MenuItemImage* PROBattlePartySelector::slotForMonsterData(const ax::ValueMap& data0)
{
    const int hp      = statInt(data0, "HP");
    const int maxHp   = statInt(data0, "MAXHP");
    const int ep      = statInt(data0, "EP");
    const int maxEp   = statInt(data0, "MAXEP");
    const int exp     = statInt(data0, "EXP");
    const int nextExp = statInt(data0, "NEXTEXP");
    const float s     = _usingIPad ? 2.0f : 1.0f;

    const bool lowQuality = GameData::sharedData()->lowQualityMode();
    if (lowQuality)
        setAlphaFormat(1);
    auto* slot = MenuItemImage::create("PROBattlePartySelectorSlot1.png", "PROBattlePartySelectorSlot2.png",
                                       [this](ax::Object* sender) { monsterSlotPressed(sender); });
    if (lowQuality)
        setAlphaFormat(7);
    slot->setPosition(Vec2::ZERO);

    auto* nickname = Label::createWithBMFont("KarnivoreBlack22.fnt", objc::str(at(data0, "Nickname")));
    nickname->setScale(0.7f);
    nickname->setAnchorPoint(Vec2(0.0f, 0.5f));
    nickname->setPosition(Vec2(_usingIPad ? 8.0f : 4.0f, slot->getContentSize().height - (_usingIPad ? 16.0f : 8.0f)));
    slot->addChild(nickname, 0);
    nickname->setTag(0xf);

    auto* elementBox = Sprite::create("PROBattlePartySelectorSlotElementBox.png");
    elementBox->setPosition(Vec2(37.0f * s, 15.0f * s));
    slot->addChild(elementBox, 1000);

    auto* level = Label::createWithBMFont("Karnivore24.fnt", nsformat("%d", statInt(data0, "LEVEL")));
    level->setScale(0.75f);
    level->setAnchorPoint(Vec2(0.0f, 0.0f));
    level->setPosition(Vec2(102.0f * s, 49.0f * s));
    slot->addChild(level, 0);
    level->setTag(0x10);

    auto* hpBar      = mm::create<PROBar>([&](PROBar* o) {
        return o->initWithFileAndMaxAndCurrent("PROBattlePartySelectorSlotHPBar.png", static_cast<float>(maxHp),
                                                    static_cast<float>(hp));
    });
    auto* staminaBar = mm::create<PROBar>([&](PROBar* o) {
        return o->initWithFileAndMaxAndCurrent("PROBattlePartySelectorSlotStaminaBar.png", static_cast<float>(maxEp),
                                               static_cast<float>(ep));
    });
    auto* expBar     = mm::create<PROBar>([&](PROBar* o) {
        return o->initWithFileAndMaxAndCurrent("PROBattlePartySelectorSlotExpBar.png", static_cast<float>(nextExp),
                                                   static_cast<float>(exp));
    });
    hpBar->setPosition(Vec2(66.0f * s, 38.0f * s));
    staminaBar->setPosition(Vec2(66.0f * s, 20.0f * s));
    expBar->setPosition(Vec2(49.0f * s, 7.0f * s));
    slot->addChild(hpBar, 0);
    slot->addChild(staminaBar, 0);
    slot->addChild(expBar, 0);
    hpBar->setTag(0xc);
    staminaBar->setTag(0xd);
    hpBar->bar()->setColor(hpBarColor(hp, maxHp));

    auto* hpLabel = Label::createWithBMFont("Karnivore24.fnt", nsformat("%d/%d", hp, maxHp));
    auto* epLabel = Label::createWithBMFont("Karnivore24.fnt", nsformat("%d/%d", ep, maxEp));
    epLabel->setScale(0.65f);
    hpLabel->setScale(0.65f);
    hpLabel->setAnchorPoint(Vec2(0.0f, 0.0f));
    epLabel->setAnchorPoint(Vec2(0.0f, 0.0f));
    hpLabel->setPosition(Vec2(73.0f * s, hpBar->getPosition().y + s));
    epLabel->setPosition(Vec2(73.0f * s, staminaBar->getPosition().y + s));
    slot->addChild(hpLabel, 1);
    slot->addChild(epLabel, 1);
    hpLabel->setTag(10);
    epLabel->setTag(0xb);

    // Slots the current mode can't use are tagged so that pressing them is refused: fainted monsters can only be
    // revived, and living ones can't.
    const bool reviving = _mode == "Revive";
    if ((hp < 1) != reviving)
        slot->setTag(kDisabledSlotTag);

    auto* hpOverlay      = Sprite::create("PROBattlePartySelectorSlotHPBarOverlay.png");
    auto* staminaOverlay = Sprite::create("PROBattlePartySelectorSlotHPBarOverlay.png");
    auto* expOverlay     = Sprite::create("PROBattlePartySelectorSlotExperienceBarOverlay.png");
    expOverlay->setAnchorPoint(Vec2(0.0f, 0.0f));
    staminaOverlay->setAnchorPoint(Vec2(0.0f, 0.0f));
    hpOverlay->setAnchorPoint(Vec2(0.0f, 0.0f));
    hpOverlay->setPosition(Vec2(hpBar->getPosition().x - s, hpBar->getPosition().y - 2.0f * s));
    staminaOverlay->setPosition(Vec2(staminaBar->getPosition().x - s, staminaBar->getPosition().y - 2.0f * s));
    expOverlay->setPosition(Vec2(expBar->getPosition().x - s, expBar->getPosition().y - 4.0f * s));
    slot->addChild(hpOverlay, 1000);
    slot->addChild(staminaOverlay, 1000);
    slot->addChild(expOverlay, 1000);

    const std::string name = objc::str(at(data0, "Name"));
    auto* portrait         = Sprite::create(nsformat("%@_ATB.png", name));
    portrait->setPosition(Vec2(25.0f * s, 27.0f * s));
    portrait->setScale(0.95f);
    slot->addChild(portrait, 100);
    portrait->setTag(0xe);

    const ValueMap& species = asMap(at(GameData::sharedData()->mobimon(), name));
    auto* element           = Sprite::create(nsformat("%@_ElementIcon.png", objc::str(at(species, "Element"))));
    element->setScale(0.3f);
    element->setPosition(Vec2(elementBox->getContentSize().width * 0.5f, elementBox->getContentSize().height * 0.5f));
    elementBox->addChild(element, 10);
    elementBox->setTag(0x12);
    element->setTag(0x11);
    return slot;
}

// PORT: -[PROBattlePartySelector monsterSlotPressed:]  @ 0x0011bcd8
void PROBattlePartySelector::monsterSlotPressed(ax::Object* pressed0)
{
    auto* slot = static_cast<MenuItem*>(pressed0);
    Audio::shared().playEffect("UI Cursor.wav");
    const int tag = slot->getTag();

    if (_mode == "Freedom")
    {
        auto* tutorial = battleScene()->tutorial();
        if (tutorial && tutorial->step() == 0x1b)
            return;
        if (tag == kDisabledSlotTag)
        {
            Audio::shared().playEffect("UI Error.wav");
            return;
        }
        if (battleScene()->getPartyMonsterIndex() == tag)
            return;
        battleMenu()->monsterChosen(tag);
    }
    else if (_mode == "Forced")
    {
        if (tag == kDisabledSlotTag)
            return;
        if (battleScene()->getPartyMonsterIndex() == tag)
        {
            Audio::shared().playEffect("UI Error.wav");
            return;
        }
        battleMenu()->monsterChosen(tag);
    }
    else if (_mode == "Revive")
    {
        if (tag == kDisabledSlotTag)
        {
            // Only a fainted monster can be revived.
            Audio::shared().playEffect("UI Error.wav");
            GameData::sharedData()->setMenuToEnabledValue(battleMenu()->getPrimaryMenu(), false);
            GameData::sharedData()->setMenuToEnabledValue(_menu, false);
            showMessageWithText("This micromon is already alive!!");
            return;
        }
        if (battleScene()->getPartyMonsterIndex() == tag)
        {
            Audio::shared().playEffect("UI Error.wav");
            return;
        }
        const Color3B color = GameData::sharedData()->useColorForItem(_itemName);
        // The sparkles start from the slot's bottom left in the selector's space.
        for (int i = 0; i < 30; ++i)
        {
            const Size backgroundSize = _background->getContentSize();
            const Vec2 base           = _background->getPosition() -
                              Vec2(backgroundSize.width * 0.5f, backgroundSize.height * 0.5f) + slot->getPosition() -
                              Vec2(slot->getContentSize().width * 0.5f, slot->getContentSize().height * 0.5f);
            const float x =
                base.x + static_cast<float>(randomUniform(static_cast<uint32_t>(slot->getContentSize().width)));
            const float y =
                base.y + static_cast<float>(
                             static_cast<int>(randomUniform(static_cast<uint32_t>(slot->getContentSize().height))) -
                             (_usingIPad ? 60 : 30));
            addSparkle(this, this, _usingIPad, color, Vec2(x, y));
        }
        battleMenu()->monsterChosenForRevival(tag);
        battleMenu()->modifyMenuWithEnabledValue(battleMenu()->getPrimaryMenu(), false);
        for (int i = 0; i < 5; ++i)
            Audio::shared().playEffect("Recover2.wav");
    }
    else if (_mode == "CommonItem" && tag != kDisabledSlotTag)
    {
        const ValueVector& party = asList(at(GameData::sharedData()->playerData(), "PlayerMobimon"));
        if (GameData::sharedData()->canItemBeUsedOnMicromonItemName(asMap(at(party, static_cast<size_t>(tag))),
                                                                    _itemName))
        {
            battleMenu()->monsterChosenForItem(tag);
            battleMenu()->modifyMenuWithEnabledValue(battleMenu()->getPrimaryMenu(), false);
            const Color3B color = GameData::sharedData()->useColorForItem(_itemName);
            for (int i = 0; i < 30; ++i)
            {
                const Size size = slot->getContentSize();
                const float x   = static_cast<float>(randomUniform(static_cast<uint32_t>(size.width)));
                const float y = static_cast<float>(static_cast<int>(randomUniform(static_cast<uint32_t>(size.height))) -
                                                   (_usingIPad ? 60 : 30));
                addSparkle(this, slot, _usingIPad, color, Vec2(x, y));
            }
            return;
        }
        Audio::shared().playEffect("UI Error.wav");
        showMessageWithText("This micromon doesn't need this!");
    }
}

// PORT: -[PROBattlePartySelector backButtonPressed]  @ 0x0011ca10
void PROBattlePartySelector::backButtonPressed()
{
    battleScene()->loadCommentaryWithText("It's your turn!");
    Audio::shared().playEffect("UI Back.wav");
    if (_mode == "Revive" || _mode == "CommonItem")
        battleScene()->reviveCancelled();
    battleMenu()->partySelectorBackButtonPressed();
}

// PORT: -[PROBattlePartySelector showMessageWithText:]  @ 0x0011cb10
void PROBattlePartySelector::showMessageWithText(const std::string& text0)
{
    if (_msg)
    {
        _msg->removeFromParentAndCleanup(true);
        _msg = nullptr;
    }
    // The menus stay locked until the player taps the message away.
    GameData::sharedData()->setMenuToEnabledValue(battleMenu()->getPrimaryMenu(), false);
    GameData::sharedData()->setMenuToEnabledValue(_menu, false);

    const bool lowQuality = GameData::sharedData()->lowQualityMode();
    if (lowQuality)
        setAlphaFormat(1);
    _msg = Sprite::create("General_Dialog_Clear.png");
    if (lowQuality)
        setAlphaFormat(7);
    _msg->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
    addChild(_msg, 10000);

    auto* label = Label::createWithBMFont("KarnivoreBlack22.fnt", text0);
    label->setPosition(Vec2(_msg->getContentSize().width * 0.5f - (_usingIPad ? 10.0f : 5.0f),
                            _msg->getContentSize().height * 0.5f + (_usingIPad ? 24.0f : 12.0f)));
    label->setScale(0.65f);
    _msg->addChild(label, 0);
}

// PORT: -[PROBattlePartySelector battleMenu]  @ 0x0011ce48
PROBattleMenu* PROBattlePartySelector::battleMenu()
{
    return dynamic_cast<PROBattleMenu*>(getParent());
}

// PORT: -[PROBattlePartySelector battleScene]  @ 0x0011ce58
PROBattleScene* PROBattlePartySelector::battleScene()
{
    return dynamic_cast<PROBattleScene*>(getParent()->getParent());
}

// PORT: -[PROBattlePartySelector setItemName:]  @ 0x0011ce78
void PROBattlePartySelector::setItemName(const std::string& name0)
{
    _itemName            = name0;
    const ValueMap& item = asMap(at(GameData::sharedData()->itemsData(), _itemName));
    battleScene()->loadCommentaryWithText(objc::str(at(item, "Description")));

    if (_mode != "PartyWideItem")
        return;
    showHandCursorOnAllSlots();
    for (const Value& monster : *_monsters)
    {
        if (GameData::sharedData()->canItemBeUsedOnMicromonItemName(asMap(monster), _itemName))
        {
            showConfirmationWithText({Value("Are you sure you want to use this item?")});
            return;
        }
    }
    showMessageWithText("Your party doesn't need this at all!");
}

// PORT: -[PROBattlePartySelector showConfirmationWithText:]  @ 0x0011d08c
void PROBattlePartySelector::showConfirmationWithText(const ax::ValueVector& text0)
{
    battleScene()->changeStaminaOpacityTo(0x32);

    // The rest of the screen is darkened behind the box.
    auto* shade = Sprite::create("BlackScreen.png");
    shade->setAnchorPoint(Vec2::ZERO);
    addChild(shade, 999);
    shade->setOpacity(0xb4);
    shade->setTag(kConfirmationShadeTag);

    if (_confirmation)
    {
        _confirmation->removeFromParentAndCleanup(true);
        _confirmation = nullptr;
    }
    _confirmation = Sprite::create("PROBattleItemConfirmationBox.png");
    _confirmation->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f + (_usingIPad ? 30.0f : 15.0f)));
    addChild(_confirmation, 1000);

    auto* menu = Menu::create();
    auto* yes =
        MenuItemImage::create("PROBattleChipsNotEnoughDiamondsYes1.png", "PROBattleChipsNotEnoughDiamondsYes2.png",
                              [this](ax::Object*) { confirmationYesPressed(); });
    auto* no = MenuItemImage::create("PROBattleChipsNotEnoughDiamondsNo1.png", "PROBattleChipsNotEnoughDiamondsNo2.png",
                                     [this](ax::Object*) { confirmationNoPressed(); });
    menu->addChild(yes, 0);
    menu->addChild(no, 0);
    menu->alignItemsHorizontallyWithPadding(_usingIPad ? 50.0f : 25.0f);
    menu->setPosition(Vec2(_confirmation->getContentSize().width * 0.5f, _usingIPad ? -30.0f : -15.0f));
    _confirmation->addChild(menu, 0);

    for (const Value& line : text0)
    {
        auto* label = Label::createWithBMFont("Karnivore20WhiteOutline.fnt", line.asString());
        label->setPosition(
            Vec2(_confirmation->getContentSize().width * 0.5f, _confirmation->getContentSize().height * 0.5f));
        _confirmation->addChild(label, 0);
    }

    GameData::sharedData()->setMenuToEnabledValue(battleMenu()->getPrimaryMenu(), false);
    GameData::sharedData()->setMenuToEnabledValue(_menu, false);
}

// PORT: -[PROBattlePartySelector confirmationYesPressed]  @ 0x0011d538
void PROBattlePartySelector::confirmationYesPressed()
{
    battleScene()->changeStaminaOpacityTo(0xff);
    battleScene()->confirmedPartyWideItemUse(_itemName);
    _confirmation->removeFromParentAndCleanup(true);
    _confirmation = nullptr;
    removeChildByTag(kConfirmationShadeTag, true);

    if (!_menu)
        return;
    // Every slot of the party sparkles.
    for (Node* slot : _menu->getChildren())
    {
        const Color3B color = GameData::sharedData()->useColorForItem(_itemName);
        for (int i = 0; i < 30; ++i)
        {
            const Size backgroundSize = _background->getContentSize();
            const Vec2 base           = _background->getPosition() -
                              Vec2(backgroundSize.width * 0.5f, backgroundSize.height * 0.5f) + slot->getPosition() -
                              Vec2(slot->getContentSize().width * 0.5f, slot->getContentSize().height * 0.5f);
            const float x =
                base.x + static_cast<float>(randomUniform(static_cast<uint32_t>(slot->getContentSize().width)));
            const float y =
                base.y + static_cast<float>(
                             static_cast<int>(randomUniform(static_cast<uint32_t>(slot->getContentSize().height))) -
                             (_usingIPad ? 60 : 30));
            addSparkle(this, this, _usingIPad, color, Vec2(x, y));
        }
    }
}

// PORT: -[PROBattlePartySelector confirmationNoPressed]  @ 0x0011db98
void PROBattlePartySelector::confirmationNoPressed()
{
    battleScene()->changeStaminaOpacityTo(0xff);
    battleMenu()->loadItemSelector();
    battleMenu()->closePartySelector();
}

// PORT: -[PROBattlePartySelector closeConfirmationBox]  @ 0x0011dc04
void PROBattlePartySelector::closeConfirmationBox()
{
    if (_confirmation)
    {
        _confirmation->removeFromParentAndCleanup(true);
        _confirmation = nullptr;
    }
    battleScene()->changeStaminaOpacityTo(0xff);
    GameData::sharedData()->setMenuToEnabledValue(battleMenu()->getPrimaryMenu(), true);
    GameData::sharedData()->setMenuToEnabledValue(_menu, true);
}

// PORT: -[PROBattlePartySelector getMenu]  @ 0x0011dcdc
ax::Menu* PROBattlePartySelector::getMenu()
{
    return _menu;
}

// PORT: -[PROBattlePartySelector ccTouchesEnded:withEvent:]  @ 0x0011dcec
void PROBattlePartySelector::ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0, ax::Event* event1)
{
    // A tap closes the message box and unlocks the menus.
    if (!_msg)
        return;
    _msg->removeFromParentAndCleanup(true);
    _msg = nullptr;
    GameData::sharedData()->setMenuToEnabledValue(battleMenu()->getPrimaryMenu(), true);
    GameData::sharedData()->setMenuToEnabledValue(_menu, true);
    if (auto* item = dynamic_cast<MenuItem*>(battleMenu()->getPrimaryMenu()->getChildByTag(0xb)))
        item->setEnabled(true);
    if (_mode == "PartyWideItem")
    {
        battleScene()->loadCommentaryWithText("It's your turn!");
        battleMenu()->loadItemSelector();
        battleMenu()->closePartySelector();
    }
}

// PORT: -[PROBattlePartySelector modifyMenu:withEnabledValue:]  @ 0x0011de80
void PROBattlePartySelector::modifyMenuWithEnabledValue(ax::Menu* menu0, bool value1)
{
    if (!menu0)
        return;
    for (Node* child : menu0->getChildren())
    {
        if (auto* item = dynamic_cast<MenuItem*>(child))
            item->setEnabled(value1);
    }
}

}  // namespace mm
