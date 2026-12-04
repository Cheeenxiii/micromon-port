#include "game/MLinkerPartyInfo.h"

#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
namespace
{
const ValueMap& monsterInfo(const ValueMap& data)
{
    return asMap(at(GameData::sharedData()->mobimon(), at(data, "Name").asString()));
}

const ValueMap& stats(const ValueMap& data)
{
    return asMap(at(data, "Stats"));
}
}  // namespace

// PORT: -[MLinkerPartyInfo initWithData:]  @ 0x00188390
bool MLinkerPartyInfo::initWithData(ax::ValueMap& data0)
{
    if (!ax::Layer::init())
        return false;
    _data      = &data0;
    _usingIPad = GameData::sharedData()->ipad();
    loadDialog();
    loadMonster();
    loadInfo();
    loadOverlay();
    loadBars();
    loadStats();
    loadSkills();
    return true;
}

// PORT: -[MLinkerPartyInfo onEnter]  @ 0x001884a8
void MLinkerPartyInfo::onEnter()
{
    ax::Layer::onEnter();
    auto* party = getParent();
    if (auto* linker = party ? dynamic_cast<MLinker*>(party->getParent()) : nullptr)
        linker->setComment("Micromon information.");
}

// PORT: -[MLinkerPartyInfo loadDialog]  @ 0x0018854c
void MLinkerPartyInfo::loadDialog()
{
    _dialog = Sprite::create("MLinkerPartyInfoDialog.png");
    _dialog->setPosition(Vec2(winSize().width * 0.5f - (_usingIPad ? 60.0f : 30.0f),
                              winSize().height * 0.5f - (_usingIPad ? 16.0f : 8.0f)));
    addChild(_dialog, 0);
}

// PORT: -[MLinkerPartyInfo loadMonster]  @ 0x001886a0
void MLinkerPartyInfo::loadMonster()
{
    auto* gd      = GameData::sharedData();
    auto* monster = new PROBattleMonster();
    if (!monster->initWithDataAndDirection(*_data, "Front"))
    {
        delete monster;
        return;
    }
    // The sprite outlives the monster that created it.
    Sprite* sprite = monster->sprite();
    AX_SAFE_RETAIN(sprite);
    if (!gd->ultraLowQualityMode())
    {
        sprite->setAnchorPoint(Vec2::ZERO);
        sprite->setScale(0.45f);
    }
    else
    {
        // Without animation frames the still sprite breathes by stretching.
        sprite->stopAllActions();
        sprite->setScale(0.45f);
        sprite->runAction(RepeatForever::create(
            Sequence::create(ScaleTo::create(0.5f, 0.45f, 0.46f), ScaleTo::create(0.8f, 0.45f, 0.45f), nullptr)));
        sprite->setAnchorPoint(Vec2::ZERO);
    }
    const Value& phone = at(monster->getCoreData(), "PhonePosition");
    if (phone.getType() != Value::Type::NONE)
    {
        const std::vector<std::string> parts = split(phone.asString(), ",");
        const float x                        = objc::floatValue(parts.size() > 0 ? parts[0] : std::string());
        const float y                        = objc::floatValue(parts.size() > 1 ? parts[1] : std::string());
        const double s                       = _usingIPad ? 2.0 : 1.0;
        sprite->setPosition(Vec2(static_cast<float>(-150.0 * s + static_cast<double>(x) * 1.5 * s),
                                 static_cast<float>(30.0 * s + static_cast<double>(y) * 0.6 * s)));
    }
    monster->release();
    _dialog->addChild(sprite, 0);
    sprite->release();

    // A monster that evolves by level shows the level on a tag in the corner.
    const ValueMap& info = monsterInfo(*_data);
    if (info.find("Evolution") != info.end())
    {
        const std::string evolution = objc::str(at(info, "Evolution"));
        if (!evolution.empty())
        {
            const std::vector<std::string> parts = split(evolution, ",");
            if (parts.size() == 2)
            {
                const int level = objc::intValue(parts[1]);
                if (level > 0)
                {
                    auto* tag = Label::createWithBMFont("EvolutionTagFont.fnt",
                                                        replaceAll(nsformat("EVOLVES AT LVL. %d", level), "0", "O"));
                    tag->setAnchorPoint(Vec2(0.0f, 1.0f));
                    tag->setPosition(Vec2(_usingIPad ? 36.0f : 18.0f,
                                          _dialog->getContentSize().height - (_usingIPad ? 46.0f : 23.0f)));
                    _dialog->addChild(tag, 10);
                }
            }
        }
    }
}

