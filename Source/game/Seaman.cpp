#include "game/Seaman.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[Seaman dealloc]  @ 0x001b571c
Seaman::~Seaman()
{
    // The scheduled selectors die with the node; the sprite frames loaded in init are released here.
    SpriteFrameCache::getInstance()->removeSpriteFramesFromFile("OceanSplashes.plist");
}

// PORT: -[Seaman init]  @ 0x001b4308
bool Seaman::init()
{
    if (!ax::Layer::init())
        return false;
    GameData::sharedData()->setTempBGMBeingPlayed("NewNaviaBGM.mp3");
    SpriteFrameCache::getInstance()->addSpriteFramesWithFile("OceanSplashes.plist");
    _batch = SpriteBatchNode::create("OceanSplashes.png");
    _batch->setPosition(Vec2::ZERO);
    _usingIPad = GameData::sharedData()->ipad();
    addChild(_batch, 10);
    loadOcean();
    loadBoat();
    loadWheel();
    spawnSmoke();
    schedule([this](float) { spawnSmoke(); }, 1.0f, "spawnSmoke");
    schedule([this](float) { spawnSplashes(); }, 0.1f, "spawnSplashes");
    playSound();
    schedule([this](float) { playSound(); }, 2.5f, "playSound");
    return true;
}

// PORT: -[Seaman loadOcean]  @ 0x001b44f4
void Seaman::loadOcean()
{
    Vector<SpriteFrame*> frames;
    for (int i = 1; i != 5; ++i)
    {
        auto* spr = Sprite::create(nsformat("SeamanOcean%d.png", i));
        auto* tex = spr->getTexture();
        Size size = spr->getContentSize();
        frames.pushBack(SpriteFrame::createWithTexture(tex, Rect(0.0f, 0.0f, size.width, size.height)));
    }
    auto* animate = Animate::create(Animation::createWithSpriteFrames(frames, 0.05f));
    _ocean        = Sprite::createWithSpriteFrame(frames.at(0));
    _ocean->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
    _ocean->runAction(RepeatForever::create(animate));
    addChild(_ocean, 0);
    _ocean->setOpacity(0);
    _ocean->runAction(FadeIn::create(0.4f));
    if (_usingIPad)
        _ocean->setScale(1.2f);
}

// PORT: -[Seaman loadBoat]  @ 0x001b480c
void Seaman::loadBoat()
{
    bool low = GameData::sharedData()->lowQualityMode();
    if (low)
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA4);  // 6
    _boat = Sprite::create("SeamanBoat.png");
    _boat->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
    addChild(_boat, 1);
    _boat->setOpacity(0);
    _boat->runAction(FadeIn::create(0.4f));
    if (GameData::sharedData()->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);  // 7
}

// PORT: -[Seaman loadWheel]  @ 0x001b49ec
void Seaman::loadWheel()
{
    if (GameData::sharedData()->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA4);  // 6
    _wheel = Sprite::create("SeamanWheel.png");
    int m  = _usingIPad ? 2 : 1;
    _wheel->setPosition(Vec2((float)(m * 0x3c), (float)(m * 0xf)));
    _boat->addChild(_wheel, 0);
    _wheel->runAction(RepeatForever::create(RotateBy::create(3.0f, 360.0f)));
    _wheel->setOpacity(0);
    _wheel->runAction(FadeIn::create(0.4f));
    if (GameData::sharedData()->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);  // 7
}

// PORT: -[Seaman spawnSmoke]  @ 0x001b4be4
void Seaman::spawnSmoke()
{
    auto* smoke = Sprite::create("SeamanSmoke.png");
    float x     = winSize().width * 0.5f - (_usingIPad ? 170.0f : 85.0f);
    float y     = winSize().height * 0.5f + (_usingIPad ? 40.0f : 20.0f);
    smoke->setPosition(Vec2(x, y));
    int m = _usingIPad ? 2 : 1;
    smoke->runAction(MoveBy::create(1.5f, Vec2((float)(m * -0x46), (float)(m * 0x32))));
    smoke->runAction(
        Sequence::create(FadeOut::create(1.3f), CallFuncN::create([this](Node* n) { killSmoke(n); }), nullptr));
    addChild(smoke, 100);
    smoke->setScale(0.1f);
    smoke->runAction(ScaleTo::create(0.75f, 1.5f));
}

// PORT: -[Seaman spawnSplashes]  @ 0x001b4e50
void Seaman::spawnSplashes()
{
    // Sequence of random draws follows the original order.
    for (int i = 0; i < 3; ++i)
    {
        auto* s = Sprite::createWithSpriteFrameName("OceanSplash.png");
        s->setOpacity((uint8_t)(randomUniform(0x50) + 100));
        s->setScale((float)randomUniform(10) * 0.05f + 0.4f);
        float cx = winSize().width * 0.5f;
        int m    = _usingIPad ? 2 : 1;
        int rx   = (int)randomUniform(m * 0x28);
        int ry   = (int)randomUniform(_usingIPad ? 20 : 10);
        int y    = m * 0x69 + ry + (_usingIPad ? 0x50 : 0);
        s->setPosition(Vec2(cx - (_usingIPad ? 80.0f : 40.0f) + (float)rx, (float)y));
        _batch->addChild(s, 0);
        float dur = (float)randomUniform(10) * 0.03f + 0.6f;
        s->runAction(JumpBy::create(dur, Vec2(_usingIPad ? -80.0f : -40.0f, 0.0f), _usingIPad ? 50.0f : 25.0f, 1));
        float fade = (float)randomUniform(10) * 0.015f + 0.4f;
        s->runAction(
            Sequence::create(FadeOut::create(fade), CallFuncN::create([this](Node* n) { killSmoke(n); }), nullptr));
    }
    for (int i = 0; i < 7; ++i)
    {
        auto* s = Sprite::createWithSpriteFrameName("OceanSplash.png");
        s->setOpacity((uint8_t)(randomUniform(0x50) + 100));
        s->setScale((float)randomUniform(5) * 0.05f + 0.35f);
        float cx = winSize().width * 0.5f;
        int m    = _usingIPad ? 2 : 1;
        int rx   = (int)randomUniform(m * 0xa0);
        int ry   = (int)randomUniform(_usingIPad ? 20 : 10);
        int y    = m * 0x73 + ry + (_usingIPad ? 0x50 : 0);
        s->setPosition(Vec2(cx - (_usingIPad ? 140.0f : 70.0f) + (float)rx, (float)y));
        _batch->addChild(s, 0);
        float dur = (float)randomUniform(10) * 0.1f + 1.6f;
        s->runAction(JumpBy::create(dur, Vec2(_usingIPad ? -400.0f : -200.0f, 0.0f), _usingIPad ? 60.0f : 30.0f, 2));
        float fade = (float)randomUniform(10) * 0.015f + 0.4f;
        s->runAction(
            Sequence::create(FadeOut::create(fade), CallFuncN::create([this](Node* n) { killSmoke(n); }), nullptr));
    }
}

// PORT: -[Seaman killSmoke:]  @ 0x001b5690
void Seaman::killSmoke(ax::Node* smoke0)
{
    smoke0->removeFromParentAndCleanup(true);
}

// PORT: -[Seaman playSound]  @ 0x001b56a4
void Seaman::playSound()
{
    Audio::shared().playEffect("ShipSound.mp3");
    int n = _timesSoundPlayed++;
    if (n < 1)
        return;
    unschedule("playSound");
}

}  // namespace mm
