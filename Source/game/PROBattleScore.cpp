#include "game/PROBattleScore.h"

#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
namespace
{
// The original's CCNode category "extraTag" (an int stored on the node), kept in the node's user data.
int extraTagOf(const ax::Node* n)
{
    return static_cast<int>(reinterpret_cast<intptr_t>(n->getUserData()));
}
void setExtraTagOf(ax::Node* n, int v)
{
    n->setUserData(reinterpret_cast<void*>(static_cast<intptr_t>(v)));
}

const ax::ValueVector& playerParty()
{
    return asList(at(GameData::sharedData()->playerData(), "PlayerMobimon"));
}

// Arial is an iOS system font that the game doesn't ship.
ax::Label* arial(const std::string& text, float size)
{
    auto* label = Label::createWithSystemFont(text, "Arial", size);
    label->setColor(Color3B::BLACK);
    return label;
}
}  // namespace

// PORT: -[PROBattleScore init]  @ 0x00122768
bool PROBattleScore::init()
{
    if (!ax::Layer::init())
        return false;

    // [self setIsTouchEnabled:YES]: a tap leaves the score screen once the stars are shown.
    auto* touches           = EventListenerTouchAllAtOnce::create();
    touches->onTouchesEnded = [this](const std::vector<ax::Touch*>& t, ax::Event* e) { ccTouchesEndedWithEvent(t, e); };
    getEventDispatcher()->addEventListenerWithSceneGraphPriority(touches, this);

    loadBlackScreen();
    loadSlots();
    schedule([this](float) { setCurrentExperiences(); }, 1.2f, "setCurrentExperiences");
    schedule([this](float) { displayStarSlots(); }, 1.75f, "displayStarSlots");
    schedule([this](float) { displayStars(); }, 2.0f, "displayStars");
    return true;
}

// PORT: -[PROBattleScore loadBlackScreen]  @ 0x00122830
void PROBattleScore::loadBlackScreen()
{
    _blackScreen = Sprite::create("BlackScreen.png");
    _blackScreen->setPosition(Vec2(240.0f, 160.0f));
    addChild(_blackScreen, 0);
    _blackScreen->setOpacity(0);
    _blackScreen->runAction(FadeTo::create(0.3f, 150));
}

// PORT: -[PROBattleScore loadSlots]  @ 0x001228f8
void PROBattleScore::loadSlots()
{
    const ValueVector& party = playerParty();
    for (unsigned i = 0; i < party.size(); ++i)
    {
        auto* slot        = Sprite::create("PROBattleScoreSlot.png");
        const float width = slot->getContentSize().width;
        const auto count  = static_cast<unsigned>(party.size());
        // The row is laid out from the screen centre; the x position is truncated to a whole point.
        const float x =
            static_cast<float>(static_cast<int>(240.0f - (width * 0.5f + 5.0f) * static_cast<float>((count >> 1) + 1) +
                                                static_cast<float>(i) * (width + 5.0f)));
        slot->setScale(0.0f);
        slot->setPosition(Vec2(x, 235.0f));
        addChild(slot, 1);
        slot->runAction(
            Sequence::create(DelayTime::create(static_cast<float>(i * 0.15)), ScaleTo::create(0.15f, 1.0f), nullptr));
        slot->setTag(static_cast<int>(i) + 10);

        const ValueMap& monster = asMap(at(party, i));

        auto* name = arial(at(monster, "Name").asString(), 12.0f);
        name->setPosition(Vec2(slot->getContentSize().width * 0.5f, 75.0f));
        slot->addChild(name, 0);

        auto* lvl = arial("lvl", 12.0f);
        lvl->setPosition(Vec2(slot->getContentSize().width * 0.5f, 55.0f));
        slot->addChild(lvl, 0);

        const ValueMap& stats = asMap(at(monster, "Stats"));
        auto* level           = arial(nsformat("%d", objc::intValue(at(stats, "LEVEL"))), 26.0f);
        level->setPosition(Vec2(slot->getContentSize().width * 0.5f, 36.0f));
        slot->addChild(level, 0);

        const int exp     = objc::intValue(at(stats, "EXP"));
        const int nextExp = objc::intValue(at(stats, "NEXTEXP"));
        auto* bar         = mm::create<PROBar>([&](PROBar* o) {
            return o->initWithFileAndMaxAndCurrent("PROBattleScoreSlotExperienceBar.png", static_cast<float>(nextExp),
                                                           0.0f);
        });
        bar->setPosition(Vec2(4.0f, 10.5f));
        slot->addChild(bar, 0);
        bar->setTag(0x14);
        // The bar starts empty; setCurrentExperiences then sends it to the monster's current experience.
        setExtraTagOf(bar, exp);
    }
}

