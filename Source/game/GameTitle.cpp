#include "game/GameTitle.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

#include "game/GameData.h"

using namespace ax;

namespace mm
{
// From -[GameTitle init] @ 0x00151380 (the initialLoadComplete block).
void GameTitle::initialLoad()
{
    auto* gd = GameData::sharedData();
    if (gd->initialLoadComplete())
        return;
    if (!gd->ultraLowQualityMode())
    {
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);  // cocos2d format 7
        for (int i = 1; i != 0x1c; ++i)
            if (auto* s = Sprite::create(nsformat("SpawnAnimation%d.png", i)))
                gd->getSpawnAnimationTextures().pushBack(s->getTexture());
        auto* cache = SpriteFrameCache::getInstance();
        cache->addSpriteFramesWithFile("TeleportAnimation1.plist");
        cache->addSpriteFramesWithFile("TeleportAnimation2.plist");
        cache->addSpriteFramesWithFile("HitEffect.plist");
        cache->addSpriteFramesWithFile("HealAnimation.plist");
        // NSMutableArray addObject:nil would raise; missing frames are skipped.
        for (int i = 1; i != 0x14; ++i)
            if (auto* f = cache->getSpriteFrameByName(nsformat("TeleportAnimation%d.png", i)))
                gd->getRecallAnimationFrames().pushBack(f);
        for (int i = 1; i != 8; ++i)
            if (auto* f = cache->getSpriteFrameByName(nsformat("HitEffect%d.png", i)))
                gd->getHitAnimationFrames().pushBack(f);
        for (int i = 1; i != 0x1f; ++i)
            if (auto* f = cache->getSpriteFrameByName(nsformat("HealAnimation_%d.png", i)))
                gd->getHealAnimationFrames().pushBack(f);
        Texture2D::setDefaultAlphaPixelFormat(gd->lowQualityMode() ? backend::PixelFormat::RGB5A1
                                                                   : backend::PixelFormat::RGBA8);
    }
    gd->setInitialLoadComplete(true);
}

// PORT: -[GameTitle request:finishedWithData:]  @ 0x001510e8
void GameTitle::requestFinishedWithData(ax::Object* request0, const ax::ValueMap& data1)
{
    TODO_PORT();
}

// PORT: -[GameTitle waited6Seconds]
// PORT-AUTO: tools/codegen/transpile.py (review)
void GameTitle::waited6Seconds()
{
  auto IVar1 = GameData::sharedData();
  (IVar1)->setWaited6SecondsInTitleScreen('\x01');
  this->unschedule("waited6Seconds");
  return;
}

// PORT: -[GameTitle request:failedWithError:]  @ 0x0015134c
void GameTitle::requestFailedWithError(ax::Object* request0, ax::Object* error1)
{
    TODO_PORT();
}

// PORT: -[GameTitle init]  @ 0x00151380
bool GameTitle::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// PORT: -[GameTitle bah]  @ 0x001518a0
void GameTitle::bah()
{
    TODO_PORT();
}

// PORT: -[GameTitle killNode:]  @ 0x001519d4
void GameTitle::killNode(ax::Object* node0)
{
    TODO_PORT();
}

// PORT: -[GameTitle memoryUsage]  @ 0x001519e8
unsigned int GameTitle::memoryUsage()
{
    TODO_PORT(); return {};
}

// PORT: -[GameTitle loadParticles]  @ 0x00151a3c
void GameTitle::loadParticles()
{
    TODO_PORT();
}

// PORT: -[GameTitle loadSocialButtons]  @ 0x00151b00
void GameTitle::loadSocialButtons()
{
    TODO_PORT();
}

// PORT: -[GameTitle likeButtonPressed]  @ 0x00151cfc
void GameTitle::likeButtonPressed()
{
    TODO_PORT();
}

// PORT: -[GameTitle rateButtonPressed]  @ 0x00151d94
void GameTitle::rateButtonPressed()
{
    TODO_PORT();
}

// PORT: -[GameTitle sound]
// PORT-AUTO: tools/codegen/transpile.py (review)
void GameTitle::sound()
{
  this->unschedule("sound");
  auto IVar1 = (&mm::Audio::shared());
  (IVar1)->playEffect(std::string("AchievementSound.wav"));
  return;
}

// PORT: -[GameTitle authenticate]
// PORT-AUTO: tools/codegen/transpile.py (review)
void GameTitle::authenticate()
{
  this->unschedule("authenticate");
  auto IVar1 = GKNexus::sharedNexus();
  (IVar1)->authenticateLocalPlayer();
  return;
}

// PORT: -[GameTitle loadButtons]  @ 0x00151ed8
void GameTitle::loadButtons()
{
    TODO_PORT();
}

// PORT: -[GameTitle singlePlayerPressed:]  @ 0x001523f8
void GameTitle::singlePlayerPressed(ax::Object* pressed0)
{
    TODO_PORT();
}

// PORT: -[GameTitle multiplayerPressed:]  @ 0x00152640
void GameTitle::multiplayerPressed(ax::Object* pressed0)
{
    TODO_PORT();
}

// PORT: -[GameTitle goToSingleplayer]  @ 0x001528d4
void GameTitle::goToSingleplayer()
{
    TODO_PORT();
}

// PORT: -[GameTitle goToMultiplayer]  @ 0x001529fc
void GameTitle::goToMultiplayer()
{
    TODO_PORT();
}

// PORT: -[GameTitle spawnRandomParticle]  @ 0x00152ad8
void GameTitle::spawnRandomParticle()
{
    TODO_PORT();
}

// PORT: -[GameTitle killParticle:]  @ 0x00152e40
void GameTitle::killParticle(ax::Object* particle0)
{
    TODO_PORT();
}

// PORT: -[GameTitle loadDigiFlow]
// PORT-AUTO: tools/codegen/transpile.py (review)
void GameTitle::loadDigiFlow()
{
  return;
}

// PORT: -[GameTitle onEnter]  @ 0x00152e74
void GameTitle::onEnter()
{
    TODO_PORT();
    ax::Layer::onEnter();
}

// PORT: -[GameTitle loadBackground]  @ 0x00153068
void GameTitle::loadBackground()
{
    TODO_PORT();
}

// PORT: -[GameTitle scarGlow:]  @ 0x00153ee0
void GameTitle::scarGlow(ax::Object* glow0)
{
    TODO_PORT();
}

// PORT: -[GameTitle loadEye]  @ 0x00153fb4
void GameTitle::loadEye()
{
    TODO_PORT();
}

// PORT: -[GameTitle loadClaw]  @ 0x00154170
void GameTitle::loadClaw()
{
    TODO_PORT();
}

// PORT: -[GameTitle loadTitle]  @ 0x0015433c
void GameTitle::loadTitle()
{
    TODO_PORT();
}

// PORT: -[GameTitle loadCharacters]  @ 0x00154430
void GameTitle::loadCharacters()
{
    TODO_PORT();
}

// PORT: -[GameTitle loadTap]  @ 0x001544dc
void GameTitle::loadTap()
{
    TODO_PORT();
}

// PORT: -[GameTitle playMusic]  @ 0x001546a8
void GameTitle::playMusic()
{
    TODO_PORT();
}

// PORT: -[GameTitle ccTouchesEnded:withEvent:]  @ 0x00154718
void GameTitle::ccTouchesEndedWithEvent(ax::Object* ended0, const ax::ValueVector& event1)
{
    TODO_PORT();
}

// PORT: +[GameTitle scene]  @ 0x00151098
ax::Scene* GameTitle::scene()
{
    TODO_PORT(); return nullptr;
}

}  // namespace mm
