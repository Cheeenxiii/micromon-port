#include "game/PROBattleTurnManager.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[PROBattleTurnManager initWithSleeping:orBumped:]  @ 0x0010fea8
bool PROBattleTurnManager::initWithSleepingOrBumped(bool sleeping0, bool bumped1)
{
    return initWithSleepingOrBumpedAndBackFirst(sleeping0, bumped1, false);
}

// PORT: -[PROBattleTurnManager initWithSleeping:orBumped:andBackFirst:]  @ 0x0010ffb4
bool PROBattleTurnManager::initWithSleepingOrBumpedAndBackFirst(bool sleeping0, bool bumped1, bool first2)
{
    if (!Node::init())
        return false;
    _backFirst   = first2;
    _lastWasBack = false;
    _sleeping    = sleeping0;
    _bumped      = bumped1;
    _usingIPad   = GameData::sharedData()->ipad();
    _slots.clear();
    loadBackground();
    loadArrow();
    return true;
}

// PORT: -[PROBattleTurnManager loadWithBackMonsterData:andFrontMonsterData:andModifier:]  @ 0x001100c4
void PROBattleTurnManager::loadWithBackMonsterDataAndFrontMonsterDataAndModifier(const ax::ValueMap& data0,
                                                                                 const ax::ValueMap& data1,
                                                                                 const ax::Vec2& modifier2)
{
    loadWithBackMonsterDataAndFrontMonsterDataAndModifierAndExtras(data0, data1, modifier2, Vec2::ZERO);
}

// PORT: -[PROBattleTurnManager loadWithBackMonsterData:andFrontMonsterData:andModifier:andExtras:]  @ 0x00110470
void PROBattleTurnManager::loadWithBackMonsterDataAndFrontMonsterDataAndModifierAndExtras(const ax::ValueMap& data0,
                                                                                          const ax::ValueMap& data1,
                                                                                          const ax::Vec2& modifier2,
                                                                                          const ax::Vec2& extras3)
{
    _slots.clear();

    const std::string backName  = objc::str(at(data0, "Name"));
    const std::string frontName = objc::str(at(data1, "Name"));
    _backFileName               = nsformat("%@_ATB.png", backName);
    _frontFileName              = nsformat("%@_ATB.png", frontName);
    _backElement                = objc::str(at(asMap(at(GameData::sharedData()->mobimon(), backName)), "Element"));
    _frontElement               = objc::str(at(asMap(at(GameData::sharedData()->mobimon(), frontName)), "Element"));

    // Only the textures are kept: they stay in the cache and are used again for every slot.
    Sprite* backSprite  = Sprite::create(_backFileName);
    Sprite* frontSprite = Sprite::create(_frontFileName);
    _backTexture        = backSprite ? backSprite->getTexture() : nullptr;
    _frontTexture       = frontSprite ? frontSprite->getTexture() : nullptr;

    _backSpeed  = objc::floatValue(at(asMap(at(data0, "Stats")), "AGI"));
    _frontSpeed = objc::floatValue(at(asMap(at(data1, "Stats")), "AGI"));
    normalizeSpeeds();

    _backCounter  = modifier2.x;
    _frontCounter = modifier2.y;
    _backExtra    = extras3.x;
    _frontExtra   = extras3.y;
    removeAllSlots();
    loadInitialSlots();
}

// PORT: -[PROBattleTurnManager loadBackground]  @ 0x00110858
void PROBattleTurnManager::loadBackground()
{
    _background = Sprite::create("PROTurnManagerBG.png");
    if (!_background)
        return;
    const Size size = _background->getContentSize();
    _background->setPosition(Vec2(size.width * 0.5f, winSize().height - size.height * 0.5f));
    addChild(_background, 0);
}

// PORT: -[PROBattleTurnManager loadArrow]  @ 0x00110988
void PROBattleTurnManager::loadArrow()
{
    _arrow = Sprite::create("PROTurnManagerArrow.png");
    if (!_arrow)
        return;
    const float width = _background ? _background->getContentSize().width : 0.0f;
    const float y     = _background ? _background->getPositionY() : 0.0f;
    _arrow->setPosition(Vec2(width + (_usingIPad ? 12.0f : 6.0f), y));
    _arrow->setOpacity(0xff);
    addChild(_arrow, 1000);

    // The arrow flips vertically back and forth.
    _arrow->runAction(RepeatForever::create(
        Sequence::create(ScaleTo::create(0.6f, 0.85f, -0.85f), ScaleTo::create(0.6f, 0.85f, 0.85f), nullptr)));
}

