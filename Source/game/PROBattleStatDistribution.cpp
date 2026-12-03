#include "game/PROBattleStatDistribution.h"

#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
namespace
{
// The five distributable stats, in the order of the rows on screen.
const char* const kStatKeys[5] = {"MAXHP", "MAXEP", "AGI", "ATK", "DEF"};
// What one point adds to each stat.
const float kStatStep[5] = {5.0f, 2.0f, 0.04f, 2.0f, 1.0f};

// Arial is an iOS system font that the game doesn't ship.
ax::Label* arial(const std::string& text, float size)
{
    auto* label = Label::createWithSystemFont(text, "Arial", size);
    label->setColor(Color3B::BLACK);
    return label;
}

ax::ValueMap& statsOf(ax::ValueMap* monster)
{
    return (*monster)["Stats"].asValueMap();
}
}  // namespace

// PORT: -[PROBattleStatDistribution init]  @ 0x001237e0
bool PROBattleStatDistribution::init()
{
    return ax::Node::init();
}

// PORT: -[PROBattleStatDistribution loadWithMonsters:]  @ 0x0012380c
void PROBattleStatDistribution::loadWithMonsters(const std::vector<ax::ValueMap*>& monsters0)
{
    _levelingMonsters = monsters0;
    loadBackground();
    loadStatDistributionMenus();
    loadLabels();
    loadNextMonster();
    loadNextButton();
}

// PORT: -[PROBattleStatDistribution loadBackground]  @ 0x001238b0
void PROBattleStatDistribution::loadBackground()
{
    auto* background = Sprite::create("PROBattleStatDistributionBG.png");
    background->setPosition(Vec2(240.0f, 160.0f));
    addChild(background, 0);
}

// PORT: -[PROBattleStatDistribution loadLevelingMonsters]  @ 0x00123918
void PROBattleStatDistribution::loadLevelingMonsters()
{
    // Every party member with queued level-ups, sharing the save data's entry.
    _levelingMonsters.clear();
    ValueVector& party = GameData::sharedData()->playerData()["PlayerMobimon"].asValueVector();
    for (Value& entry : party)
    {
        ValueMap& monster = entry.asValueMap();
        if (objc::intValue(at(asMap(at(monster, "Stats")), "QUEUEDLEVELS")) > 0)
            _levelingMonsters.push_back(&monster);
    }
}

// PORT: -[PROBattleStatDistribution loadNextMonster]  @ 0x00123a94
void PROBattleStatDistribution::loadNextMonster()
{
    loadPointsLeft();
    loadSprite();
    refreshStats();
    for (int tag = 10; tag < 15; ++tag)
        static_cast<MenuItem*>(_modifierMenu->getChildByTag(tag))->setOpacity(0xff);
    for (int tag = 0x14; tag < 0x19; ++tag)
        static_cast<MenuItem*>(_modifierMenu->getChildByTag(tag))->setOpacity(0x28);
    _nextButton->setVisible(false);
}

// PORT: -[PROBattleStatDistribution loadSprite]  @ 0x00123b5c
void PROBattleStatDistribution::loadSprite()
{
    if (_monsterSprite)
    {
        removeChild(_monsterSprite, true);
        _monsterSprite = nullptr;
    }
    _monsterSprite = mm::create<PROBattleMonster>(
        [&](PROBattleMonster* o) { return o->initWithDataAndDirection(*_levelingMonsters.front(), "Front"); });
    _monsterSprite->sprite()->setAnchorPoint(Vec2(0.5f, 0.0f));
    _monsterSprite->setPosition(Vec2(-15.0f, -170.0f));
    addChild(_monsterSprite, 10);
}

// PORT: -[PROBattleStatDistribution loadPointsLeft]  @ 0x00123c68
void PROBattleStatDistribution::loadPointsLeft()
{
    // Four points to spend per queued level.
    _pointsLeft = objc::intValue(at(asMap(at(*_levelingMonsters.front(), "Stats")), "QUEUEDLEVELS")) << 2;
    _allocatedPoints.clear();
    for (const char* key : kStatKeys)
        _allocatedPoints[key] = Value(0);
}

// PORT: -[PROBattleStatDistribution loadStatDistributionMenus]  @ 0x00123e64
void PROBattleStatDistribution::loadStatDistributionMenus()
{
    _modifierMenu = Menu::create();
    _modifierMenu->setPosition(Vec2::ZERO);
    for (int i = 0; i < 5; ++i)
    {
        auto* plus = MenuItemImage::create("PROBattleStatDistributionPlus1.png", "PROBattleStatDistributionPlus2.png",
                                           [this](ax::Object* sender) { buttonPlus(sender); });
        // Rows are spaced by the plus button's height; the minus button uses the same y.
        const float y = 275.0f - static_cast<float>(i) * (plus->getContentSize().height + 14.0f);
        plus->setPosition(Vec2(425.0f, y));
        _modifierMenu->addChild(plus, 0);
        plus->setTag(i + 10);

        auto* minus =
            MenuItemImage::create("PROBattleStatDistributionMinus1.png", "PROBattleStatDistributionMinus2.png",
                                  [this](ax::Object* sender) { buttonMinus(sender); });
        minus->setPosition(Vec2(310.0f, y));
        _modifierMenu->addChild(minus, 0);
        minus->setTag(i + 0x14);
        minus->setOpacity(0x28);
    }
    addChild(_modifierMenu, 10);
}

