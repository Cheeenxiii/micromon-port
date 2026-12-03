#include "game/Grass.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[Grass initWithFile:]  @ 0x000d5998
bool Grass::initWithFile(const std::string& file0)
{
    if (!Node::init())
        return false;
    _mobID = -1;
    _sprites.clear();
    _glowingSprites.clear();
    _randomWait = (float)((double)randomUniform(7) * 0.15);
    _vibrating = false;
    _glowing = false;
    _sleeping = false;
    _sleepBatch = nullptr;
    _glowBatch = nullptr;
    _file = file0.empty() ? std::string("zacate_aera_1.png") : file0;
    _items.clear();
    return true;
}

// PORT: -[Grass loadSpriteWithShadow:]  @ 0x000d5b20
void Grass::loadSpriteWithShadow(bool shadow0)
{
    _shadow = shadow0;
    Game* game = static_cast<Game*>(getParent());
    Sprite* sprite = Sprite::createWithSpriteFrameName(_file);
    Vec2 p = getPosition();
    Size cs = sprite->getContentSize();
    sprite->setPosition(Vec2(p.x, p.y - cs.height * 0.5f));
    game->grassesBatchBottom()->addChild(sprite, 1);
    _sprites.pushBack(sprite);
    sprite->setTag(1);
    // Original passes (CGPoint)0x3f000000, i.e. x = 0.5, y = 0.
    sprite->setAnchorPoint(Vec2(0.5f, 0.0f));
}

// PORT: -[Grass updateFromPlayerPosition:]  @ 0x000d5c8c
void Grass::updateFromPlayerPosition(const ax::Vec2& position0)
{
    float limit = position0.y + -13.0f;
    Game* game = static_cast<Game*>(getParent());
    float y = getPositionY();
    // Keep a copy: reparenting does not change _sprites, but be safe.
    for (auto* s : _sprites)
    {
        if (s->getTag() < 5)
        {
            s->retain();
            s->removeFromParentAndCleanup(false);
            if (y <= limit)
                game->grassesBatchTop()->addChild(s, 1);
            else
                game->grassesBatchBottom()->addChild(s, 1);
            s->release();
        }
    }
}

// PORT: -[Grass vibrate]  @ 0x000d5eb8
void Grass::vibrate()
{
    _vibrating = true;
    unschedule("vibrate");
    resetAnimation();
    for (auto* s : _sprites)
    {
        s->runAction(Sequence::create(DelayTime::create(_randomWait),
                                      CallFuncN::create([this](Node* n) { vibrateAnimation(n); }),
                                      nullptr));
    }
}

// PORT: -[Grass still]  @ 0x000d6058
void Grass::still()
{
    _vibrating = false;
    unschedule("still");
    resetAnimation();
    for (auto* s : _sprites)
    {
        s->runAction(Sequence::create(DelayTime::create(_randomWait),
                                      CallFuncN::create([this](Node* n) { stillAnimation(n); }),
                                      nullptr));
    }
}

// PORT: -[Grass fix]  @ 0x000d61f8
void Grass::fix()
{
    for (auto* s : _sprites)
    {
        float skew = s->getSkewX();
        if (10.0f <= skew || s->getSkewX() <= -10.0f)
        {
            s->stopAllActions();
            s->setSkewX(0.0f);
            // The lifted code selects "setToWake" (not "still") when not vibrating; kept as is.
            if (!_vibrating)
                setToWake();
            else
                vibrate();
        }
    }
}

// PORT: -[Grass stopActions]
// PORT-AUTO: tools/codegen/transpile.py (review)
void Grass::stopActions()
{
  return;
}

// PORT: -[Grass resumeActions]
// PORT-AUTO: tools/codegen/transpile.py (review)
void Grass::resumeActions()
{
  return;
}

// PORT: -[Grass resetSkew]  @ 0x000d6374
void Grass::resetSkew()
{
    for (auto* s : _sprites)
    {
        s->stopAllActions();
        s->runAction(SkewTo::create(0.5f, 0.0f, 0.0f));
        s->setScale(1.0f);
    }
}

