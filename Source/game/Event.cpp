#include "game/Event.h"

#include "game/Emotion.h"
#include "game/GameData.h"
#include "game/SpriteCharacter.h"
#include "game/Sunburst.h"

using namespace ax;

namespace mm
{
Event::~Event()
{
    // The original retained glitterBatchNode in loadFlowerGlitter and never
    // released it (no -dealloc); balance it here.
    AX_SAFE_RELEASE(_glitterBatchNode);
}

// PORT: -[Event initWithInfo:]  @ 0x000b9970
bool Event::initWithInfo(const ax::ValueMap& info0)
{
    if (!Node::init())
        return false;

    _glitterBatchNode         = nullptr;
    _eventData                = info0;
    _actionIndex              = 0;
    _tempGotPuzzleFloorSwitch = false;
    _upperLayer               = true;
    _questSignal              = nullptr;
    // Original: usingIPad = [[GameData sharedData] ipad]. The port always uses
    // the iPhone layout.
    _usingIPad = false;

    if (!at(_eventData, "_actions").isNull())
    {
        std::string actions = at(_eventData, "_actions").asString();
        if (actions == "ChipFragment1" || actions == "ChipFragment2" || actions == "ChipFragment3" ||
            actions == "ChipFragment4" || actions == "Device" || actions == "Badge" || actions == "Pass")
        {
            setSun(mm::create<Sunburst>([&](Sunburst* s) { return s->initWithScaling(0.3f); }));
            Sunburst* sun = this->sun();
            double x      = _usingIPad ? -24.0 : -12.0;
            double extra  = 0.0;
            if (actions == "Device" || actions == "Badge" || actions == "Pass")
                extra = _usingIPad ? 19.0 : 9.5;
            float y = _usingIPad ? 6.0f : 3.0f;
            if (sun)
            {
                sun->setPosition(Vec2((float)(x + extra), y));
                addChild(this->sun(), -10);
            }
        }
    }

    loadGraphic();
    loadPosition();

    ValueVector directions;
    if (info0.find("_playerDirections") != info0.end())
    {
        for (const auto& part : split(at(info0, "_playerDirections").asString(), ","))
        {
            // lowercaseString + stringByTrimmingCharactersInSet:whitespaceCharacterSet
            std::string d = lowercase(part);
            const char* ws = " \t\n\r\v\f";
            size_t b       = d.find_first_not_of(ws);
            size_t e       = d.find_last_not_of(ws);
            d              = (b == std::string::npos) ? std::string() : d.substr(b, e - b + 1);

            // The player must face the opposite way of the listed direction.
            std::string out;
            if (d == "up")
                out = "down";
            else if (d == "down")
                out = "up";
            else if (d == "right")
                out = "left";
            else if (d == "left")
                out = "right";
            else
                out = d;
            directions.push_back(Value(out));
        }
    }

    if (isLetrero())
    {
        if (_eventData.find("_examine") == _eventData.end())
        {
            directions.clear();
            directions.push_back(Value("up"));
        }
    }

    _talkable = false;
    if (info0.find("_talkable") != info0.end())
        _talkable = isYes(at(info0, "_talkable"));

    setPossibleTriggerDirections(directions);

    _overridingZ = 0;
    if (!at(info0, "_z").isNull())
        _overridingZ = at(info0, "_z").asInt();

    if (!at(_eventData, "_actions").isNull())
    {
        std::string actions = at(_eventData, "_actions").asString();
        if (actions == "Flower1" || actions == "Flower2" || actions == "Flower3" || actions == "Flower4")
            loadFlowerGlitter();
    }
    return true;
}

// PORT: -[Event loadGraphic]  @ 0x000ba128
void Event::loadGraphic()
{
    // cocos2d 1.x pixel formats: 6 = RGBA4444, 7 = RGB5A1 (the low quality default).
    if (GameData::sharedData()->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA4);

    if (!at(_eventData, "_npc").isNull())
    {
        loadNPCSpriteWithFile(at(_eventData, "_npc").asString());
    }
    else
    {
        if (at(_eventData, "_sprite").isNull())
            return;  // quirk kept: in low quality mode this leaves the default format at RGBA4444
        loadNormalSpriteWithFile(at(_eventData, "_sprite").asString());
    }

    if (!GameData::sharedData()->lowQualityMode())
        return;
    Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);
}

