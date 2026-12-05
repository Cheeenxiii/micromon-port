#include "game/Selida.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[Selida initWithData:]  @ 0x00148798
bool Selida::initWithData(ax::ValueMap& data0)
{
    if (!ax::Layer::init())
        return false;
    loadBackground();
    loadMicromonWithData(data0);
    loadNameWithData(data0);
    loadTypeWithData(data0);
    loadLevelWithData(data0);
    loadHPWithData(data0);
    loadStaminaWithData(data0);
    loadMovePoolWithData(data0);
    loadStatsWithData(data0);
    loadExperienceWithData(data0);
    return true;
}

// PORT: -[Selida loadBackground]  @ 0x00148894
void Selida::loadBackground()
{
    _dialog = Sprite::create("SelidaBG.png");
    _dialog->setPosition(Vec2::ZERO);
    addChild(_dialog, 0);
}

// PORT: -[Selida loadMicromonWithData:]  @ 0x0014890c
void Selida::loadMicromonWithData(ax::ValueMap& data0)
{
    auto* monster =
        mm::create<PROBattleMonster>([&](PROBattleMonster* o) { return o->initWithDataAndDirection(data0, "Front"); });
    monster->sprite()->setPosition(Vec2(75.0f, 50.0f));
    monster->sprite()->setAnchorPoint(Vec2(0.5f, 0.0f));
    monster->sprite()->setScale(0.58f);
    monster->playIdleAnimation();
    _dialog->addChild(monster, 0);
}

// PORT: -[Selida loadNameWithData:]  @ 0x00148a08
void Selida::loadNameWithData(ax::ValueMap& data0)
{
    _dialog->addChild(
        labelWithStringAndFontAndSizeAtPosition(objc::str(at(data0, "Name")), "Arial", 15.0f, Vec2(150.0f, 200.0f)));
}

// PORT: -[Selida loadTypeWithData:]  @ 0x00148a94
void Selida::loadTypeWithData(ax::ValueMap& data0)
{
    const Value& species = at(GameData::sharedData()->mobimon(), objc::str(at(data0, "Name")));
    _dialog->addChild(labelWithStringAndFontAndSizeAtPosition(objc::str(at(asMap(species), "Element")), "Arial", 15.0f,
                                                              Vec2(150.0f, 180.0f)));
}

// PORT: -[Selida loadLevelWithData:]  @ 0x00148b6c
void Selida::loadLevelWithData(ax::ValueMap& data0)
{
    const ax::ValueMap& stats = asMap(at(data0, "Stats"));
    _dialog->addChild(labelWithStringAndFontAndSizeAtPosition(nsformat("Level: %d", objc::intValue(at(stats, "LEVEL"))),
                                                              "Arial", 15.0f, Vec2(150.0f, 160.0f)));
}

// PORT: -[Selida loadHPWithData:]  @ 0x00148c48
void Selida::loadHPWithData(ax::ValueMap& data0)
{
    const ax::ValueMap& stats = asMap(at(data0, "Stats"));
    _dialog->addChild(labelWithStringAndFontAndSizeAtPosition(
        nsformat("HP: %d / %d", objc::intValue(at(stats, "HP")), objc::intValue(at(stats, "MAXHP"))), "Arial", 15.0f,
        Vec2(150.0f, 140.0f)));
}

// PORT: -[Selida loadStaminaWithData:]  @ 0x00148d50
void Selida::loadStaminaWithData(ax::ValueMap& data0)
{
    const ax::ValueMap& stats = asMap(at(data0, "Stats"));
    _dialog->addChild(labelWithStringAndFontAndSizeAtPosition(
        nsformat("STA: %d / %d", objc::intValue(at(stats, "EP")), objc::intValue(at(stats, "MAXEP"))), "Arial", 15.0f,
        Vec2(150.0f, 120.0f)));
}

// PORT: -[Selida loadMovePoolWithData:]  @ 0x00148e58
void Selida::loadMovePoolWithData(ax::ValueMap& data0)
{
    _dialog->addChild(labelWithStringAndFontAndSizeAtPosition("MOVE POOL", "Arial", 15.0f, Vec2(150.0f, 100.0f)));
    const ax::ValueVector& skills = asList(at(data0, "Skills"));
    float y                       = 80.0f;
    for (size_t i = 0; i < skills.size(); ++i)
    {
        _dialog->addChild(
            labelWithStringAndFontAndSizeAtPosition(objc::str(skills[i]), "Arial", 12.0f, Vec2(165.0f, y)));
        y -= 20.0f;
    }
}

// PORT: -[Selida loadStatsWithData:]  @ 0x00148fa4
void Selida::loadStatsWithData(ax::ValueMap& data0)
{
    _dialog->addChild(labelWithStringAndFontAndSizeAtPosition("STATS", "Arial", 15.0f, Vec2(20.0f, 85.0f)));
    const ax::ValueMap& stats = asMap(at(data0, "Stats"));
    _dialog->addChild(labelWithStringAndFontAndSizeAtPosition(nsformat("Attack: +%d", objc::intValue(at(stats, "ATK"))),
                                                              "Arial", 12.0f, Vec2(20.0f, 65.0f)));
    _dialog->addChild(labelWithStringAndFontAndSizeAtPosition(
        nsformat("Defense: +%d", objc::intValue(at(stats, "DEF"))), "Arial", 12.0f, Vec2(20.0f, 50.0f)));
    _dialog->addChild(labelWithStringAndFontAndSizeAtPosition(nsformat("Speed: +%d", objc::intValue(at(stats, "AGI"))),
                                                              "Arial", 12.0f, Vec2(20.0f, 35.0f)));
    _dialog->addChild(labelWithStringAndFontAndSizeAtPosition(
        nsformat("Growth: +%d%%", objc::intValue(at(stats, "GROWTH"))), "Arial", 12.0f, Vec2(20.0f, 20.0f)));
}

// PORT: -[Selida loadExperienceWithData:]  @ 0x00149260
void Selida::loadExperienceWithData(ax::ValueMap& data0)
{
    // Empty in the original.
}

// PORT: -[Selida labelWithString:andFont:andSize:atPosition:]  @ 0x00149264
ax::Label* Selida::labelWithStringAndFontAndSizeAtPosition(const std::string& string0,
                                                           const std::string& font1,
                                                           float size2,
                                                           const ax::Vec2& position3)
{
    auto* label = Label::createWithSystemFont(string0, font1, size2);
    label->setAnchorPoint(Vec2(0.0f, 0.5f));
    label->setPosition(position3);
    return label;
}

}  // namespace mm
