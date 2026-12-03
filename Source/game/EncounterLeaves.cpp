#include "game/EncounterLeaves.h"

#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[EncounterLeaves init]  @ 0x000e1ce8
bool EncounterLeaves::init()
{
    if (!Node::init())
        return false;
    _sprites.clear();
    return true;
}

// PORT: -[EncounterLeaves loadSprites]  @ 0x000e1d50
void EncounterLeaves::loadSprites()
{
    Game* game     = static_cast<Game*>(getParent());
    uint32_t count = randomUniform(5) + 6;
    for (uint32_t i = 0; i < count; ++i)
    {
        int ox       = (int)randomUniform(0x18) - 0xc;
        int oy       = (int)randomUniform(0x18) - 0xc;
        Sprite* leaf = Sprite::createWithSpriteFrameName("EncounterLeaf1.png");
        Vec2 p       = game->getPosition();
        leaf->setPosition(Vec2((float)ox + p.x, (float)oy + p.y));
        game->encounterLeavesBatch()->addChild(leaf, 0);
        float rot = (float)randomUniform(0x168);
        leaf->setRotation(rot);
        // NOTE: the lifted code shows the duration through an int conversion; taken here as the
        // plain float (r % 10) * 0.065 + 1.35.
        float dur = (float)((double)randomUniform(10) * 0.065 + 1.35);
        float dy  = (float)(-10 - (int)randomUniform(0x14));
        auto move = MoveBy::create(dur, Vec2(0.0f, dy));
        auto spin = RotateBy::create(dur, (float)(randomUniform(0x96) + 100));
        auto fade = Sequence::create(FadeOut::create(dur), CallFunc::create([this] { kill(); }), nullptr);
        leaf->runAction(move);
        leaf->runAction(spin);
        leaf->runAction(fade);
        _sprites.pushBack(leaf);
    }
}

// PORT: -[EncounterLeaves kill]  @ 0x000e2178
void EncounterLeaves::kill()
{
    Game* game = static_cast<Game*>(getParent());
    ax::Vector<Sprite*> copy;
    for (auto* s : _sprites)
        copy.pushBack(s);
    for (auto* s : copy)
    {
        _sprites.eraseObject(s);
        game->encounterLeavesBatch()->removeChild(s, true);
    }
    copy.clear();
    game->killEncounterLeaves(this);
}

}  // namespace mm
