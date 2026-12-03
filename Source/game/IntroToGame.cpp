#include "game/IntroToGame.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace
{
// [CCTexture2D setDefaultAlphaPixelFormat:n] with the cocos2d 1.x enum (1 = RGBA8888, 6 = RGBA4444, 7 = RGB5A1).
void setPixelFormat(int n)
{
    Texture2D::setDefaultAlphaPixelFormat(n == 1 ? backend::PixelFormat::RGBA8
                                                 : (n == 6 ? backend::PixelFormat::RGBA4 : backend::PixelFormat::RGB5A1));
}
Vec2 center()
{
    return Vec2(mm::winSize().width * 0.5f, mm::winSize().height * 0.5f);
}
}  // namespace

namespace mm
{
// PORT: -[IntroToGame init]
// PORT-AUTO: tools/codegen/transpile.py (review)
bool IntroToGame::init()
{
  if (!ax::Layer::init())
    return false;
  {
    auto IVar1 = (&mm::Audio::shared());
    (IVar1)->playEffect(std::string("Tunnel SFX.mp3"));
    this->loadBackground();
    this->loadParticles();
    this->loadPlayer();
  }
  return true;
}

// PORT: -[IntroToGame loadBackground]  @ 0x001adb60
void IntroToGame::loadBackground()
{
    auto* bg = Sprite::create("IntroToGameBG.png");
    bg->setAnchorPoint(Vec2::ZERO);
    bg->setPosition(Vec2::ZERO);
    addChild(bg, 0);
    // DAT_001adc20 / DAT_001adc24 (iPhone / iPad).
    bg->setScale(GameData::sharedData()->ipad() ? 1.35f : 1.0f);
}

// PORT: -[IntroToGame loadParticles]  @ 0x001adc28
void IntroToGame::loadParticles()
{
    _particles.clear();
    double factor = 0.0;
    for (int i = 5; i > 0; --i)
    {
        auto* p = ParticleSystemQuad::create("IntroParticles.plist");
        p->setPosition(center());
        addChild(p, 1);
        p->setScale(static_cast<float>(factor * 0.35 + 1.0));
        _particles.pushBack(p);
        factor += 1.0;
    }
}

// PORT: -[IntroToGame loadPlayer]  @ 0x001adde0
void IntroToGame::loadPlayer()
{
    _playerBase = Node::create();
    _playerBase->setPosition(center());
    addChild(_playerBase, 3);
    auto* player = mm::create<Player>();
    // The original's FloatVectorSub/<<32 packing leaves x = 0 and y = -50 - winHeight/2.
    player->setPosition(Vec2(0.0f, -50.0f - winSize().height * 0.5f));
    _playerBase->addChild(player, 0);
    player->setScale(8.0f);
    player->sprite()->sprite()->setOpacity(0);
    player->sprite()->playAnimationAndForced("Run", true);
    player->sprite()->sprite()->runAction(Sequence::create(DelayTime::create(0.2f), FadeTo::create(1.0f, 255), nullptr));
    _playerBase->runAction(Sequence::create(DelayTime::create(0.4f), ScaleTo::create(5.0f, 0.005f), nullptr));
    _playerBase->runAction(
        Sequence::create(DelayTime::create(0.4f), CallFunc::create([this] { rotatePlayerBase(); }), nullptr));
}

// PORT: -[IntroToGame rotatePlayerBase]  @ 0x001ae16c
void IntroToGame::rotatePlayerBase()
{
    _playerBase->runAction(RepeatForever::create(RotateBy::create(1.5f, -360.0f)));
    // (the decompiler reused `self` for playerBase here; the schedules belong to the layer)
    schedule([this](float) { loadFlares(); }, 1.5f, "loadFlares");
    schedule([this](float) { reduceFlares(); }, 2.0f, "reduceFlares");
    schedule([this](float) { reduceParticles(); }, 3.0f, "reduceParticles");
    schedule([this](float) { blackOut(); }, 5.5f, "blackOut");
    schedule([this](float) { showMessage(); }, 7.0f, "showMessage");
}

// PORT: -[IntroToGame loadFlares]  @ 0x001ae268
void IntroToGame::loadFlares()
{
    if (GameData::sharedData()->lowQualityMode())
        setPixelFormat(1);
    flash();
    _flares.clear();
    unschedule("loadFlares");
    for (int i = 0x23; i > 0; --i)
    {
        auto* flare = Sprite::create("IntroFlare.png");
        flare->setAnchorPoint(Vec2(0.0f, 1.0f));
        flare->setPosition(center());
        flare->setRotation(static_cast<float>(randomUniform(0x168)));
        addChild(flare, 2);
        flare->setOpacity(0);
        // (char)(r % 0x37) - 0x38 as an unsigned byte: 200..254
        uint8_t peak = static_cast<uint8_t>(static_cast<int8_t>(static_cast<int>(randomUniform(0x37)) - 0x38));
        auto* fadeUp = FadeTo::create(0.35f, peak);
        float delay1 = static_cast<float>(static_cast<double>(randomUniform(5)) * 0.08 + 0.3);
        auto* wait1  = DelayTime::create(delay1);
        auto* fadeDn = FadeTo::create(0.4f, 20);
        float delay2 = static_cast<float>(static_cast<double>(randomUniform(5)) * 0.05 + 0.1);
        auto* wait2  = DelayTime::create(delay2);
        flare->runAction(RepeatForever::create(Sequence::create(fadeUp, wait1, fadeDn, wait2, nullptr)));
        _flares.pushBack(flare);
    }
    if (GameData::sharedData()->lowQualityMode())
        setPixelFormat(7);
}

// PORT: -[IntroToGame reduceFlares]  @ 0x001ae6c8
void IntroToGame::reduceFlares()
{
    flash();
    unschedule("reduceFlares");
    for (auto* f : _flares)
        f->runAction(ScaleTo::create(2.0f, 0.001f));
}

// PORT: -[IntroToGame reduceParticles]  @ 0x001ae7e8
void IntroToGame::reduceParticles()
{
    flash();
    unschedule("reduceParticles");
    for (auto* p : _particles)
        p->runAction(ScaleTo::create(3.5f, 0.001f));
    schedule([this](float) { showStar(); }, 3.5f, "showStar");
}

// PORT: -[IntroToGame showStar]  @ 0x001ae930
void IntroToGame::showStar()
{
    if (GameData::sharedData()->lowQualityMode())
        setPixelFormat(6);
    unschedule("showStar");
    killStuff();
    auto* star = Sprite::create("IntroStar.png");
    star->setPosition(center());
    addChild(star, 100);
    star->setOpacity(0);
    star->runAction(Sequence::create(FadeTo::create(0.2f, 255), FadeTo::create(0.3f, 0), nullptr));
    if (GameData::sharedData()->lowQualityMode())
        setPixelFormat(7);
}

// PORT: -[IntroToGame killStuff]  @ 0x001aeb6c
void IntroToGame::killStuff()
{
    _playerBase->removeFromParentAndCleanup(true);
    for (auto* f : _flares)
        f->removeFromParentAndCleanup(true);
    for (auto* p : _particles)
        p->removeFromParentAndCleanup(true);
    _flares.clear();
    _particles.clear();
}

// PORT: -[IntroToGame blackOut]  @ 0x001aecfc
void IntroToGame::blackOut()
{
    unschedule("blackOut");
    auto* black = fullScreenSprite("BlackScreen.png");
    black->setPosition(center());
    addChild(black, 10);
    black->setOpacity(0);
    black->runAction(FadeIn::create(0.5f));
}

// PORT: -[IntroToGame showMessage]
// PORT-AUTO: tools/codegen/transpile.py (review)
void IntroToGame::showMessage()
{
  auto IVar1 = (&mm::Audio::shared());
  (IVar1)->stopBackgroundMusic();
  this->unschedule("showMessage");
  this->goToGame();
  return;
}

// PORT: -[IntroToGame goToGame]  @ 0x001aeeb8
void IntroToGame::goToGame()
{
    unschedule("goToGame");
    // [CCDirector drawScene]: no equivalent.
    auto* gd = GameData::sharedData();
    if (!gd->willFightReVaithe())
    {
        Director::getInstance()->replaceScene(Game::scene());
    }
    else
    {
        gd->setWillFightReVaithe(false);
        Director::getInstance()->replaceScene(TransitionSplitCols::create(0.8f, PROBattleScene::scene()));
    }
}

// PORT: -[IntroToGame flash]  @ 0x001aeff0
void IntroToGame::flash()
{
    auto* white = Sprite::create("WHITE.png");
    white->setPosition(center());
    addChild(white, 9);
    white->setScale(4.0f);
    white->runAction(Sequence::create(FadeOut::create(1.2f), CallFuncN::create([this](ax::Node* n) { killSprite(n); }), nullptr));
    Audio::shared().playEffect("EvolutionFlashSound.wav");
}

// PORT: -[IntroToGame killSprite:]  @ 0x001af1b4
void IntroToGame::killSprite(ax::Node* sprite0)
{
    sprite0->removeFromParentAndCleanup(true);
}

// PORT: -[IntroToGame dismissDialog]  @ 0x001af1c8
void IntroToGame::dismissDialog()
{
    // Quirk kept: _dialog is never assigned in this class (nil), so this does nothing in practice.
    if (_dialog && _dialog->isActive())
    {
        _dialog->clearExistingDialogs();
        auto* loading = fullScreenSprite("General_Loading.png");
        loading->setAnchorPoint(Vec2(1.0f, 0.0f));
        loading->setPosition(Vec2(winSize().width, 0.0f));
        addChild(loading, 10);
        // [CCDirector drawScene]: no equivalent.
        goToGame();
    }
}

// PORT: +[IntroToGame scene]  @ 0x001ada70
ax::Scene* IntroToGame::scene()
{
    auto* scene = Scene::create();
    auto* layer = mm::create<IntroToGame>();
    scene->addChild(layer);
    return scene;
}

}  // namespace mm