// PORT: -[MLinkerPartyInfo loadInfo]  @ 0x00188da8
void MLinkerPartyInfo::loadInfo()
{
    const float s = _usingIPad ? 2.0f : 1.0f;

    auto* nickname = Label::createWithBMFont("KarnivoreBlack22.fnt", at(*_data, "Nickname").asString());
    nickname->setScale(0.7f);
    nickname->setAnchorPoint(Vec2::ZERO);
    nickname->setPosition(Vec2(205.0f * s, 219.0f * s));
    _dialog->addChild(nickname, 0);

    auto* level =
        Label::createWithBMFont("Karnivore24.fnt", nsformat("%d", objc::intValue(at(stats(*_data), "LEVEL"))));
    level->setScale(0.7f);
    level->setAnchorPoint(Vec2::ZERO);
    level->setPosition(Vec2(205.0f * s, 207.0f * s));
    _dialog->addChild(level, 0);

    auto* element = Label::createWithBMFont("KarnivoreBlack22.fnt", objc::str(at(monsterInfo(*_data), "Element")));
    element->setScale(0.7f);
    element->setAnchorPoint(Vec2::ZERO);
    element->setPosition(Vec2(205.0f * s, 194.0f * s));
    _dialog->addChild(element, 0);

    auto* exp = Label::createWithBMFont("Karnivore24.fnt", nsformat("%d / %d", objc::intValue(at(stats(*_data), "EXP")),
                                                                    objc::intValue(at(stats(*_data), "NEXTEXP"))));
    exp->setScale(0.7f);
    exp->setAnchorPoint(Vec2(0.5f, 0.0f));
    exp->setPosition(Vec2(64.0f * s, 7.0f * s));
    _dialog->addChild(exp, 0);
}

// PORT: -[MLinkerPartyInfo loadOverlay]  @ 0x00189180
void MLinkerPartyInfo::loadOverlay()
{
    const float s = _usingIPad ? 2.0f : 1.0f;

    auto* overlay = Sprite::create("MLinkerPartyInfoDialogOverlay.png");
    overlay->setAnchorPoint(Vec2(1.0f, 0.0f));
    overlay->setPosition(Vec2(140.0f * s, 135.0f * s));
    _dialog->addChild(overlay, 1000);

    auto* name = Label::createWithBMFont("KarnivoreBlack22.fnt", at(*_data, "Name").asString());
    name->setAnchorPoint(Vec2::ZERO);
    name->setPosition(Vec2(5.0f * s, 90.0f * s));
    overlay->addChild(name, 0);

    auto* icon = Sprite::create(nsformat("%@_ElementIcon.png", objc::str(at(monsterInfo(*_data), "Element"))));
    icon->setPosition(Vec2(104.0f * s, 22.0f * s));
    icon->setScale(0.65f);
    overlay->addChild(icon, 0);
}

// PORT: -[MLinkerPartyInfo loadBars]  @ 0x00189400
void MLinkerPartyInfo::loadBars()
{
    const float s = _usingIPad ? 2.0f : 1.0f;
    // The stroke sits slightly below and left of the bar it frames.
    const Vec2 strokeOffset(8.0f * s, 4.0f * s);

    const int maxHp = objc::intValue(at(stats(*_data), "MAXHP"));
    const int hp    = objc::intValue(at(stats(*_data), "HP"));
    auto* hpBar     = mm::create<PROBar>([&](PROBar* o) {
        return o->initWithFileAndMaxAndCurrent("MLinkerPartyInfoDialogHPBar.png", static_cast<float>(maxHp),
                                                   static_cast<float>(hp));
    });
    hpBar->setPosition(Vec2(static_cast<float>(s * 165.5), 168.0f * s));
    _dialog->addChild(hpBar, 0x14);
    const double hpPercent = static_cast<double>(hp) * (100.0 / static_cast<double>(maxHp));
    if (hpPercent > 60.0)
        hpBar->bar()->setColor(Color3B(0, 255, 0));
    else
        hpBar->bar()->setColor(!(hpPercent > 30.0) ? Color3B(255, 0, 0) : Color3B(255, 255, 0));
    auto* hpLabel = Label::createWithBMFont("Karnivore24.fnt", nsformat("%d / %d", hp, maxHp));
    hpLabel->setAnchorPoint(Vec2::ZERO);
    hpLabel->setPosition(Vec2(198.0f * s, 172.0f * s));
    _dialog->addChild(hpLabel, 0x14);
    auto* hpStroke = Sprite::create("MLinkerPartyInfoDialogBarStroke.png");
    hpStroke->setAnchorPoint(Vec2::ZERO);
    hpStroke->setPosition(hpBar->getPosition() - strokeOffset);
    _dialog->addChild(hpStroke, 0x19);

    const int maxEp = objc::intValue(at(stats(*_data), "MAXEP"));
    const int ep    = objc::intValue(at(stats(*_data), "EP"));
    auto* epBar     = mm::create<PROBar>([&](PROBar* o) {
        return o->initWithFileAndMaxAndCurrent("MLinkerPartyInfoDialogEPBar.png", static_cast<float>(maxEp),
                                                   static_cast<float>(ep));
    });
    epBar->setPosition(Vec2(static_cast<float>(s * 165.5), 137.0f * s));
    _dialog->addChild(epBar, 0x14);
    auto* epLabel = Label::createWithBMFont("Karnivore24.fnt", nsformat("%d / %d", ep, maxEp));
    epLabel->setAnchorPoint(Vec2::ZERO);
    epLabel->setPosition(Vec2(198.0f * s, 141.0f * s));
    _dialog->addChild(epLabel, 0x14);
    auto* epStroke = Sprite::create("MLinkerPartyInfoDialogBarStroke.png");
    epStroke->setAnchorPoint(Vec2::ZERO);
    epStroke->setPosition(epBar->getPosition() - strokeOffset);
    _dialog->addChild(epStroke, 0x19);

    const int nextExp = objc::intValue(at(stats(*_data), "NEXTEXP"));
    const int exp     = objc::intValue(at(stats(*_data), "EXP"));
    auto* expBar      = mm::create<PROBar>([&](PROBar* o) {
        return o->initWithFileAndMaxAndCurrent("MLinkerPartyInfoDialogEXPBar.png", static_cast<float>(nextExp),
                                                    static_cast<float>(exp));
    });
    expBar->setPosition(Vec2(120.0f * s, 13.0f * s));
    _dialog->addChild(expBar, 0x14);
}