// PORT: -[Grass stillAnimation:]  @ 0x000d6490
void Grass::stillAnimation(ax::Node* animation0)
{
    animation0->runAction(RepeatForever::create(Sequence::create(
        SkewBy::create(1.4f, 6.5f, 0.0f), SkewBy::create(2.8f, -13.0f, 0.0f),
        SkewBy::create(1.4f, 6.5f, 0.0f), nullptr)));
}

// PORT: -[Grass vibrateAnimation:]  @ 0x000d656c
void Grass::vibrateAnimation(ax::Node* animation0)
{
    animation0->runAction(RepeatForever::create(Sequence::create(
        Repeat::create(Sequence::create(SkewBy::create(0.035f, 4.5f, 0.0f),
                                        SkewBy::create(0.07f, -9.0f, 0.0f),
                                        SkewBy::create(0.035f, 4.5f, 0.0f), nullptr),
                       6),
        DelayTime::create(0.5f), nullptr)));
}

// PORT: -[Grass resetAnimation]  @ 0x000d66a8
void Grass::resetAnimation()
{
    for (auto* s : _sprites)
    {
        s->stopAllActions();
        int tag = s->getTag();
        s->setScale(1.0f);
        Vec2 sp;
        if (tag < 5)
        {
            sp = getPosition();
        }
        else
        {
            s->setPosition(getPosition());
            Vec2 q = s->getPosition();
            sp = Vec2(q.x + 7.0f, q.y + 3.0f);
        }
        s->setPosition(sp);
        if (tag == 4)
        {
            Vec2 q = s->getPosition();
            s->setPosition(Vec2(q.x, q.y - 1.0f));
        }
        // The final placement overrides all of the above (as in the original).
        Vec2 p = getPosition();
        s->setPosition(Vec2(p.x, p.y - s->getContentSize().height * 0.5f));
    }
}

// PORT: -[Grass sleep]  @ 0x000d692c
void Grass::sleep()
{
    ax::Vector<Sprite*> copy;
    for (auto* s : _sprites)
        copy.pushBack(s);
    for (auto* s : copy)
    {
        _sprites.eraseObject(s);
        s->removeFromParentAndCleanup(true);
    }
    copy.clear();
}

// PORT: -[Grass wake]  @ 0x000d6aec
void Grass::wake()
{
    loadSpriteWithShadow(false);
    if (!_vibrating)
        still();
    else
        vibrate();
}

// PORT: -[Grass glow]  @ 0x000d6b38
void Grass::glow()
{
    _glowing = true;
    if (_glowBatch == nullptr)
    {
        Game* game = static_cast<Game*>(getParent());
        _glowBatch = SpriteBatchNode::create("GrassGlowTexture.png");
        game->interactiveLayer()->addChild(_glowBatch, 1000);
    }
    schedule([this](float) { spawnGlows(); }, 0.12f, "spawnGlows");
}

// PORT: -[Grass unglow]
// PORT-AUTO: tools/codegen/transpile.py (review)
void Grass::unglow()
{
  _glowing = 0;
  this->unschedule("spawnGlows");
  return;
}

// PORT: -[Grass spawnGlows]  @ 0x000d6c1c
void Grass::spawnGlows()
{
    if (!_glowing)
        return;
    Vec2 sp = _sprites.empty() ? Vec2::ZERO : _sprites.at(0)->getPosition();
    uint32_t r = randomUniform(20);
    randomUniform(1);  // the original draws a second, unused random number
    float off = (float)r;
    uint32_t i = 0;
    uint32_t n;
    do
    {
        Sprite* g = Sprite::createWithSpriteFrameName("GrassGlow.png");
        g->setPosition(Vec2(off + (sp.x + -5.0f), sp.y + 10.0f));
        _glowBatch->addChild(g, 0);
        g->runAction(Sequence::create(FadeOut::create(0.5f),
                                      CallFuncN::create([this](Node* n) { killGlow(n); }), nullptr));
        g->runAction(MoveBy::create(0.7f, Vec2(0.0f, 30.0f)));
        n = randomUniform(3) + 1;
        ++i;
    } while (i < n);
}