// PORT: -[Event loadNPCSpriteWithFile:]  @ 0x000ba254
void Event::loadNPCSpriteWithFile(const std::string& file0)
{
    std::string suffix;
    if (!at(_eventData, "_suffix").isNull())
        suffix = at(_eventData, "_suffix").asString();
    else
        suffix = "";

    std::string direction = at(_eventData, "_direction").asString();
    _npc                  = mm::create<SpriteCharacter>([&](SpriteCharacter* s) {
        return s->initWithFileAndHorizontalMirrorAndDirectionWithAnimationSuffix(file0, true, direction, suffix);
    });
    if (!_npc)
        return;
    _npc->setPosition(Vec2::ZERO);
    addChild(_npc, 0);  // the parent keeps it alive (original: alloc + addChild + release)

    if (!at(_eventData, "_flipX").isNull())
    {
        if (isYes(at(_eventData, "_flipX")) && _npc->sprite())
            _npc->sprite()->setFlippedX(true);
    }

    if (at(_eventData, "_opacity").isNull())
        return;
    if (_npc->sprite())
        _npc->sprite()->setOpacity((uint8_t)(unsigned int)at(_eventData, "_opacity").asFloat());
}

// PORT: -[Event loadNormalSpriteWithFile:]  @ 0x000ba44c
void Event::loadNormalSpriteWithFile(const std::string& file0)
{
    _sprite = Sprite::create(file0);
    if (!_sprite)
        return;
    _sprite->setPosition(Vec2::ZERO);
    addChild(_sprite, 0);

    if (!at(_eventData, "_flipX").isNull())
    {
        if (isYes(at(_eventData, "_flipX")))
            _sprite->setFlippedX(true);
    }

    if (!at(_eventData, "_opacity").isNull())
    {
        uint8_t opacity = (uint8_t)(unsigned int)at(_eventData, "_opacity").asFloat();
        _sprite->setOpacity(opacity);
        if (_sun)
        {
            if (auto* base = dynamic_cast<Node*>(sun()->getBase()))
            {
                for (auto* child : base->getChildren())
                    child->setOpacity(opacity);
            }
            AXLOGD("-[Event loadNormalSpriteWithFile:] SUN FROM {}", (void*)this);
        }
    }
}

// PORT: -[Event loadPosition]  @ 0x000ba6a4
void Event::loadPosition()
{
    // The original scaled the TMX pixel coordinates by 0.5 (and by 2 again on
    // iPad). Axmol already gives the object x/y in points with a bottom-left
    // origin, so they are used as is.
    float x = at(_eventData, "x").asFloat();
    float y = at(_eventData, "y").asFloat();

    if (_npc)
    {
        Sprite* s = _npc->sprite();
        x += s ? s->getTextureRect().size.width * 0.5f : 0.0f;
        y += s ? s->getTextureRect().size.height * 0.5f : 0.0f;
    }
    else
    {
        if (!_sprite)
        {
            setPosition(Vec2(x, y));
            return;
        }
        x += _sprite->getContentSize().width * 0.5f;
        y += _sprite->getContentSize().height * 0.5f;
    }
    setPosition(Vec2(x, y));
}

// PORT: -[Event setNPCDirection:]  @ 0x000ba870
void Event::setNPCDirection(const std::string& direction0)
{
    if (!_npc)
        return;
    _npc->changeDirection(direction0);
}