// PORT: -[PROBattleScore setCurrentExperiences]  @ 0x00122e90
void PROBattleScore::setCurrentExperiences()
{
    unschedule("setCurrentExperiences");
    for (int i = 0; i < 6; ++i)
    {
        Node* slot = getChildByTag(i + 10);
        if (!slot)
            continue;
        auto* bar = static_cast<PROBar*>(slot->getChildByTag(0x14));
        bar->setCurrentTarget(static_cast<float>(extraTagOf(bar)));

        const ValueVector& party = playerParty();
        const int tempExp = objc::intValue(at(asMap(at(asMap(at(party, static_cast<size_t>(i))), "Stats")), "TEMPEXP"));
        if (tempExp <= 0)
            continue;

        // The experience gained in this battle drops in as a spinning ball with a "+n" label.
        auto* ball = Sprite::create("PROBattleScoreExperienceBall.png");
        ball->setPosition(Vec2(slot->getContentSize().width * 0.5f, -35.0f));
        ball->runAction(RepeatForever::create(RotateBy::create(4.0f, 360.0f)));
        ball->setScale(0.0f);
        ball->runAction(ScaleTo::create(0.7f, 1.0f));
        slot->addChild(ball, 0);

        auto* gained = arial(nsformat("+%d", tempExp), 20.0f);
        gained->setPosition(ball->getPosition());
        gained->setScale(0.0f);
        gained->runAction(ScaleTo::create(0.7f, 1.0f));
        slot->addChild(gained, 10);
    }
}

// PORT: -[PROBattleScore displayStarSlots]  @ 0x00123250
void PROBattleScore::displayStarSlots()
{
    unschedule("displayStarSlots");
    for (int i = 0; i < 3; ++i)
    {
        auto* slot       = Sprite::create("PROBattleScoreStarSlot.png");
        const float step = slot->getContentSize().width + 5.0f;
        slot->setPosition(Vec2(240.0f - step + static_cast<float>(i) * step, 75.0f));
        addChild(slot, 100);
        slot->setOpacity(0);
        slot->runAction(
            Sequence::create(DelayTime::create(static_cast<float>(i * 0.15)), FadeTo::create(0.25f, 255), nullptr));
        slot->setTag(i + 300);
    }
}

// PORT: -[PROBattleScore displayStars]  @ 0x00123464
void PROBattleScore::displayStars()
{
    unschedule("displayStars");
    // Stars depend on the average number of turns per enemy; 15 or more earns none.
    const int enemies = GameData::sharedData()->tempBattleEnemies();
    const int average = enemies != 0 ? GameData::sharedData()->tempBattleTurns() / enemies : 0;
    int stars;
    if (average < 6)
        stars = 3;
    else if (average < 10)
        stars = 2;
    else if (average < 15)
        stars = 1;
    else
        return;

    for (int i = 0; i < stars; ++i)
    {
        Node* slot = getChildByTag(i + 300);
        auto* star = Sprite::create("PROBattleScoreStar.png");
        star->setPosition(slot ? slot->getPosition() : Vec2::ZERO);
        star->setScale(0.0f);
        star->runAction(ScaleTo::create(0.15f, 1.0f));
        star->runAction(Sequence::create(DelayTime::create(static_cast<float>(i * 0.25)),
                                         CallFuncN::create([this](ax::Node* n) { setStarAnimationForStar(n); }),
                                         nullptr));
        addChild(star, 200);
    }
}

// PORT: -[PROBattleScore setStarAnimationForStar:]  @ 0x001236d8
void PROBattleScore::setStarAnimationForStar(ax::Node* star0)
{
    // A slow rocking of the star.
    star0->runAction(RepeatForever::create(Sequence::create(RotateBy::create(0.5f, 4.0f), RotateBy::create(1.0f, -8.0f),
                                                            RotateBy::create(0.5f, 4.0f), nullptr)));
}

// PORT: -[PROBattleScore ccTouchesEnded:withEvent:]  @ 0x001237a0
void PROBattleScore::ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0, ax::Event* event1)
{
    // [self setIsTouchEnabled:NO]
    getEventDispatcher()->removeEventListenersForTarget(this);
    if (auto* scene = dynamic_cast<PROBattleScene*>(getParent()))
        scene->scoreScreenDone();
}

}  // namespace mm