// PORT: -[PROBattleTurnManager loadInitialSlots]  @ 0x00110ba0
void PROBattleTurnManager::loadInitialSlots()
{
    unschedule("loadInitialSlots");
    auto* scene = dynamic_cast<PROBattleScene*>(getParent());
    if (scene && scene->tutorial())
    {
        // The tutorial uses a fixed order: the player first, then the enemy, then the player three times.
        addSlotAndIndex("Back", static_cast<int>(_slots.size()));
        addSlotAndIndex("Front", static_cast<int>(_slots.size()));
        addSlotAndIndex("Back", static_cast<int>(_slots.size()));
        addSlotAndIndex("Back", static_cast<int>(_slots.size()));
        addSlotAndIndex("Back", static_cast<int>(_slots.size()));
        return;
    }

    // A monster acts once its counter reaches 4.5. When both are ready, the higher counter goes first; on a
    // tie the back side goes first if the first turn was given to it, otherwise it is random.
    const float threshold = 4.5f;
    while (_slots.size() < 5)
    {
        const bool backReady  = _backCounter >= threshold;
        const bool frontReady = _frontCounter >= threshold;
        bool backWins         = false;
        if (backReady && frontReady)
        {
            if (_backCounter == _frontCounter)
            {
                bool backFirst;
                if (_backFirst)
                {
                    _backFirst = false;
                    backFirst  = true;
                }
                else
                {
                    backFirst = randomUniform(2) == 0;
                }
                backWins = backFirst;
                if (scene && scene->multiplayerBattle())
                    backWins = !OnlineBattleManager::sharedManager()->enemyGotFirstTurn() && backFirst;
            }
            else
            {
                backWins = _backCounter > _frontCounter;
            }
        }

        const float backRate  = _backSpeed + _backExtra * 0.5f;
        const float frontRate = _frontSpeed + _frontExtra * 0.5f;
        if ((backReady && !frontReady) || (backReady && frontReady && backWins))
        {
            // A bumped monster loses this turn instead of getting a slot.
            if (!_bumped)
                addSlotAndIndex("Back", static_cast<int>(_slots.size()));
            else
                _bumped = false;
            _backCounter = 0.0f;
            _frontCounter += frontRate;
        }
        else if ((frontReady && !backReady) || (backReady && frontReady && !backWins))
        {
            // A sleeping monster loses this turn instead of getting a slot.
            if (!_sleeping)
                addSlotAndIndex("Front", static_cast<int>(_slots.size()));
            else
                _sleeping = false;
            _frontCounter = 0.0f;
            _backCounter += std::max(backRate, 0.0f);
        }
        else
        {
            _backCounter += std::max(backRate, 0.0f);
            _frontCounter += std::max(frontRate, 0.0f);
        }
    }

    animateSlotAtIndex(0);
    setGotFirstTurnFromMultiplayer(mm::lowercase(currentTurn()) == "back");
}

// PORT: -[PROBattleTurnManager executeLogic]  @ 0x001110e4
void PROBattleTurnManager::executeLogic()
{
    auto* scene = dynamic_cast<PROBattleScene*>(getParent());
    if (scene && scene->tutorial())
    {
        addSlotAndIndex("Back", -1);
        return;
    }

    // Same rules as the initial queue, but one new slot is produced per call. On equal counters the faster
    // side goes first, and on equal speed the side that did not just act.
    const float threshold = 4.5f;
    while (true)
    {
        const float backRate  = _backSpeed + _backExtra * 0.5f;
        const float frontRate = _frontSpeed + _frontExtra * 0.5f;
        const bool backReady  = _backCounter >= threshold;
        const bool frontReady = _frontCounter >= threshold;
        bool backWins         = false;
        if (backReady && frontReady)
        {
            if (_backCounter == _frontCounter)
                backWins = backRate > frontRate || (backRate == frontRate && !_lastWasBack);
            else
                backWins = _backCounter > _frontCounter;
        }

        if ((backReady && !frontReady) || (backReady && frontReady && backWins))
        {
            addSlotAndIndex("Back", -1);
            _backCounter = 0.0f;
            _frontCounter += frontRate;
            return;
        }
        if ((frontReady && !backReady) || (backReady && frontReady && !backWins))
        {
            addSlotAndIndex("Front", -1);
            _frontCounter = 0.0f;
            _backCounter += std::max(backRate, 0.0f);
            return;
        }
        _backCounter += std::max(backRate, 0.0f);
        _frontCounter += std::max(frontRate, 0.0f);
    }
}