// PORT: -[Event getCollisionRect]  @ 0x000ba894
ax::Rect Event::getCollisionRect()
{
    if (_npc)
    {
        const Vec2& p = getPosition();
        if (!_usingIPad)
            return Rect(p.x - 15.0f, p.y - 20.0f, 30.0f, 40.0f);
        return Rect(p.x - 30.0f, p.y - 40.0f, 60.0f, 80.0f);
    }
    if (!_sprite)
        return Rect::ZERO;

    const Vec2& p = getPosition();
    Size cs       = _sprite->getContentSize();
    float side    = _usingIPad ? 64.0f : 32.0f;
    return Rect(p.x - cs.width * 0.5f, p.y - cs.height * 0.5f, side, side);
}

// PORT: -[Event refreshQuestSignal]  @ 0x000baacc
void Event::refreshQuestSignal()
{
    const ValueMap& signals = GameData::sharedData()->eventQuestSignalData();
    const Value& actions    = at(_eventData, "_actions");
    if (actions.isNull())
        return;  // objectForKey:nil -> nil
    const Value& signalValue = at(signals, actions.asString());
    if (signalValue.isNull())
        return;
    std::string signal = signalValue.asString();

    if (!getParent() || !getParent()->getParent())
        return;
    Node* grandParent = getParent()->getParent();

    if (grandParent->getChildren().contains(_questSignal))
    {
        _questSignal->removeFromParentAndCleanup(true);
        _questSignal = nullptr;
    }

    if (lowercase(signal) == "none" || signal.empty())
        return;

    std::string file;
    int tag;
    if (signal == "Question")
    {
        file = "World_Question.png";
        tag  = 10;
    }
    else
    {
        file = "World_Exclamation.png";
        tag  = 20;
    }
    _questSignal = Sprite::create(file);
    if (!_questSignal)
        return;

    const Vec2& p = getPosition();
    float x       = p.x - (_usingIPad ? 30.0f : 15.0f);
    float y       = p.y + (_usingIPad ? 100.0f : 50.0f);
    _questSignal->setPosition(Vec2(x, y));

    auto* up   = MoveBy::create(0.18f, Vec2(0.0f, _usingIPad ? 14.0f : 7.0f));
    auto* down = MoveBy::create(0.18f, Vec2(0.0f, _usingIPad ? -14.0f : -7.0f));
    auto* wait = DelayTime::create(0.4f);
    _questSignal->runAction(RepeatForever::create(Sequence::create(up, down, wait, nullptr)));
    _questSignal->setTag(tag);
    _questSignal->setScale(0.9f);
    grandParent->addChild(_questSignal, 100);
}

// PORT: -[Event displayEmotion:]  @ 0x000bafb4
void Event::displayEmotion(const std::string& emotion0)
{
    if (!_npc)
        return;

    // Remove the previous emotion (tag 1). Iterate over a copy: removing while
    // enumerating the live CCArray would just skip the next child.
    Vector<Node*> children = getChildren();
    for (auto* child : children)
    {
        if (child->getTag() == 1)
            removeChild(child, true);
    }

    auto* emotion = mm::create<Emotion>([&](Emotion* e) { return e->initWithEmotion(emotion0); });
    if (!emotion)
        return;
    int unit = _usingIPad ? 2 : 1;
    emotion->setPosition(Vec2((float)((unit | (unit << 3)) << 1), (float)(unit * 35)));  // (18, 35)
    emotion->setTag(1);
    addChild(emotion, 2);
}

// PORT: -[Event saveTempPosition]  @ 0x000bb164
void Event::saveTempPosition()
{
    _tempPosition = getPosition();
}

// PORT: -[Event returnToTempPosition]  @ 0x000bb1a8
void Event::returnToTempPosition()
{
    setPosition(Vec2(_tempPosition.x, _tempPosition.y));
}

