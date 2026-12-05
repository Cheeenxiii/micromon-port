#include "game/FogTerrain.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
namespace
{
// Fog tag: 0 for fog above y = 160, 1 for fog at or below it (updateFogsZ re-adds fog when it crosses).
int tagForHeight(const ax::Sprite* fog)
{
    return fog->getPositionY() > 160.0f ? 0 : 1;
}

// A 0.2-step scale between 3.0 and 4.8.
float randomFogScale()
{
    return static_cast<float>(static_cast<double>(randomUniform(10)) * 0.2 + 3.0);
}

// The anchor is (0.5, 0): the original passes only the x component of the CGPoint.
const ax::Vec2 kFogAnchor(0.5f, 0.0f);
}  // namespace

// PORT: -[FogTerrain init]  @ 0x001a2cf0
bool FogTerrain::init()
{
    if (!ax::Layer::init())
        return false;
    _fogs.clear();
    return true;
}

// PORT: -[FogTerrain onEnter]  @ 0x001a2d54
void FogTerrain::onEnter()
{
    ax::Layer::onEnter();
    spawnInitialFogs();
    updateFogsZ();
    schedule([this](float) { updateWind(); }, 0.05f, "updateWind");
}

// PORT: -[FogTerrain spawnInitialFogs]  @ 0x001a2dd0
void FogTerrain::spawnInitialFogs()
{
    // A grid of 3 rows (90 apart) by 3 columns (130 apart)...
    for (int row = 0; row < 3; ++row)
    {
        for (int x = 0; x != 0x186; x += 0x82)
        {
            auto* fog = spriteWithFrameName("Fog1.png");
            fog->setPosition(Vec2(static_cast<float>(x), static_cast<float>(row * 0x5a)));
            fog->setOpacity(static_cast<uint8_t>(randomUniform(120) + 30));
            fog->setScale(randomFogScale());
            fog->setAnchorPoint(kFogAnchor);
            _fogs.pushBack(fog);
            fog->setTag(tagForHeight(fog));
            bottomBatch()->addChild(fog, 0);
        }
    }
    // ...plus two fogs at random places.
    for (int i = 0; i < 2; ++i)
    {
        auto* fog = spriteWithFrameName("Fog1.png");
        fog->setPosition(Vec2(static_cast<float>(randomUniform(480)), static_cast<float>(randomUniform(320))));
        fog->setOpacity(static_cast<uint8_t>(randomUniform(60) + 60));
        fog->setScale(randomFogScale());
        fog->setAnchorPoint(kFogAnchor);
        _fogs.pushBack(fog);
        fog->setTag(tagForHeight(fog));
        bottomBatch()->addChild(fog, 0);
    }
}

// PORT: -[FogTerrain updateFogsZ]  @ 0x001a3114
void FogTerrain::updateFogsZ()
{
    for (auto* fog : _fogs)
    {
        // A fog whose tag no longer matches its height is moved to the end of the batch so that it is
        // drawn over the others, and its tag flips.
        const bool above = fog->getPositionY() > 160.0f;
        if (fog->getTag() == 0 ? !above : above)
        {
            fog->removeFromParentAndCleanup(true);
            bottomBatch()->addChild(fog, 0);
            fog->setTag(fog->getTag() == 0 ? 1 : 0);
        }
    }
}

