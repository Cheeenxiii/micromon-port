#include "game/Apostoli.h"

#include "game/All.h"
#include "game/GameData.h"
#include "game/QuestView.h"

using namespace ax;

namespace mm
{
// PORT: -[Apostoli init]  @ 0x00137450
bool Apostoli::init()
{
    if (!ax::Layer::init())
        return false;
    // PORT: [[CCTextureCache sharedTextureCache] startDisposalPoolNamed:@"apostoli"] (custom pool): not needed.
    auto* gd = GameData::sharedData();
    if (gd->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA8);
    loadBackground();
    loadTitle();
    if (gd->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);
    loadQuestView();
    return true;
}

// PORT: -[Apostoli loadBackground]  @ 0x00137584
void Apostoli::loadBackground()
{
    _background = Sprite::create("ApostoliBackground.png");
    _background->setAnchorPoint(Vec2(1.0f, 0.0f));  // (CGPoint)0x3f800000 = x 1.0f, y 0
    _background->setPosition(Vec2(winSize().width, 0.0f));
    addChild(_background, 0);
}

// PORT: -[Apostoli loadTitle]  @ 0x00137650
void Apostoli::loadTitle()
{
    auto* title = Sprite::create("ApostoliTitle.png");
    title->setAnchorPoint(Vec2(1.0f, 0.0f));
    float y = GameData::sharedData()->ipad() ? 620.0f : 280.0f;
    title->setPosition(Vec2(winSize().width, y));
    addChild(title, 1);
}

// PORT: -[Apostoli loadQuestView]  @ 0x00137760
void Apostoli::loadQuestView()
{
    if (_currentQuestView)
    {
        _currentQuestView->removeFromParentAndCleanup(true);
        _currentQuestView = nullptr;
    }
    auto* qv = mm::create<QuestView>([&](QuestView* o) {
        return o->initWithQuests(asList(at(GameData::sharedData()->questData(), "Quests")));
    });
    _currentQuestView = qv;
    qv->setPosition(Vec2::ZERO);
    addChild(qv, 2);
}

// PORT: +[Apostoli scene]  @ 0x00137400
ax::Scene* Apostoli::scene()
{
    auto* scene = Scene::create();
    scene->addChild(mm::create<Apostoli>());
    return scene;
}

}  // namespace mm