// PORT: -[PROBattleTurnManager spendTurn]  @ 0x001113c4
void PROBattleTurnManager::spendTurn()
{
    unschedule("spendTurn");
    if (!_slots.empty())
    {
        Sprite* first = _slots.at(0);
        if (first)
        {
            // The finished slot slides off and fades out together with its icons, then is removed.
            first->runAction(MoveBy::create(0.25f, Vec2(_usingIPad ? 140.0f : 70.0f, 0.0f)));
            first->runAction(Sequence::create(FadeOut::create(0.25f),
                                              CallFuncN::create([this](Node* n) { removeSlot(n); }), nullptr));
            for (Node* child : first->getChildren())
                child->runAction(FadeOut::create(0.25f));
        }
        _slots.erase(0);
    }

    const ssize_t before = _slots.size();
    executeLogic();
    // PORT: the new slot gets a MoveTo from executeLogic and the MoveBy below. cocos2d 1.x actions set the
    // position outright, so the later MoveBy won and the slot slid from the left edge into the first free place.
    // Axmol adds the two up, which put it one slot too far, on top of its neighbour. Only the MoveBy is kept.
    if (_slots.size() > before)
        _slots.back()->stopAllActions();

    // The remaining slots shift over by one slot width.
    for (Sprite* slot : _slots)
        slot->runAction(MoveBy::create(0.2f, Vec2(slot->getContentSize().width, 0.0f)));

    schedule([this](float) { animateFirstSlot(); }, 0.5f, "animateFirstSlot");
}

// PORT: -[PROBattleTurnManager stunMonsterForDirection:]  @ 0x001117b8
void PROBattleTurnManager::stunMonsterForDirection(const std::string& direction0)
{
    // The stunned side's counter is emptied and the other side is pushed far ahead, so it acts first.
    if (direction0 == "Front")
    {
        _backCounter  = 20.0f;
        _frontCounter = 0.0f;
    }
    else if (direction0 == "Back")
    {
        _backCounter  = 0.0f;
        _frontCounter = 20.0f;
    }
    removeAllSlots();
    schedule([this](float) { loadInitialSlots(); }, 0.6f, "loadInitialSlots");
}

// PORT: -[PROBattleTurnManager addSlot:andIndex:]  @ 0x00111918
void PROBattleTurnManager::addSlotAndIndex(const std::string& slot0, int index1)
{
    if (_slots.size() >= 6)
        return;

    const bool isFront = slot0 == "Front";
    Sprite* slot;
    if (isFront)
    {
        slot = Sprite::create(_frontFileName);
        slot->setTag(1);
    }
    else
    {
        slot = Sprite::create(_backFileName);
        slot->setTag(2);
    }
    _lastWasBack = !isFront;
    slot->setAnchorPoint(Vec2(0.0f, 0.5f));

    const Size slotSize = slot->getContentSize();
    const Size bgSize   = _background->getContentSize();
    const float rowY    = bgSize.height * 0.5f + (_usingIPad ? 8.0f : 4.0f);
    slot->setPosition(Vec2(-slotSize.width, rowY));
    _background->addChild(slot, 0);
    _slots.pushBack(slot);

    // Element icon in a small box at the slot's right edge (hidden; the box art is not used).
    Sprite* box = Sprite::create("ATBElementBox.png");
    box->setAnchorPoint(Vec2(1.0f, 0.0f));
    slot->addChild(box, 10);
    box->setPosition(Vec2(slotSize.width - 1.0f, -2.0f));

    Sprite* icon = Sprite::create(nsformat("%@_ElementIcon.png", isFront ? _frontElement : _backElement));
    icon->setPosition(Vec2(box->getContentSize().width * 0.5f, box->getContentSize().height * 0.5f));
    box->addChild(icon, 10);
    icon->setScale(0.3f);
    box->setVisible(false);

    // When both sides use the same picture, the enemy's slot gets a tag to tell them apart.
    if (_backFileName == _frontFileName && mm::lowercase(slot0) == "front")
    {
        Sprite* tag = Sprite::create("PROBattleTurnManagerEnemyTag.png");
        tag->setAnchorPoint(Vec2(0.0f, 1.0f));
        tag->setPosition(Vec2(_usingIPad ? 4.0f : 2.0f, slotSize.height - (_usingIPad ? 6.0f : 3.0f)));
        slot->addChild(tag, 10);
    }

    const int count     = static_cast<int>(_slots.size());
    const float margin  = _usingIPad ? 4.0f : 2.0f;
    const float spacing = _usingIPad ? 2.0f : 1.0f;
    FiniteTimeAction* action;
    if (index1 < 0)
    {
        // A slot added during the battle glides to the end of the queue.
        const float x = static_cast<float>(
            static_cast<int>(bgSize.width - margin - slotSize.width - static_cast<float>(count - 1) * slotSize.width));
        action = MoveTo::create(0.2f, Vec2(x, slot->getPositionY()));
    }
    else
    {
        // An initial slot grows into place, one after the other.
        slot->setScaleY(0.0f);
        const float x =
            bgSize.width - slotSize.width - margin - static_cast<float>(index1) * (slotSize.width + spacing);
        slot->setPosition(Vec2(x, rowY));
        action = Sequence::create(DelayTime::create(static_cast<float>(index1) * 0.15f),
                                  ScaleTo::create(0.2f, 1.0f, 1.0f), nullptr);
    }
    slot->runAction(action);
}

