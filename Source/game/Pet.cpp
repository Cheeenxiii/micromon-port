#include "game/Pet.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[Pet initWithFile:]  @ 0x001259f8
bool Pet::initWithFile(const std::string& file0)
{
    if (!Node::init())
        return false;
    _savedFile = lowercase(file0);
    loadPetWithFile(file0);
    schedule([this](float) { playSound(); }, 15.0f, "playSound");
    return true;
}

// PORT: -[Pet loadPetWithFile:]  @ 0x00125ab4
void Pet::loadPetWithFile(const std::string& file0)
{
    GameData* gd = GameData::sharedData();
    if (gd->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA4);  // cocos2d format 6
    std::string file        = at(asMap(at(asMap(at(gd->avatarsAndPetsInfo(), "Pets")), file0)), "File").asString();
    _savedFile              = lowercase(file0);
    SpriteCharacter* sprite = mm::create<SpriteCharacter>(
        [&](SpriteCharacter* o) { return o->initWithFileAndHorizontalMirrorAndDirection(file, true, "Down"); });
    setSprite(sprite);
    sprite->setPosition(Vec2(0.0f, -11.0f));
    addChild(sprite, 0);
    if (gd->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);  // cocos2d format 7
}

// PORT: -[Pet changedFile:]  @ 0x00125cc8
void Pet::changedFile(const std::string& file0)
{
    _savedFile = lowercase(file0);
}

// PORT: -[Pet executeMove:withDistance:]  @ 0x00125d38
void Pet::executeMoveWithDistance(const std::string& move0, float distance1)
{
    std::string dir = lowercase(move0);
    Vec2 p          = getPosition();
    if (dir == "right")
        setPosition(Vec2(p.x + distance1, p.y));
    else if (dir == "left")
        setPosition(Vec2(p.x - distance1, p.y));
    else if (dir == "up")
        setPosition(Vec2(p.x, p.y + distance1));
    else if (dir == "down")
        setPosition(Vec2(p.x, p.y - distance1));
    if (lowercase(move0) != "wait")
        sprite()->changeDirection(move0);
}

// PORT: -[Pet playSound]  @ 0x00125f58
void Pet::playSound()
{
    if (_savedFile == "pococo")
        Audio::shared().playEffect("cry_pococo.wav");
    else if (_savedFile == "beekip")
        Audio::shared().playEffect("cry_beekip.wav");
    else if (_savedFile == "crystoise")
        Audio::shared().playEffect("cry_crystoise.wav");
    Node* n = getParent();
    for (int i = 0; i < 3 && n; ++i)
        n = n->getParent();
    if (n)
        static_cast<Game*>(n)->monsterYellBubble();
}

// PORT: -[Pet removeBubble:]  @ 0x0012609c
void Pet::removeBubble(ax::Node* bubble0)
{
    if (bubble0)
        bubble0->removeFromParentAndCleanup(true);
}

}  // namespace mm
