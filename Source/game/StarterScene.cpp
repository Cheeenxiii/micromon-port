#include "game/StarterScene.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
StarterScene::~StarterScene()
{
    AX_SAFE_RELEASE(_monsterSprite);
}

// PORT: -[StarterScene initWithName:]  @ 0x001df608
bool StarterScene::initWithName(const std::string& name0)
{
    if (!ax::Layer::init())
        return false;
    _monsterName = name0;
    load();
    schedule([this](float) { spawnMonster(); }, 0.25f, "spawnMonster");
    schedule([this](float) { spawnSunburst(); }, 0.4f, "spawnSunburst");
    schedule([this](float) { spawnCongratulations(); }, 1.7f, "spawnCongratulations");
    schedule([this](float) { spawnMenu(); }, 2.9f, "spawnMenu");
    _savedBGM = GameData::sharedData()->tempBGMBeingPlayed();
    return true;
}

// PORT: -[StarterScene load]  @ 0x001df72c
void StarterScene::load()
{
    // Frozen picture of the previous screen as the backdrop.
    auto* tex = GameData::sharedData()->tempScreenshot();
    auto* bg  = tex ? Sprite::createWithTexture(tex) : Sprite::create();
    bg->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
    addChild(bg, 0);
}

// PORT: -[StarterScene loadBackIcons]  @ 0x001df840
void StarterScene::loadBackIcons()
{
    _scrollingTexture = Sprite::create("MicroWheelScrollTexture.png", Rect(0.0f, 0.0f, 20480.0f, 20480.0f));
    _scrollingTexture->getTexture()->setTexParameters(
        Texture2D::TexParams(backend::SamplerFilter::NEAREST, backend::SamplerFilter::NEAREST,
                             backend::SamplerAddressMode::REPEAT, backend::SamplerAddressMode::REPEAT));
    _scrollingTexture->setAnchorPoint(Vec2::ZERO);
    _scrollingTexture->setPosition(Vec2::ZERO);
    addChild(_scrollingTexture, 1);
    _scrollingTexture->runAction(Sequence::create(MoveBy::create(400.0f, Vec2(-20480.0f, -20480.0f)),
                                                  CallFunc::create([this] { repositionScrollingTexture(); }), nullptr));
}

// PORT: -[StarterScene repositionScrollingTexture]  @ 0x001df9a4
void StarterScene::repositionScrollingTexture()
{
    _scrollingTexture->stopAllActions();
    _scrollingTexture->setPosition(Vec2::ZERO);
    _scrollingTexture->runAction(Sequence::create(MoveBy::create(400.0f, Vec2(-20480.0f, -20480.0f)),
                                                  CallFunc::create([this] { repositionScrollingTexture(); }), nullptr));
}

// PORT: -[StarterScene spawnMonster]  @ 0x001dfa80
void StarterScene::spawnMonster()
{
    unschedule("spawnMonster");
    Audio::shared().playEffect("Fanfare.wav");
    auto* gd = GameData::sharedData();
    // The battle monster keeps a pointer to its data, so the data outlives the monster node.
    _monsterData  = gd->generateDataForMicromonWithLevelAndGrowthRate(_monsterName, 1, 10);
    auto* monster = mm::create<PROBattleMonster>(
        [&](PROBattleMonster* o) { return o->initWithDataAndDirection(_monsterData, "Front"); });
    AX_SAFE_RELEASE(_monsterSprite);
    _monsterSprite = monster->sprite();
    AX_SAFE_RETAIN(_monsterSprite);
    _monsterSprite->removeFromParentAndCleanup(false);
    addChild(_monsterSprite, 10);

    // Gust is drawn 35 points higher than the other starters so it looks centred.
    const float k      = gd->ipad() ? 2.0f : 1.0f;
    const int gustSkew = (_monsterName == "Gust") ? 35 : 0;
    const Size ws      = winSize();
    _monsterSprite->setPosition(Vec2(ws.width * 0.5f, ws.height * 0.5f + static_cast<float>(gustSkew) * k));
    _monsterSprite->setOpacity(0);
    _monsterSprite->setScale(0.01f);
    _monsterSprite->runAction(Sequence::create(ScaleTo::create(0.3f, 1.15f), ScaleTo::create(0.1f, 1.0f), nullptr));
    _monsterSprite->runAction(FadeIn::create(0.2f));

    // Three hops, each with a sound.
    const float hop = gd->ipad() ? 70.0f : 35.0f;
    _monsterSprite->runAction(Sequence::create(
        DelayTime::create(0.7f), JumpBy::create(0.35f, Vec2::ZERO, hop, 1), CallFunc::create([this] { jumpSound(); }),
        JumpBy::create(0.35f, Vec2::ZERO, hop, 1), CallFunc::create([this] { jumpSound(); }),
        JumpBy::create(0.35f, Vec2::ZERO, hop, 1), CallFunc::create([this] { jumpSound(); }), nullptr));
}