// PORT: -[PROBattleTurnManager removeAllSlots]  @ 0x001121c0
void PROBattleTurnManager::removeAllSlots()
{
    if (_background)
    {
        // The slots fold up one after the other and then remove themselves.
        int i = 0;
        for (Node* child : _background->getChildren())
        {
            child->runAction(Sequence::create(DelayTime::create(static_cast<float>(i) * 0.06f),
                                              ScaleTo::create(0.08f, 1.0f, 0.0f),
                                              CallFuncN::create([this](Node* n) { removeSlot(n); }), nullptr));
            ++i;
        }
    }
    _slots.clear();
}

// PORT: -[PROBattleTurnManager removeSlot:]  @ 0x001123b0
void PROBattleTurnManager::removeSlot(ax::Node* slot0)
{
    slot0->removeFromParentAndCleanup(true);
}

// PORT: -[PROBattleTurnManager animateFirstSlot]  @ 0x001123c4
void PROBattleTurnManager::animateFirstSlot()
{
    this->unschedule("animateFirstSlot");
    this->animateSlotAtIndex(0);
}

// PORT: -[PROBattleTurnManager animateSlotAtIndex:]  @ 0x00112400
void PROBattleTurnManager::animateSlotAtIndex(int index0)
{
    if (index0 < 0 || index0 >= static_cast<int>(_slots.size()))
        return;
    Sprite* slot = _slots.at(index0);
    if (!slot)
        return;

    // The current slot bobs up and down and carries a highlight.
    const float bob = _usingIPad ? 24.0f : 12.0f;
    slot->runAction(RepeatForever::create(Sequence::create(MoveBy::create(0.15f, Vec2(0.0f, -bob)),
                                                           MoveBy::create(0.15f, Vec2(0.0f, bob)),
                                                           DelayTime::create(0.25f), nullptr)));

    Sprite* overlay = Sprite::create("PROTurnManagerCurrentTurnOverlay.png");
    overlay->setPosition(Vec2(slot->getContentSize().width * 0.5f, slot->getContentSize().height * 0.5f));
    slot->addChild(overlay);
}

// PORT: -[PROBattleTurnManager currentTurn]  @ 0x00112604
std::string PROBattleTurnManager::currentTurn()
{
    if (_slots.empty())
        return "----";
    return _slots.at(0)->getTag() == 1 ? "Front" : "Back";
}

// PORT: -[PROBattleTurnManager normalizeSpeeds]  @ 0x0011267c
void PROBattleTurnManager::normalizeSpeeds()
{
    normalizeSpeed(&_backSpeed);
    normalizeSpeed(&_frontSpeed);
}

// PORT: -[PROBattleTurnManager normalizeSpeed:]  @ 0x001126c0
void PROBattleTurnManager::normalizeSpeed(float* speed0)
{
    // Agility is bucketed into three speeds.
    if (*speed0 <= 1.0f)
        *speed0 = 1.0f;
    else if (*speed0 <= 2.0f)
        *speed0 = 2.0f;
    else
        *speed0 = 3.5f;
}

}  // namespace mm
