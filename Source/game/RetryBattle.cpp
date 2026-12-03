#include "game/RetryBattle.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[RetryBattle init]  @ 0x001b6e8c
bool RetryBattle::init()
{
    if (!ax::Layer::init())
        return false;
    const bool ipad                                 = GameData::sharedData()->ipad();
    GameData::sharedData()->switches()["WonBattle"] = ax::Value("YES");
    Audio::shared().playBackgroundMusic("GameTitleBGM.wav", true);
    GameData::sharedData()->setTempBGMBeingPlayed("GameTitleBGM.wav");

    const float unit = ipad ? 2.0f : 1.0f;
    const Size win   = winSize();
    auto* gameOver   = Sprite::create("GameOver.png");
    gameOver->setPosition(Vec2(win.width * 0.5f, 50.0f * unit + win.height * 0.5f));
    addChild(gameOver, 0);

    _retry =
        MenuItemImage::create("RetryBattleRetry1.png", "RetryBattleRetry2.png", [this](ax::Object*) { doRetry(); });
    _title =
        MenuItemImage::create("RetryBattleTitle1.png", "RetryBattleTitle2.png", [this](ax::Object*) { doTitle(); });
    _menu = Menu::create(_retry, _title, nullptr);
    _menu->setPosition(Vec2(10.0f * unit + win.width * 0.5f, win.height * 0.5f - 60.0f * unit));
    addChild(_menu, 10);
    _menu->alignItemsHorizontallyWithPadding(15.0f * unit);
    return true;
}

// PORT: -[RetryBattle doRetry]  @ 0x001b7248
void RetryBattle::doRetry()
{
    Audio::shared().playEffect("UI Select Option.wav");
    _retry->setEnabled(false);
    _title->setEnabled(false);
    // The party is healed before the fight restarts.
    GameData* data = GameData::sharedData();
    auto party     = data->playerData().find("PlayerMobimon");
    if (party != data->playerData().end() && party->second.getType() == ax::Value::Type::VECTOR)
        for (auto& member : party->second.asValueVector())
            if (member.getType() == ax::Value::Type::MAP)
                data->healMicromon(member.asValueMap());
    ax::Director::getInstance()->replaceScene(ax::TransitionFade::create(1.0f, PROBattleScene::scene()));
}

// PORT: -[RetryBattle doTitle]  @ 0x001b7438
void RetryBattle::doTitle()
{
    Audio::shared().playEffect("UI Error.wav");
    _retry->setEnabled(false);
    _title->setEnabled(false);
    _title->setOpacity(50);

    // The confirmation dialog sits where the title button is.
    _warning = Sprite::create("MLinkerNewDialog.png");
    _warning->setPosition(_menu->getPosition() + _title->getPosition());
    addChild(_warning, 10);

    auto* yes = MenuItemImage::create("MLinkerOverwriteYes1.png", "MLinkerOverwriteYes2.png",
                                      [this](ax::Object*) { yesTitle(); });
    auto* no =
        MenuItemImage::create("MLinkerOverwriteNo1.png", "MLinkerOverwriteNo2.png", [this](ax::Object*) { noTitle(); });
    _warningMenu    = Menu::create(yes, no, nullptr);
    const bool ipad = GameData::sharedData()->ipad();
    _warningMenu->setPosition(Vec2(_warning->getPosition().x, _warning->getPosition().y - (ipad ? 80.0f : 40.0f)));
    addChild(_warningMenu, 10);
    _warningMenu->alignItemsHorizontallyWithPadding(ipad ? 40.0f : 20.0f);
}

// PORT: -[RetryBattle yesTitle]  @ 0x001b77e4
void RetryBattle::yesTitle()
{
    Audio::shared().playEffect("UI Select Option.wav");
    // Giving up counts as a lost battle.
    GameData::sharedData()->switches()["WonBattle"] = ax::Value("NO");
    ax::Director::getInstance()->popScene();
}

// PORT: -[RetryBattle noTitle]  @ 0x001b78a0
void RetryBattle::noTitle()
{
    Audio::shared().playEffect("UI Back.wav");
    _warningMenu->removeFromParentAndCleanup(true);
    _warning->removeFromParentAndCleanup(true);
    _retry->setEnabled(true);
    _title->setEnabled(true);
    _title->setOpacity(255);
}

// PORT: +[RetryBattle scene]  @ 0x001b6e3c
ax::Scene* RetryBattle::scene()
{
    auto* scene = Scene::create();
    scene->addChild(mm::create<RetryBattle>());
    return scene;
}

}  // namespace mm
