#include "game/Bubble.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[Bubble initWithType:]
// PORT-AUTO
bool Bubble::initWithType(const std::string& type0)
{
    if (!ax::Node::init())
        return false;
    {
        _type = type0;
        this->loadSprite();
    }
    return true;
}

// PORT: -[Bubble getSprite]
// PORT-AUTO
ax::Sprite* Bubble::getSprite()
{
    return _sprite;
}

// PORT: -[Bubble loadSprite]  @ 0x000e478c
void Bubble::loadSprite()
{
    if (_type == "Talk")
    {
        ax::SpriteFrameCache::getInstance()->addSpriteFramesWithFile("BubbleTalk.plist");
        ax::Vector<ax::SpriteFrame*> frames;
        for (int i = 1; i != 4; ++i)
            frames.pushBack(ax::SpriteFrameCache::getInstance()->getSpriteFrameByName(nsformat("BubbleTalk%d.png", i)));
        auto action = ax::Animate::create(ax::Animation::createWithSpriteFrames(frames, 0.37f));
        _sprite     = ax::Sprite::createWithSpriteFrameName("BubbleTalk1.png");
        _sprite->setPosition(Vec2::ZERO);
        addChild(_sprite, 0);
        _sprite->runAction(ax::RepeatForever::create(action));
    }
    else if (_type == "Door")
    {
        ax::SpriteFrameCache::getInstance()->addSpriteFramesWithFile("BubbleDoor.plist");
        ax::Vector<ax::SpriteFrame*> frames;
        for (int i = 1; i != 4; ++i)
            frames.pushBack(ax::SpriteFrameCache::getInstance()->getSpriteFrameByName(nsformat("BubbleDoor%d.png", i)));
        auto action = ax::Animate::create(ax::Animation::createWithSpriteFrames(frames, 0.37f));
        _sprite     = ax::Sprite::createWithSpriteFrameName("BubbleDoor1.png");
        _sprite->setPosition(Vec2::ZERO);
        addChild(_sprite, 0);
        _sprite->runAction(ax::RepeatForever::create(action));
    }
    else if (_type == "Question")
    {
        _sprite = ax::Sprite::create("emo_question_1.png");
        _sprite->setPosition(Vec2::ZERO);
        addChild(_sprite, 0);
    }
    else if (_type == "Surprise")
    {
        _sprite = ax::Sprite::create("ExclamationMark.png");
        _sprite->setPosition(Vec2::ZERO);
        addChild(_sprite, 0);
        _sprite->runAction(ax::RepeatForever::create(ax::Sequence::create(
            ax::MoveBy::create(0.017f, Vec2(8.0f, 0.0f)), ax::MoveBy::create(0.032f, Vec2(-16.0f, 0.0f)),
            ax::MoveBy::create(0.017f, Vec2(8.0f, 0.0f)), ax::DelayTime::create(0.02f), nullptr)));
    }
    else if (_type == "Exclamation")
    {
        _sprite = ax::Sprite::create("emo_exclamation_1.png");
        _sprite->setPosition(Vec2::ZERO);
        addChild(_sprite, 0);
    }
    else if (_type == "NothingFound")
    {
        _sprite = ax::Sprite::create("BubbleNothingFound.png");
        _sprite->setPosition(Vec2::ZERO);
        addChild(_sprite, 0);
        _sprite->runAction(ax::Sequence::create(ax::DelayTime::create(0.35f), ax::FadeOut::create(0.4f), nullptr));
    }
    else if (_type == "Surprised")
    {
        _sprite = ax::Sprite::create("Bubble_Surprise.png");
        _sprite->setPosition(Vec2::ZERO);
        addChild(_sprite, 0);
        _sprite->runAction(ax::Sequence::create(ax::DelayTime::create(1.5f), ax::FadeOut::create(0.3f),
                                                ax::CallFunc::create([this] { kill(); }), nullptr));
    }
    else if (_type == "Confused")
    {
        _sprite = ax::Sprite::create("Bubble_Confused.png");
        _sprite->setPosition(Vec2::ZERO);
        addChild(_sprite, 0);
        _sprite->runAction(ax::Sequence::create(ax::DelayTime::create(1.5f), ax::FadeOut::create(0.3f),
                                                ax::CallFunc::create([this] { kill(); }), nullptr));
    }
    // (The original has a second, unreachable "Talk" branch using Bubble_Talking.png.)
}

// PORT: -[Bubble kill]  @ 0x000e5098
void Bubble::kill()
{
    removeChild(_sprite, true);
    removeFromParentAndCleanup(true);
}

}  // namespace mm