// PORT: -[Event updateZPosition:]  @ 0x000bb1cc
void Event::updateZPosition(int position0)
{
    if (_overridingZ == 0)
    {
        int z;
        if (getPosition().y <= (float)position0)
        {
            if (_upperLayer)
                return;
            _upperLayer = true;
            z           = 5;
        }
        else
        {
            if (!_upperLayer)
                return;
            _upperLayer = false;
            z           = -5;
        }
        if (getParent())
            getParent()->reorderChild(this, z);
    }
    else if (!_upperLayer)
    {
        if (getParent())
            getParent()->reorderChild(this, _overridingZ);
        _upperLayer = true;
    }
}

// PORT: -[Event canTriggerWithDirection:]  @ 0x000bb2b8
bool Event::canTriggerWithDirection(const std::string& direction0)
{
    if (_possibleTriggerDirections.empty())
        return true;
    std::string d = lowercase(direction0);
    for (const auto& v : _possibleTriggerDirections)
    {
        if (v.asString() == d)
            return true;
    }
    return false;
}

// PORT: -[Event isLetrero]  @ 0x000bb318
bool Event::isLetrero()
{
    std::string actions = at(_eventData, "_actions").asString();
    if (actions.size() <= 2)
        return false;

    // "Letrero" / "Examine" followed by a 1 to 3 character suffix.
    if (actions[0] == 'L')
    {
        for (int i = 1; i < 4; i++)
        {
            if (actions.substr(0, actions.size() - i) == "Letrero")
                return true;
        }
    }
    if (actions[0] != 'E')
        return false;
    for (int i = 1; i < 4; i++)
    {
        if (actions.substr(0, actions.size() - i) == "Examine")
            return true;
    }
    return false;
}

// PORT: -[Event isTalkable]  @ 0x000bb4c0
bool Event::isTalkable()
{
    return _talkable;
}

// PORT: -[Event loadFlowerGlitter]  @ 0x000bb4d0
void Event::loadFlowerGlitter()
{
    SpriteFrameCache::getInstance()->addSpriteFramesWithFile("FlowerGlitter.plist");
    AX_SAFE_RELEASE(_glitterBatchNode);
    _glitterBatchNode = SpriteBatchNode::create("FlowerGlitter.png");
    _glitterBatchNode->setPosition(Vec2::ZERO);
    addChild(_glitterBatchNode, 1000);
    AX_SAFE_RETAIN(_glitterBatchNode);
    schedule([this](float) { spawnRandomFlowerGlitter(); }, 0.3f, "spawnRandomFlowerGlitter");
}

// PORT: -[Event spawnRandomFlowerGlitter]  @ 0x000bb5b8
void Event::spawnRandomFlowerGlitter()
{
    for (int i = 2; i != 0; i--)
    {
        int x = (int)randomUniform(16) - 8;  // (arc4random() & 0xf) - 8
        int y = (int)randomUniform(16) - 8;
        spawnFlowerGlitterAt(Vec2((float)x, (float)y));
    }
}

// PORT: -[Event spawnFlowerGlitterAt:]  @ 0x000bb610
void Event::spawnFlowerGlitterAt(const ax::Vec2& at0)
{
    // (arc4random() & 3) + 1
    auto* glitter = Sprite::createWithSpriteFrameName(nsformat("FlowerGlitter%d.png", (int)randomUniform(4) + 1));
    if (!glitter)
        return;
    glitter->setPosition(at0);
    _glitterBatchNode->addChild(glitter, 0);
    glitter->runAction(Sequence::create(FadeOut::create(0.35f),
                                        CallFuncN::create([this](Node* n) { killGlitter(n); }), nullptr));
    glitter->setScale((float)((double)randomUniform(3) * 0.1 + 0.2));
}

// PORT: -[Event killGlitter:]  @ 0x000bb7a0
void Event::killGlitter(ax::Object* glitter0)
{
    if (auto* node = dynamic_cast<Node*>(glitter0))
        node->removeFromParentAndCleanup(true);
}

}  // namespace mm
