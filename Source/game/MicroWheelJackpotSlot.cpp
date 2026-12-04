#include "game/MicroWheelJackpotSlot.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
namespace
{
// -[NSString capitalizedString]: first letter of each word upper case, the rest lower case.
std::string capitalizedString(const std::string& s)
{
    std::string out = s;
    bool start      = true;
    for (char& c : out)
    {
        unsigned char u = static_cast<unsigned char>(c);
        c               = static_cast<char>(start ? std::toupper(u) : std::tolower(u));
        start           = std::isspace(u) != 0;
    }
    return out;
}
}  // namespace

// PORT: -[MicroWheelJackpotSlot initWithMonster:andIndex:withLevel:andGrowth:]  @ 0x001c3594
bool MicroWheelJackpotSlot::initWithMonsterAndIndexWithLevelAndGrowth(const std::string& monster0,
                                                                      int index1,
                                                                      int level2,
                                                                      int growth3)
{
    if (!Layer::init())
        return false;
    _monsterName  = monster0;
    _index        = index1;
    _myLevel      = level2;
    _myGrowth     = growth3;
    _usingIPad    = GameData::sharedData()->ipad();
    const float k = _usingIPad ? 2.0f : 1.0f;
    loadSlot();
    // A negative index is the single slot shown under a freshly hatched monster: it shows the element
    // icon where the jackpot slots show the portrait, and has no plate or quality title.
    if (_index < 0)
    {
        const ValueMap& monster = asMap(at(GameData::sharedData()->mobimon(), _monsterName));
        auto* icon =
            Sprite::create(nsformat("%@_ElementIcon.png", capitalizedString(objc::str(at(monster, "Element")))));
        icon->setPosition(Vec2(k * -55.0f, k * 6.0f));
        icon->setScale(0.4f);
        addChild(icon, 1000);
    }
    else
    {
        loadMonster();
    }
    loadStars();
    loadName();
    if (_index >= 0)
        loadPlate();
    loadElement();
    if (_index >= 0)
        loadCategory();
    loadLevelAndGrowth();
    return true;
}

// PORT: -[MicroWheelJackpotSlot onEnter]  @ 0x001c3844
void MicroWheelJackpotSlot::onEnter()
{
    ax::Layer::onEnter();
    return;
}

// PORT: -[MicroWheelJackpotSlot loadSlot]  @ 0x001c3870
void MicroWheelJackpotSlot::loadSlot()
{
    _slot = Sprite::create("MicroWheelJackpotSlot.png");
    _slot->setPosition(Vec2::ZERO);
    addChild(_slot, 2);
}

// PORT: -[MicroWheelJackpotSlot loadMonster]  @ 0x001c38e8
void MicroWheelJackpotSlot::loadMonster()
{
    const float k  = _usingIPad ? 2.0f : 1.0f;
    auto* portrait = Sprite::create(nsformat("WheelPortrait_%@.png", _monsterName));
    portrait->setAnchorPoint(Vec2(0.5f, 0.5f));
    portrait->setPosition(Vec2(k * -35.0f, k * 18.0f));
    portrait->setScale(0.85f);
    addChild(portrait, -1);
}

// PORT: -[MicroWheelJackpotSlot loadStars]  @ 0x001c39e0
void MicroWheelJackpotSlot::loadStars()
{
    const int k = _usingIPad ? 2 : 1;
    _stars      = mm::create<MicroWheelRatingStarsBar>([&](MicroWheelRatingStarsBar* o) {
        return o->initWithStars(static_cast<float>(GameData::sharedData()->starsForMicromon(_monsterName)));
    });
    _stars->setAnchorPoint(Vec2::ZERO);
    _stars->setPosition(Vec2(static_cast<float>(k * 29), static_cast<float>(k * 1)));
    _slot->addChild(_stars, 0);
}

// PORT: -[MicroWheelJackpotSlot loadName]  @ 0x001c3afc
void MicroWheelJackpotSlot::loadName()
{
    const float k = _usingIPad ? 2.0f : 1.0f;
    auto* label   = Label::createWithBMFont("KarnivoreBlack22.fnt", _monsterName);
    label->setAnchorPoint(Vec2::ZERO);
    label->setPosition(Vec2(k * 28.0f, k * 11.0f));
    _slot->addChild(label, 0);
    label->setScale(0.65f);
}

// PORT: -[MicroWheelJackpotSlot loadPlate]  @ 0x001c3bd8
void MicroWheelJackpotSlot::loadPlate()
{
    // Slots 0, 1 and 2 of the jackpot get plates 3, 2 and 1.
    const int k = _usingIPad ? 2 : 1;
    _plate      = Sprite::create(nsformat("MicroWheelJackpotPlate%d.png", 3 - _index));
    _plate->setAnchorPoint(Vec2::ZERO);
    _plate->setPosition(Vec2(static_cast<float>(k * -20), static_cast<float>(k * 11)));
    addChild(_plate, 0);
}

// PORT: -[MicroWheelJackpotSlot loadElement]  @ 0x001c3cc4
void MicroWheelJackpotSlot::loadElement()
{
    // Without a plate (negative index) the original messages nil and the icon is never shown.
    const float k           = _usingIPad ? 2.0f : 1.0f;
    const ValueMap& monster = asMap(at(GameData::sharedData()->mobimon(), _monsterName));
    auto* icon              = Sprite::create(nsformat("%@_ElementIcon.png", objc::str(at(monster, "Element"))));
    icon->setPosition(Vec2(k * 11.0f, k * 9.0f));
    icon->setScale(0.4f);
    if (_plate)
        _plate->addChild(icon, 0);
}

// PORT: -[MicroWheelJackpotSlot loadCategory]  @ 0x001c3df8
void MicroWheelJackpotSlot::loadCategory()
{
    const float k           = _usingIPad ? 2.0f : 1.0f;
    const ValueMap& monster = asMap(at(GameData::sharedData()->mobimon(), _monsterName));
    const Value& category   = at(monster, "Category");
    std::string key         = category.getType() == Value::Type::NONE ? "A" : objc::str(category);
    const ValueMap& titles  = asMap(at(GameData::sharedData()->wheelData(), "QualityTitles"));
    auto* label             = Label::createWithBMFont("KarnivoreBlack22.fnt", objc::str(at(titles, key)));
    label->setAnchorPoint(Vec2(0.5f, 0.0f));
    label->setPosition(Vec2(k * 110.0f, k * 25.0f));
    _slot->addChild(label, 0);
    label->setScale(0.65f);
}

// PORT: -[MicroWheelJackpotSlot loadLevelAndGrowth]  @ 0x001c3fa8
void MicroWheelJackpotSlot::loadLevelAndGrowth()
{
    const float k = _usingIPad ? 2.0f : 1.0f;
    auto* level   = Label::createWithBMFont("KarnivoreBlack22.fnt", nsformat("%d", _myLevel));
    level->setAnchorPoint(Vec2(0.5f, 0.0f));
    level->setPosition(Vec2(k * 107.0f, k * 11.0f));
    _slot->addChild(level, 0);
    level->setScale(0.7f);
    auto* growth = Label::createWithBMFont("KarnivoreBlack22.fnt", nsformat("%d", _myGrowth));
    growth->setAnchorPoint(Vec2(0.5f, 0.0f));
    growth->setPosition(Vec2(k * 137.0f, k * 11.0f));
    _slot->addChild(growth, 0);
    growth->setScale(0.7f);
}

}  // namespace mm