// PORT: -[PROBattleStatDistribution loadLabels]  @ 0x001240b4
void PROBattleStatDistribution::loadLabels()
{
    _hpLabel      = arial("0", 16.0f);
    _staminaLabel = arial("0", 16.0f);
    _speedLabel   = arial("0", 16.0f);
    _attackLabel  = arial("0", 16.0f);
    _defLabel     = arial("0", 16.0f);
    _pointsLabel  = arial("0", 16.0f);
    _hpLabel->setPosition(Vec2(365.0f, 275.0f));
    _staminaLabel->setPosition(Vec2(365.0f, 235.0f));
    _speedLabel->setPosition(Vec2(365.0f, 195.0f));
    _attackLabel->setPosition(Vec2(365.0f, 155.0f));
    _defLabel->setPosition(Vec2(365.0f, 115.0f));
    _pointsLabel->setPosition(Vec2(365.0f, 87.0f));
    addChild(_hpLabel, 100);
    addChild(_staminaLabel, 100);
    addChild(_speedLabel, 100);
    addChild(_attackLabel, 100);
    addChild(_defLabel, 100);
    addChild(_pointsLabel, 100);
}

// PORT: -[PROBattleStatDistribution loadNextButton]  @ 0x0012430c
void PROBattleStatDistribution::loadNextButton()
{
    _nextButton = MenuItemImage::create("PROBattleStatDistributionNext1.png", "PROBattleStatDistributionNext2.png",
                                        [this](ax::Object* sender) { nextButtonPressed(sender); });
    _nextButton->setPosition(Vec2(358.0f, _nextButton->getContentSize().height * 0.5f));
    _nextButton->setVisible(false);
    auto* menu = Menu::create(_nextButton, nullptr);
    menu->setPosition(Vec2::ZERO);
    addChild(menu, 100);
}

// PORT: -[PROBattleStatDistribution refreshStats]  @ 0x00124428
void PROBattleStatDistribution::refreshStats()
{
    const ValueMap& stats = asMap(at(*_levelingMonsters.front(), "Stats"));
    _hpLabel->setString(nsformat("%d", objc::intValue(at(stats, "MAXHP"))));
    _staminaLabel->setString(nsformat("%d", objc::intValue(at(stats, "MAXEP"))));
    _attackLabel->setString(nsformat("%d", objc::intValue(at(stats, "ATK"))));
    // Speed is the only stat shown with decimals.
    _speedLabel->setString(nsformat("%.2f", objc::floatValue(at(stats, "AGI"))));
    _defLabel->setString(nsformat("%d", objc::intValue(at(stats, "DEF"))));
    _pointsLabel->setString(nsformat("%d", _pointsLeft));
}

// PORT: -[PROBattleStatDistribution buttonPlus:]  @ 0x00124688
void PROBattleStatDistribution::buttonPlus(ax::Object* plus0)
{
    if (_pointsLeft < 1)
        return;
    const int tag         = static_cast<Node*>(plus0)->getTag();
    const int index       = tag - 10;
    const std::string key = kStatKeys[index];

    ValueMap& stats       = statsOf(_levelingMonsters.front());
    stats[key]            = Value(kStatStep[index] + objc::floatValue(at(stats, key)));
    _allocatedPoints[key] = Value(objc::intValue(at(_allocatedPoints, key)) + 1);
    --_pointsLeft;
    refreshStats();
    // The matching minus button becomes usable.
    static_cast<MenuItem*>(_modifierMenu->getChildByTag(tag + 10))->setOpacity(0xff);
    if (_pointsLeft < 1)
    {
        // Everything is spent: grey out the plus buttons and allow moving on.
        for (int t = 10; t < 15; ++t)
        {
            static_cast<MenuItem*>(_modifierMenu->getChildByTag(t))->setOpacity(0x28);
            _nextButton->setVisible(true);
        }
    }
}

// PORT: -[PROBattleStatDistribution buttonMinus:]  @ 0x0012498c
void PROBattleStatDistribution::buttonMinus(ax::Object* minus0)
{
    const int index       = static_cast<Node*>(minus0)->getTag() - 0x14;
    const std::string key = kStatKeys[index];
    const int allocated   = objc::intValue(at(_allocatedPoints, key));
    if (allocated <= 0)
        return;

    ValueMap& stats       = statsOf(_levelingMonsters.front());
    stats[key]            = Value(objc::floatValue(at(stats, key)) - kStatStep[index]);
    _allocatedPoints[key] = Value(allocated - 1);
    ++_pointsLeft;
    _nextButton->setVisible(false);
    refreshStats();
    if (allocated < 2)
        static_cast<MenuItem*>(minus0)->setOpacity(0x28);
    if (_pointsLeft > 0)
    {
        for (int t = 10; t < 15; ++t)
            static_cast<MenuItem*>(_modifierMenu->getChildByTag(t))->setOpacity(0xff);
    }
}

// PORT: -[PROBattleStatDistribution nextButtonPressed:]  @ 0x00124c78
void PROBattleStatDistribution::nextButtonPressed(ax::Object* pressed0)
{
    _levelingMonsters.erase(_levelingMonsters.begin());
    if (_levelingMonsters.empty())
    {
        if (auto* scene = dynamic_cast<PROBattleScene*>(getParent()))
            scene->statDistributionScreenDone();
        return;
    }
    loadNextMonster();
}

}  // namespace mm