// PORT: -[MLinkerPartyInfo loadStats]  @ 0x00189b1c
void MLinkerPartyInfo::loadStats()
{
    const float s = _usingIPad ? 2.0f : 1.0f;
    const float x = 274.0f * s;

    auto addStat = [&](const std::string& text, float y) {
        auto* label = Label::createWithBMFont("Karnivore24.fnt", text);
        label->setAnchorPoint(Vec2::ZERO);
        label->setPosition(Vec2(x, y * s));
        _dialog->addChild(label, 0);
    };
    addStat(nsformat("%d", objc::intValue(at(stats(*_data), "ATK"))), 80.0f);
    addStat(nsformat("%d", objc::intValue(at(stats(*_data), "DEF"))), 65.0f);
    addStat(nsformat("%d", objc::intValue(at(stats(*_data), "AGI"))), 50.0f);
    addStat(nsformat("%.0f", static_cast<double>(objc::floatValue(at(stats(*_data), "GROWTH")))), 35.0f);
}

// PORT: -[MLinkerPartyInfo loadSkills]  @ 0x00189e70
void MLinkerPartyInfo::loadSkills()
{
    auto* gd      = GameData::sharedData();
    const int s   = _usingIPad ? 2 : 1;
    const Size sz = Sprite::create("MLinkerPartyInfoDialogEmptySkillSlot.png")->getContentSize();
    // The slot size is truncated to whole points before the grid is laid out.
    const int slotW = static_cast<int>(sz.width);
    const int slotH = static_cast<int>(sz.height);

    const ValueVector& skills = asList(at(*_data, "Skills"));
    for (int row = 0; row < 2; ++row)
    {
        for (int col = 0; col < 2; ++col)
        {
            Sprite* slot;
            const size_t index = static_cast<size_t>(row * 2 + col);
            if (index < skills.size())
            {
                slot = Sprite::create(at(asMap(at(gd->skillsData(), at(skills, index).asString())), "Icon").asString());
                slot->setScale(0.75f);
            }
            else
            {
                slot = Sprite::create("MLinkerPartyInfoDialogEmptySkillSlot.png");
            }
            const int x = (slotW + s * 12) * col + s * 0x2f;
            const int y = s * 0x5a - (slotH + s * 8) * row;
            slot->setPosition(Vec2(static_cast<float>(x), static_cast<float>(y)));
            _dialog->addChild(slot, 10);
        }
    }

    Sprite* passive;
    if (objc::length(at(*_data, "PassiveSkill")) == 0)
    {
        passive = Sprite::create("MLinkerPartyInfoDialogEmptySkillSlot.png");
    }
    else
    {
        passive = Sprite::create(
            at(asMap(at(gd->passiveSkillsData(), at(*_data, "PassiveSkill").asString())), "Icon").asString());
        passive->setScale(0.5f);
    }
    if (!_usingIPad)
        passive->setPosition(Vec2(gd->iphone5() ? 239.0f : 195.0f, 95.0f));
    else
        passive->setPosition(Vec2(422.0f, 253.0f));
    addChild(passive, 0x14);
}

}  // namespace mm