// PORT: -[Grass giveItems:]  @ 0x000d6e48
void Grass::giveItems(const ax::ValueVector& items0)
{
    _items.clear();
    _items.insert(_items.end(), items0.begin(), items0.end());
}

// PORT: -[Grass getRandomItem]  @ 0x000d6e88
std::string Grass::getRandomItem()
{
    if (_items.empty())
        return "";
    return at(_items, randomUniform((uint32_t)_items.size())).asString();
}

// PORT: -[Grass setToSleep]  @ 0x000d6ef8
void Grass::setToSleep()
{
    if (_sleepBatch == nullptr)
    {
        Game* game = static_cast<Game*>(getParent());
        _sleepBatch = SpriteBatchNode::create("GrassSleepingTexture.png");
        game->interactiveLayer()->addChild(_sleepBatch, 1000);
    }
    _sleeping = true;
    schedule([this](float) { spawnSleep(); }, 1.15f, "spawnSleep");
}

// PORT: -[Grass setToWake]
// PORT-AUTO: tools/codegen/transpile.py (review)
void Grass::setToWake()
{
  _sleeping = 0;
  this->unschedule("spawnSleep");
  return;
}

// PORT: -[Grass spawnSleep]  @ 0x000d6fdc
void Grass::spawnSleep()
{
    Sprite* z = Sprite::createWithSpriteFrameName("GrassSleeping.png");
    Vec2 pos(-5.0f, 15.0f);
    if (!_sprites.empty())
    {
        Vec2 p = _sprites.at(0)->getPosition();
        pos = Vec2(p.x + -5.0f, p.y + 15.0f);
    }
    z->setPosition(pos);
    _sleepBatch->addChild(z, 0);
    z->runAction(Sequence::create(FadeOut::create(1.7f),
                                  CallFuncN::create([this](Node* n) { killSleep(n); }), nullptr));
    float height = GameData::sharedData()->ipad() ? 34.0f : 17.0f;
    z->runAction(JumpBy::create(1.5f, Vec2(20.0f, 30.0f), height, 1));
    z->setScale(0.0f);
    z->runAction(ScaleTo::create(1.5f, 0.7f));
}

// PORT: -[Grass killSleep:]  @ 0x000d721c
void Grass::killSleep(ax::Node* sleep0)
{
    if (_sleepBatch)
        _sleepBatch->removeChild(sleep0, true);
}

// PORT: -[Grass killGlow:]  @ 0x000d723c
void Grass::killGlow(ax::Node* glow0)
{
    if (_glowBatch)
        _glowBatch->removeChild(glow0, true);
}

// PORT: -[Grass width]  @ 0x000d725c
int Grass::width()
{
    if (_sprites.empty())
        return 0;
    return (int)_sprites.at(0)->getContentSize().width;
}

// PORT: -[Grass height]  @ 0x000d72b4
int Grass::height()
{
    if (_sprites.empty())
        return 0;
    return (int)_sprites.at(0)->getContentSize().height;
}

// PORT: -[Grass hasItems]
// PORT-AUTO: tools/codegen/transpile.py (review)
bool Grass::hasItems()
{
  auto IVar1 = mm::objc::count(_items);
  return IVar1 != 0;
}

// PORT: -[Grass setMonsterName:]  @ 0x000d7338
void Grass::setMonsterName(const std::string& name0)
{
    _monsterName = name0;
}

// PORT: -[Grass touchedByPlayer]
// PORT-AUTO: tools/codegen/transpile.py (review)
void Grass::touchedByPlayer()
{
  return;
}

// PORT: -[Grass getMonsterName]
// PORT-AUTO: tools/codegen/transpile.py (review)
std::string Grass::getMonsterName()
{
  return _monsterName;
}

}  // namespace mm