// PORT: -[StarterScene jumpSound]  @ 0x001dffb4
void StarterScene::jumpSound()
{
    Audio::shared().playEffect("JumpSound.wav");
}

// PORT: -[StarterScene spawnSunburst]  @ 0x001dfff4
void StarterScene::spawnSunburst()
{
    unschedule("spawnSunburst");
    auto* sun     = mm::create<Sunburst>([&](Sunburst* o) { return o->initWithScaling(0.7f); });
    const Size ws = winSize();
    sun->setPosition(Vec2(ws.width * 0.5f, ws.height * 0.5f));
    addChild(sun, 9);
    sun->getBase()->setScale(0.01f);
    sun->getBase()->runAction(Sequence::create(ScaleTo::create(0.3f, 1.15f), ScaleTo::create(0.1f, 1.0f), nullptr));
}

// PORT: -[StarterScene spawnCongratulations]  @ 0x001e01d0
void StarterScene::spawnCongratulations()
{
    unschedule("spawnCongratulations");
    auto* banner  = Sprite::create("StarterCongratulations.png");
    const Size ws = winSize();
    banner->setPosition(Vec2(ws.width * 0.5f, ws.height * 0.5f + (GameData::sharedData()->ipad() ? 180.0f : 90.0f)));
    addChild(banner, 100);
    banner->setScale(0.01f);
    banner->runAction(Sequence::create(ScaleTo::create(0.4f, 1.25f), ScaleTo::create(0.2f, 1.0f),
                                       DelayTime::create(0.15f), CallFuncN::create([this](Node* n) { voodoo(n); }),
                                       nullptr));
}

// PORT: -[StarterScene voodoo:]  @ 0x001e0418
void StarterScene::voodoo(ax::Object* voodoo0)
{
    // Gentle pulsing of the banner once it has popped in.
    auto* node = static_cast<Node*>(voodoo0);
    node->runAction(
        RepeatForever::create(Sequence::create(ScaleTo::create(0.35f, 1.06f), ScaleTo::create(0.35f, 1.0f), nullptr)));
}

// PORT: -[StarterScene spawnMenu]  @ 0x001e04d0
void StarterScene::spawnMenu()
{
    unschedule("spawnMenu");
    auto* item      = MenuItemImage::create("OnlinePostBattleContinue1.png", "OnlinePostBattleContinue2.png",
                                            [this](Object*) { continuePressed(); });
    const bool ipad = GameData::sharedData()->ipad();
    item->setPosition(Vec2(winSize().width * 0.5f, ipad ? -100.0f : -50.0f));
    auto* menu = Menu::create(item, nullptr);
    menu->setPosition(Vec2::ZERO);
    addChild(menu, 100);
    item->runAction(MoveTo::create(0.4f, Vec2(winSize().width * 0.5f, ipad ? 100.0f : 50.0f)));
}

// PORT: -[StarterScene continuePressed]  @ 0x001e06f0
void StarterScene::continuePressed()
{
    Director::getInstance()->popScene();
}

// PORT: +[StarterScene sceneWithName:]  @ 0x001df588
ax::Scene* StarterScene::sceneWithName(const std::string& name0)
{
    auto* scene = Scene::create();
    auto* layer = mm::create<StarterScene>([&](StarterScene* o) { return o->initWithName(name0); });
    scene->addChild(layer);
    return scene;
}

}  // namespace mm
