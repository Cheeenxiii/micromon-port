#include "game/AlbumHatch.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[AlbumHatch initWithMonsterData:andSentToParty:andAlbum:]  @ 0x000663a0
bool AlbumHatch::initWithMonsterDataAndSentToPartyAndAlbum(ax::ValueMap& data0, bool party1, Album* album2)
{
    if (!Layer::init())
        return false;
    // setIsTouchEnabled:YES
    auto* touches           = EventListenerTouchAllAtOnce::create();
    touches->onTouchesEnded = [this](const std::vector<ax::Touch*>& t, ax::Event* e) { ccTouchesEndedWithEvent(t, e); };
    getEventDispatcher()->addEventListenerWithSceneGraphPriority(touches, this);

    _album            = album2;
    _canQuit          = false;
    _data             = &data0;
    _usingIPad        = GameData::sharedData()->ipad();
    const float scale = _usingIPad ? 2.0f : 1.0f;

    _bg = Sprite::create("AlbumHatch.png");
    _bg->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
    addChild(_bg, 0);

    auto* monster =
        mm::create<PROBattleMonster>([&](PROBattleMonster* o) { return o->initWithDataAndDirection(data0, "Front"); });
    monster->setPosition(Vec2::ZERO);
    monster->sprite()->setPosition(Vec2::ZERO);
    const Value& phonePosition = at(monster->getCoreData(), "PhonePosition");
    if (phonePosition.getType() != Value::Type::NONE)
    {
        const std::vector<std::string> parts = split(objc::str(phonePosition), ",");
        const float x                        = parts.size() > 0 ? objc::floatValue(parts[0]) : 0.0f;
        const float y                        = parts.size() > 1 ? objc::floatValue(parts[1]) : 0.0f;
        monster->setPosition(Vec2(x * scale, y * scale));
    }
    monster->setScale(0.6f);

    // The sprite is placed inside the hatch's frame; the offsets differ per screen layout.
    Vec2 offset;
    if (GameData::sharedData()->iphone5())
        offset = Vec2(90.0f, 15.0f);
    else if (_usingIPad)
        offset = Vec2(330.0f, 70.0f);
    else
        offset = Vec2(145.0f, 35.0f);
    monster->setPosition(monster->getPosition() + offset);
    // Gelee's picture sits off-center.
    if (lowercase(objc::str(at(monster->getInstanceData(), "Name"))) == "gelee")
        monster->setPosition(monster->getPosition() + Vec2(-40.0f, -10.0f));
    _bg->addChild(monster, 100);

    // The window pops open.
    _bg->setScale(0.01f);
    _bg->runAction(Sequence::create(ScaleTo::create(0.18f, 1.35f), ScaleTo::create(0.05f, 1.0f), nullptr));

    const Size bgSize = _bg->getContentSize();

    auto* congratulations = Label::createWithBMFont("KarnivoreBlack22.fnt", "Congratulations!");
    congratulations->setAnchorPoint(Vec2(0.5f, 0.5f));
    congratulations->setPosition(Vec2(bgSize.width * 0.5f, _usingIPad ? 120.0f : 60.0f));
    _bg->addChild(congratulations, 100);

    const std::string name = objc::str(at(data0, "Name"));
    auto* received         = Label::createWithBMFont("KarnivoreBlack22.fnt", nsformat("You received a %@!", name));
    received->setAnchorPoint(Vec2(0.5f, 0.5f));
    received->setPosition(Vec2(bgSize.width * 0.5f, _usingIPad ? 80.0f : 40.0f));
    _bg->addChild(received, 100);

    auto* sentTo =
        Label::createWithBMFont("KarnivoreBlack22.fnt", party1 ? nsformat("%@ has been sent to your party.", name)
                                                               : nsformat("%@ has been sent to your hatchery.", name));
    sentTo->setAnchorPoint(Vec2(0.5f, 0.5f));
    sentTo->setPosition(Vec2(bgSize.width * 0.5f, _usingIPad ? 40.0f : 20.0f));
    _bg->addChild(sentTo, 100);

    sentTo->setScale(0.7f);
    received->setScale(0.75f);
    congratulations->setScale(0.75f);

    const ValueMap& stats = asMap(at(monster->getInstanceData(), "Stats"));
    auto* level =
        Label::createWithBMFont("KarnivoreBlack22.fnt", nsformat("lvl. %d", objc::intValue(at(stats, "LEVEL"))));
    level->setAnchorPoint(Vec2(0.0f, 1.0f));
    level->setPosition(Vec2(10.0f, bgSize.height - 10.0f));
    _bg->addChild(level, 100);

    auto* growth =
        Label::createWithBMFont("KarnivoreBlack22.fnt", nsformat("DR. %d", objc::intValue(at(stats, "GROWTH"))));
    growth->setAnchorPoint(Vec2(0.0f, 1.0f));
    growth->setPosition(Vec2(10.0f, bgSize.height - 25.0f));
    _bg->addChild(growth, 100);

    // Taps are ignored for a second so the window can't be dismissed by accident.
    schedule([this](float) { allowQuit(); }, 1.0f, "allowQuit");
    return true;
}

// PORT: -[AlbumHatch allowQuit]  @ 0x00066ec8
void AlbumHatch::allowQuit()
{
    unschedule("allowQuit");
    _canQuit = true;
}

// PORT: -[AlbumHatch ccTouchesEnded:withEvent:]  @ 0x00066f00
void AlbumHatch::ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0, ax::Event* event1)
{
    if (!_canQuit)
        return;
    _canQuit = false;
    _bg->runAction(ScaleTo::create(0.1f, 0.01f));
    _album->schedule([album = _album](float) { album->closeHatch(); }, 0.5f, "closeHatch");
}

}  // namespace mm
