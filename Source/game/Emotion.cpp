#include "game/Emotion.h"

using namespace ax;

namespace mm
{
// PORT: -[Emotion initWithEmotion:]  @ 0x000bfa70
bool Emotion::initWithEmotion(const std::string& emotion0)
{
    if (!Node::init())
        return false;
    loadSprite(emotion0);
    schedule([this](float) { finish(); }, 2.2f, "finish");
    return true;
}

// PORT: -[Emotion loadSprite:]  @ 0x000bfae0
void Emotion::loadSprite(const std::string& sprite0)
{
    const char* file;
    if (lowercase(sprite0) == "happy")
        file = "Emotion_Happy.png";
    else if (lowercase(sprite0) == "suspicion")
        file = "Emotion_Suspicion.png";
    else if (lowercase(sprite0) == "cry")
        file = "Emotion_Cry.png";
    else if (lowercase(sprite0) == "confusion")
        file = "Emotion_Confusion.png";
    else if (lowercase(sprite0) == "surprise")
        file = "Emotion_Surprise.png";
    else if (lowercase(sprite0) == "talk")
        file = "Bubble_Talking.png";
    else
        file = "";  // original: [CCSprite spriteWithFile:@""] -> nil, so nothing is shown
    _sprite = Sprite::create(file);
    if (!_sprite)  // ObjC messages to nil were no-ops
        return;
    _sprite->setPosition(Vec2::ZERO);
    auto* up   = MoveBy::create(0.1f, Vec2(0.0f, 4.0f));
    auto* down = MoveBy::create(0.1f, Vec2(0.0f, -4.0f));
    _sprite->runAction(RepeatForever::create(Sequence::create(up, down, nullptr)));
    addChild(_sprite, 0);
}

// PORT: -[Emotion finish]  @ 0x000bfd2c
void Emotion::finish()
{
    if (_sprite)
        removeChild(_sprite, true);
    _sprite = nullptr;
    removeFromParentAndCleanup(true);
}

}  // namespace mm
