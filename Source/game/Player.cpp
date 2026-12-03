#include "game/Player.h"

#include "core/Audio.h"
#include "game/Emotion.h"
#include "game/GameData.h"
#include "game/SpriteCharacter.h"

using namespace ax;

namespace mm
{
// PORT: -[Player init]  @ 0x000d4654
bool Player::init()
{
    if (!Node::init())
        return false;
    _stamina   = 100.0f;
    _rightFeet = false;
    _base      = Node::create();
    _base->setPosition(Vec2::ZERO);
    addChild(_base, 0);
    loadSprite();
    _usingIPad = false;  // the port always uses the iPhone layout
    return true;
}

// PORT: -[Player loadSprite]  @ 0x000d4764
void Player::loadSprite()
{
    unschedule("loadSprite");
    auto* gd = GameData::sharedData();
    if (gd->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA4);  // cocos2d format 6
    std::string direction;
    if (_sprite)
    {
        direction = _sprite->direction();
        _sprite->removeFromParentAndCleanup(true);
        _sprite = nullptr;
    }
    const auto& avatars   = asMap(at(gd->avatarsAndPetsInfo(), "Avatars"));
    std::string avatarKey = gd->usingVehicle() ? "Vehicle" : at(gd->playerData(), "CurrentAvatar").asString();
    std::string file      = at(asMap(at(avatars, avatarKey)), "File").asString();
    _sprite               = mm::create<SpriteCharacter>(
        [&](SpriteCharacter* s) { return s->initWithFileAndHorizontalMirrorAndDirection(file, true, "Down"); });
    if (_sprite)
    {
        _sprite->setPosition(Vec2::ZERO);
        _base->addChild(_sprite, 0);
        _sprite->changeDirection(direction.empty() ? "Down" : direction);
    }
    if (gd->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);  // cocos2d format 7
}

// PORT: -[Player changeDirection:]  @ 0x000d4a20
void Player::changeDirection(const std::string& direction0)
{
    if (_sprite)
        _sprite->changeDirection(direction0);
}

// PORT: -[Player getFrontRect]  @ 0x000d4a40
ax::Rect Player::getFrontRect()
{
    const float w          = _usingIPad ? 72.0f : 45.0f;
    const float h          = _usingIPad ? 100.0f : 50.0f;
    const float k          = _usingIPad ? 2.0f : 1.0f;
    const Vec2 p           = getPosition();
    const std::string& dir = _sprite->direction();
    if (dir == "Down")
    {
        float inset = _usingIPad ? 14.0f : 7.0f;
        return Rect((p.x - w * 0.5f) + inset, (p.y - h * 0.5f) - 4 * k, w - 14 * k, k);
    }
    if (dir == "Up")
    {
        float inset = _usingIPad ? 14.0f : 7.0f;
        return Rect((p.x - w * 0.5f) + inset, (p.y + h * 0.5f) - 12 * k, w - 14 * k, k);
    }
    if (dir == "Right")
        return Rect((p.x + w * 0.5f) - k, (p.y - h * 0.5f) + 2 * k, k, h - 19 * k);
    if (dir == "Left")
        return Rect((p.x - w * 0.5f) + k, (p.y - h * 0.5f) + 2 * k, k, h - 19 * k);
    return Rect();  // the original returns an uninitialised rect here
}

// PORT: -[Player getOppositeDirection]  @ 0x000d4d98
std::string Player::getOppositeDirection()
{
    std::string dir = lowercase(_sprite->direction());
    if (dir == "down")
        return "Up";
    if (dir == "right")
        return "Left";
    if (dir == "left")
        return "Right";
    if (dir == "up")
        return "Down";
    return "";
}

// PORT: -[Player displayEmotion:]  @ 0x000d4e78
void Player::displayEmotion(const std::string& emotion0)
{
    // Quirk kept: removes children tagged 25 (the Emotion itself is added with tag 1).
    auto children = getChildren();  // copy: removal mutates the list
    for (auto* child : children)
    {
        if (child->getTag() == 0x19)
            removeChild(child, true);
    }
    auto* emotion = mm::create<Emotion>([&](Emotion* e) { return e->initWithEmotion(emotion0); });
    emotion->setPosition(Vec2(0, 35.0f));
    emotion->setTag(1);
    addChild(emotion, 2);
}

// PORT: -[Player vehicleExplosion]  @ 0x000d4fe0
void Player::vehicleExplosion()
{
    Node* layer    = getParent()->getParent();
    Sprite* sprite = Sprite::create("VehicleExplosion.png");
    const Vec2 p   = getPosition();
    sprite->setPosition(Vec2(p.x + (_usingIPad ? 16.0f : 8.0f), p.y + (_usingIPad ? 80.0f : 40.0f)));
    layer->addChild(sprite, 100);
    sprite->setOpacity(0);
    sprite->runAction(Sequence::create(FadeIn::create(0.1f), FadeOut::create(0.35f),
                                       CallFuncN::create([this](Node* n) { killSprite(n); }), nullptr));
    Audio::shared().playEffect("Dynamite Explosion.wav");
}

// PORT: -[Player showGrassParticleWithIndex:]  @ 0x000d5204
void Player::showGrassParticleWithIndex(int index0)
{
    if (_particleSprite)
    {
        _particleSprite->removeFromParentAndCleanup(true);
        _particleSprite = nullptr;
    }
    _particleSprite = Sprite::create(nsformat("CanisterParticle%d.png", index0));
    _particleSprite->setPosition(Vec2(0, 18.0f));
    addChild(_particleSprite, 100);
    _particleSprite->setOpacity(0);
    _particleSprite->runAction(FadeIn::create(0.3f));
    _particleSprite->runAction(Sequence::create(JumpBy::create(0.3f, Vec2(0, 20.0f), 35.0f, 1), DelayTime::create(0.7f),
                                                FadeOut::create(0.3f),
                                                CallFunc::create([this] { killGrassParticleSprite(); }), nullptr));
    Audio::shared().playEffect("ScreenTap.wav");
}

// PORT: -[Player killSprite:]  @ 0x000d541c
void Player::killSprite(ax::Object* sprite0)
{
    static_cast<Node*>(sprite0)->removeFromParentAndCleanup(true);
}

// PORT: -[Player killGrassParticleSprite]  @ 0x000d5430
void Player::killGrassParticleSprite()
{
    if (_particleSprite)  // messaging nil is a no-op in the original
        _particleSprite->removeFromParentAndCleanup(true);
    _particleSprite = nullptr;
}

}  // namespace mm