// PORT: -[FogTerrain updateWind]  @ 0x001a32c8
void FogTerrain::updateWind()
{
    // The wind pushes every fog 1.5 points to the right; fog that has fully left the screen (left edge past
    // x = 480) is replaced by a new one at the left side.
    ax::Vector<Sprite*> gone;
    for (auto* fog : _fogs)
    {
        fog->setPosition(Vec2(fog->getPositionX() + 1.5f, fog->getPositionY()));
        if (fog->getPositionX() + fog->getContentSize().width * fog->getScale() * -0.5f > 480.0f)
            gone.pushBack(fog);
    }
    for (auto* old : gone)
    {
        const float y = old->getPositionY();
        old->removeFromParentAndCleanup(true);
        _fogs.eraseObject(old);
        auto* fog = spriteWithFrameName("Fog1.png");
        fog->setPosition(Vec2(static_cast<float>(static_cast<int>(randomUniform(20)) - 10), y));
        fog->setOpacity(0);
        fog->setScale(randomFogScale());
        fog->runAction(FadeTo::create(0.5f, static_cast<uint8_t>(randomUniform(60) + 60)));
        fog->setAnchorPoint(kFogAnchor);
        _fogs.pushBack(fog);
        bottomBatch()->addChild(fog, 0);
        fog->setTag(tagForHeight(fog));
    }
}

// PORT: -[FogTerrain moveBy:]  @ 0x001a37b8
void FogTerrain::moveBy(const ax::Vec2& by0)
{
    // Moves all fog by the given amount (the map scrolls). Fog that leaves the screen is replaced by a new
    // one on the opposite side. Quirk kept: the side is decided by the last fog that left, and applies to all
    // fogs replaced in this call (the original keeps it in a single variable that is not reset per fog).
    ax::Vector<Sprite*> gone;
    int side = 0;
    for (auto* fog : _fogs)
    {
        fog->setPosition(Vec2(fog->getPositionX() + by0.x, fog->getPositionY() + by0.y));
        const float x     = fog->getPositionX();
        const float y     = fog->getPositionY();
        const Size size   = fog->getContentSize();
        const float scale = fog->getScale();
        if (x + size.width * scale * -0.5f > 480.0f)
        {
            gone.pushBack(fog);
            side = 6;  // left edge past the right of the screen
        }
        else if (x + size.width * scale * 0.5f < 0.0f)
        {
            gone.pushBack(fog);
            side = 4;  // right edge past the left of the screen
        }
        else if (y > 320.0f)
        {
            gone.pushBack(fog);
            side = 8;  // above the screen
        }
        else if (y + size.height * scale < 0.0f)
        {
            gone.pushBack(fog);
            side = 2;  // below the screen
        }
    }
    for (auto* old : gone)
    {
        const float x = old->getPositionX() + -40.0f;
        const float y = old->getPositionY() + -60.0f;
        old->removeFromParentAndCleanup(true);
        _fogs.eraseObject(old);
        auto* fog = spriteWithFrameName("Fog1.png");
        switch (side)
        {
        case 2:
            fog->setPosition(Vec2(x, static_cast<float>(randomUniform(50) + 240)));
            break;
        case 4:
            fog->setPosition(Vec2(450.0f, y + static_cast<float>(randomUniform(120))));
            break;
        case 6:
            fog->setPosition(Vec2(30.0f, y + static_cast<float>(randomUniform(120))));
            break;
        case 8:
            fog->setPosition(Vec2(x, static_cast<float>(randomUniform(30))));
            break;
        default:
            break;  // no position is set: the fog starts at the origin
        }
        fog->setOpacity(0);
        fog->setScale(randomFogScale());
        fog->runAction(FadeTo::create(0.5f, static_cast<uint8_t>(randomUniform(60) + 60)));
        fog->setAnchorPoint(kFogAnchor);
        _fogs.pushBack(fog);
        bottomBatch()->addChild(fog, 0);
        fog->setTag(tagForHeight(fog));
    }
}

// PORT: -[FogTerrain topBatch]  @ 0x001a3eb4
ax::SpriteBatchNode* FogTerrain::topBatch()
{
    auto* game = dynamic_cast<Game*>(getParent());
    return game ? game->topFogTerrain() : nullptr;
}

// PORT: -[FogTerrain bottomBatch]  @ 0x001a3edc
ax::SpriteBatchNode* FogTerrain::bottomBatch()
{
    auto* game = dynamic_cast<Game*>(getParent());
    return game ? game->bottomFogTerrain() : nullptr;
}

}  // namespace mm
