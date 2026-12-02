// Event-script action handlers, group "Misc" (stubs).
// Each handler is one branch of -[Game interpretEvent:] (work/re/ie.m). See EventActions.h
// for the control-flow legend (continue / return labels, shared tails) and conventions.

#include "game/EventActions.h"

#include "core/Audio.h"
#include "game/Agora.h"
#include "game/CreditsScene.h"
#include "game/CurrencyView.h"
#include "game/EagleViewController.h"
#include "game/Event.h"
#include "game/Game.h"
#include "game/GameData.h"
#include "game/Guardian.h"
#include "game/Hatchery.h"
#include "game/HitRock.h"
#include "game/ManualScene.h"
#include "game/MicroWheel.h"
#include "game/OMap.h"
#include "game/Player.h"
#include "game/Reboot.h"
#include "game/RewardBoard.h"
#include "game/SafariTimer.h"
#include "game/SpriteCharacter.h"
#include "game/UITutorial.h"

using namespace ax;

namespace mm
{
namespace
{
// [[CCDirector sharedDirector] pushScene:scene]. Port: skipped when the scene class is still a
// stub that returns nullptr (Director::pushScene asserts on null).
void pushSceneIfAny(ax::Scene* scene)
{
    if (scene)
        ax::Director::getInstance()->pushScene(scene);
}

// [[CCDirector sharedDirector] replaceScene:scene] (same null guard).
void replaceSceneIfAny(ax::Scene* scene)
{
    if (scene)
        ax::Director::getInstance()->replaceScene(scene);
}

// [[player sprite] direction] (nil -> empty string)
std::string playerDirection(Player* player)
{
    if (player && player->sprite())
        return player->sprite()->direction();
    return {};
}

void setEnabledIf(ax::MenuItem* item, bool enabled)
{
    if (item)
        item->setEnabled(enabled);
}

// Port of +[MicroWheel sceneWithEggType:] (MicroWheel.h declares it with a wrong return type).
ax::Scene* microWheelScene(int eggType)
{
    ax::Scene* scene = ax::Scene::create();
    auto* wheel      = mm::create<MicroWheel>([&](MicroWheel* o) { return o->initWithEggType(eggType); });
    if (scene && wheel)
        scene->addChild(wheel);
    return scene;
}
}  // namespace

// PORT-ACTION: ForceCurrencyView
// Original branch: ie.m Type check at line 850 (negated if); branch body lines 6553-6573.
EventActions::Flow EventActions::ForceCurrencyView(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    (void)action;
    game._forcingCurrencyView = true;
    if (game._currencyView)
    {
        game._currencyView->setVisible(true);
        game._currencyView->disable();
        game._currencyView->hideEverythingButNumbers();
    }
    return Flow::Continue;
}

// PORT-ACTION: CheckForCPAd
// Original branch: ie.m lines 857-862 ([game checkForCPAd]). Ads are dropped: no-op, script continues.
EventActions::Flow EventActions::CheckForCPAd(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;
}

// PORT-ACTION: UnforceCurrencyView
// Original branch: ie.m lines 866-878.
EventActions::Flow EventActions::UnforceCurrencyView(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    (void)action;
    game._forcingCurrencyView = false;
    if (game._currencyView)
    {
        game._currencyView->setVisible(false);
        game._currencyView->enable();
        game._currencyView->showEverything();
    }
    return Flow::Continue;
}

// PORT-ACTION: RequestReview
// Original branch: ie.m lines 1089-1095 ([GameData requestReview]). App Store review prompt dropped.
EventActions::Flow EventActions::RequestReview(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;
}

// PORT-ACTION: RewardBoard
// Original branch: ie.m lines 1154-1173.
EventActions::Flow EventActions::RewardBoard(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    (void)action;
    Audio::shared().playEffect("UI Open Menu.wav");
    game.savePlayerPosition();
    // Quirk kept: sets the "SelectingInitialMicromon" switch (copy-paste in the original).
    GameData::sharedData()->switches()["SelectingInitialMicromon"] = ax::Value("YES");
    pushSceneIfAny(mm::RewardBoard::scene());
    return Flow::Stop;  // LAB_00087d0c
}

// PORT-ACTION: Popup
// Original branch: ie.m lines 1372-1383.
EventActions::Flow EventActions::Popup(Game& game, Event* event, const ax::ValueMap& action)
{
    game.popupWithText(at(action, "Text").asString());
    event->setActionIndex(0);  // LAB_00087d06, then return
    return Flow::Stop;
}

// PORT-ACTION: OpenManual
// Original branch: ie.m lines 1387-1400.
EventActions::Flow EventActions::OpenManual(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)game;
    (void)event;
    (void)action;
    // Quirk kept: sets the "SelectingInitialMicromon" switch (copy-paste in the original).
    GameData::sharedData()->switches()["SelectingInitialMicromon"] = ax::Value("YES");
    pushSceneIfAny(ManualScene::scene());
    return Flow::Stop;  // LAB_00087d0c
}

// PORT-ACTION: OpenSilverMicroWheel
// Original branch: ie.m lines 1774-1781.
EventActions::Flow EventActions::OpenSilverMicroWheel(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)game;
    (void)event;
    (void)action;
    pushSceneIfAny(microWheelScene(0));
    return Flow::Stop;  // LAB_00087d0c
}

// PORT-ACTION: Hatchery
// Original branch: ie.m lines 2387-2424.
EventActions::Flow EventActions::Hatchery(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    (void)action;
    Audio::shared().playEffect("UI Open Menu.wav");
    GameData* gd = GameData::sharedData();
    gd->setComingFromShop(true);
    gd->setPlayerDirection(playerDirection(game._player));
    gd->setTempScreenshot(nullptr);
    // PORT: [GameData setTempScreenshot:[AWScreenshot takeAsTexture]] not done: no synchronous
    // screen capture helper exists in the port yet (tempScreenshot stays nil).
    TODO_PORT();
    game.savePlayerPosition();
    pushSceneIfAny(mm::Hatchery::scene());
    return Flow::Continue;  // quirk kept: the original goes on with the next action (LAB_0007bf2e)
}

// PORT-ACTION: Credits
// Original branch: ie.m lines 2511-2520.
EventActions::Flow EventActions::Credits(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)game;
    (void)event;
    (void)action;
    replaceSceneIfAny(CreditsScene::scene());
    return Flow::Continue;  // quirk kept: continues after replaceScene
}

// PORT-ACTION: KeepInterfaceOnDialog
// Original branch: ie.m lines 2587-2591.
EventActions::Flow EventActions::KeepInterfaceOnDialog(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    (void)action;
    game._keepInterfaceOnDialog = true;
    return Flow::Continue;
}

// PORT-ACTION: RemoveInterfaceOnDialog
// Original branch: ie.m lines 2595-2601.
EventActions::Flow EventActions::RemoveInterfaceOnDialog(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    (void)action;
    game._keepInterfaceOnDialog = false;
    if (game._currencyView)
        game._currencyView->enable();
    return Flow::Continue;
}

// PORT-ACTION: SaveGame
// Original branch: ie.m lines 3093-3131.
EventActions::Flow EventActions::SaveGame(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    (void)action;
    game.saveMapData();
    GameData* gd = GameData::sharedData();
    // (original: uninitialised stack value when the player is nil; (0,0) here)
    gd->setPlayerPosition(game._player ? game._player->getPosition() : ax::Vec2::ZERO);
    gd->setPlayerDirection(playerDirection(game._player));
    gd->setExtraPostion(ax::Vec2(0.0f, 0.0f));
    game.savePlayerPosition();
    gd->saveGame();
    gd->showNowSaving();
    return Flow::Continue;
}

// PORT-ACTION: Custom
// Original branch: ie.m Type check at line 3296 (negated if); branch body lines 6168-6521.
EventActions::Flow EventActions::Custom(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    GameData* gd            = GameData::sharedData();
    const std::string value = at(action, "Value").asString();

    // Shared body of EnableActionButton / DisableActionButton (they only differ by the flag).
    auto setActionButtonsEnabled = [&game](bool enabled) {
        setEnabledIf(game._actionButton, enabled);
        setEnabledIf(game._newQuestButton, enabled);
        setEnabledIf(game._microDexButton, enabled);
        setEnabledIf(game._backpackButton, enabled);
        if (game._eagleMap)
            setEnabledIf(game._eagleMap->button(), enabled);
        if (game._currencyView)
        {
            if (enabled)
                game._currencyView->enable();
            else
                game._currencyView->disable();
        }
        if (game._vehicleMenu && !game._vehicleMenu->getChildren().empty())
            setEnabledIf(dynamic_cast<ax::MenuItem*>(game._vehicleMenu->getChildren().at(0)), enabled);
    };

    if (value == "BotHiddenInGrass")
    {
        gd->switches()["BotWaitingInGrass"] = ax::Value("YES");
        game.assignMonstersToGrasses();
    }
    else if (value == "StopAllGrasses")
    {
        // for (Grass* g in game.grasses) [g still];
        // PORT: Game::_grasses is an ax::ValueVector and can't hold Grass nodes. Needs
        // Game::_grasses as ax::Vector<Grass*> (Grass::still() exists).
        TODO_PORT();
    }
    else if (value == "Reboot")
    {
        replaceSceneIfAny(ax::TransitionFade::create(3.0f, Reboot::scene()));
    }
    else if (value == "RemoveFirstMicromon")
    {
        auto it = gd->playerData().find("PlayerMobimon");
        if (it != gd->playerData().end() && it->second.getType() == ax::Value::Type::VECTOR)
        {
            ax::ValueVector& party = it->second.asValueVector();
            if (!party.empty())
                party.erase(party.begin());
        }
    }
    else if (value == "UsingHealingConsole")
    {
        game.setUsingHealingConsole(true);
    }
    else if (value == "NotUsingHealingConsole")
    {
        game.setUsingHealingConsole(false);
    }
    else if (value == "StartSafariTimer")
    {
        game._safariTimer = mm::create<SafariTimer>();
        if (game._safariTimer)
        {
            game._safariTimer->setPosition(ax::Vec2::ZERO);
            game.addChild(game._safariTimer, 100);
        }
        Game* g = &game;
        game.schedule([g](float) { g->checkSafariTimerFinished(); }, 1.0f, "checkSafariTimerFinished");
    }
    else if (value == "PauseSafariTimer")
    {
        if (game._safariTimer)
            game._safariTimer->pause();
    }
    else if (value == "ResumeSafariTimer")
    {
        if (game._safariTimer)
            game._safariTimer->resume();
    }
    else if (value == "ResetActionButton")
    {
        changeActionButtonState(game, "Run");
    }
    else if (value == "StopBGM")
    {
        Audio::shared().stopBackgroundMusic();
        gd->setTempBGMBeingPlayed("");
    }
    else if (value == "Funny")
    {
        // [map runAction:[CCRepeatForever actionWithAction:[CCLiquid actionWithWaves:22 amplitude:14
        //                                                   grid:(45,45) duration:12]]]
        // (port: Axmol grid actions need a NodeGrid ancestor to render)
        if (game._map)
        {
            game._map->runAction(
                ax::RepeatForever::create(ax::Liquid::create(12.0f, ax::Vec2(45.0f, 45.0f), 22, 14.0f)));
        }
    }
    else if (value == "EnableActionButton")
    {
        setActionButtonsEnabled(true);
    }
    else if (value == "DisableActionButton")
    {
        setActionButtonsEnabled(false);
    }
    else if (value == "Check50Bits")
    {
        // (sic: the name says 50, the threshold is 200 diamonds)
        gd->switches()["EnoughBits"] = ax::Value(199 < gd->diamonds() ? "YES" : "NO");
    }
    else if (value == "Charge50Bits")
    {
        const int diamonds = gd->diamonds();
        Guardian::sharedGuardian()->addDiamonds(-200);
        gd->setDiamonds(diamonds - 200);  // quirk kept: both the Guardian and GameData are charged
    }
    else if (value == "ResetSafariTimer")
    {
        gd->playerData()["SafariMinutes"] = ax::Value(2);
        gd->playerData()["SafariSeconds"] = ax::Value(0);
    }
    else if (value == "GetAdventurerAvatar")
    {
        auto it = gd->playerData().find("Avatars");
        if (it != gd->playerData().end() && it->second.getType() == ax::Value::Type::VECTOR)
        {
            ax::ValueVector& avatars = it->second.asValueVector();
            bool has                 = false;
            for (const auto& a : avatars)
            {
                if (a.getType() == ax::Value::Type::STRING && a.asString() == "Adventurer")
                {
                    has = true;
                    break;
                }
            }
            if (!has)
                avatars.push_back(ax::Value("Adventurer"));
        }
    }
    else if (value == "Boom")
    {
        ax::SpriteFrameCache::getInstance()->addSpriteFramesWithFile("Boom.plist");
        ax::Vector<ax::SpriteFrame*> frames;
        for (int i = 1; i != 16; ++i)
            frames.pushBack(ax::SpriteFrameCache::getInstance()->getSpriteFrameByName(nsformat("Boom%d.png", i)));
        ax::Animation* anim = ax::Animation::createWithSpriteFrames(frames, 0.03f);
        ax::Animate* animate = ax::Animate::create(anim);
        animate->getAnimation()->setRestoreOriginalFrame(false);
        ax::Sprite* boom = ax::Sprite::createWithSpriteFrameName("Boom1.png");
        if (boom)
        {
            boom->setPosition(game._player ? game._player->getPosition() : ax::Vec2::ZERO);
            if (game._interactiveLayer)
                game._interactiveLayer->addChild(boom, 99999);
            boom->runAction(ax::Sequence::create(animate, ax::FadeOut::create(0.35f), nullptr));
        }
    }
    else if (value == "HitRock")
    {
        Game* g = &game;
        game._hitRockLayer = mm::create<HitRock>([&](HitRock* o) { return o->initWithGameScene(g); });
        if (game._hitRockLayer)
        {
            game._hitRockLayer->setPosition(ax::Vec2::ZERO);
            game.addChild(game._hitRockLayer, 1000000);
        }
        game.hideInterface();
        return Flow::Stop;  // LAB_00087d0c
    }
    return Flow::Continue;
}

// PORT-ACTION: FlurryEvent
// Original branch: ie.m lines 3301-3308 ([Flurry logEvent:Text]). Analytics dropped: no-op.
EventActions::Flow EventActions::FlurryEvent(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;
}

// PORT-ACTION: YesDialogBackground
// Original branch: ie.m lines 3720-3726.
EventActions::Flow EventActions::YesDialogBackground(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)game;
    (void)event;
    (void)action;
    GameData::sharedData()->setHideDialogBackground(false);
    return Flow::Continue;
}

// PORT-ACTION: NoDialogBackground
// Original branch: ie.m lines 3730-3738.
EventActions::Flow EventActions::NoDialogBackground(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)game;
    (void)event;
    (void)action;
    GameData::sharedData()->setHideDialogBackground(true);
    return Flow::Continue;
}

// PORT-ACTION: UITutorial
// Original branch: ie.m lines 3742-3765.
EventActions::Flow EventActions::UITutorial(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    const std::string mode = at(action, "Value").asString();
    auto* tutorial = mm::create<mm::UITutorial>([&](mm::UITutorial* o) { return o->initWithMode(mode); });
    game.setInterfaceTutorial(tutorial);  // (not retained here: addChild below keeps it alive)
    if (tutorial)
    {
        tutorial->setPosition(ax::Vec2::ZERO);
        game.addChild(tutorial, 10000);
    }
    game.showInterface();
    if (game._currencyView)
        game._currencyView->disable();
    return Flow::Stop;  // LAB_00087d0c
}

// PORT-ACTION: ForceToPressShop
// Original branch: ie.m lines 3873-3878 ([currencyView setVisible:YES]).
EventActions::Flow EventActions::ForceToPressShop(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    (void)action;
    if (game._currencyView)
        game._currencyView->setVisible(true);
    return Flow::Continue;
}

// PORT-ACTION: ShoppingTutorial
// Original branch: ie.m lines 3882-3976.
EventActions::Flow EventActions::ShoppingTutorial(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    GameData* gd = GameData::sharedData();
    gd->setShoppingTutorialStage(at(action, "Stage").asInt());
    const int stage = gd->shoppingTutorialStage();
    float x         = 0.0f;
    float y         = 0.0f;
    switch (stage)
    {
    case 1:
        if (game._currencyView)
            game._currencyView->setVisible(true);
        if (game._usingIPad)
        {
            x = 230.0f;
            y = 645.0f;
        }
        else
        {
            x = gd->iphone5() ? 60.0f : 105.0f;
            y = 260.0f;
        }
        break;
    case 2:
        if (game._currencyView)
            game._currencyView->setVisible(true);
        game.killShoppingArrow();
        return Flow::Continue;
    case 3:
        if (game._currencyView)
            game._currencyView->setVisible(true);
        if (game._usingIPad)
        {
            x = 688.0f;
            y = 630.0f;
        }
        else
        {
            x = gd->iphone5() ? 345.0f : 332.0f;
            y = 260.0f;
        }
        break;
    case 20:
        if (game._currencyView)
            game._currencyView->setVisible(true);
        if (game._usingIPad)
        {
            x = 505.0f;
            y = 630.0f;
        }
        else if (gd->iphone5())
        {
            x = 282.0f;
            y = 250.0f;
        }
        else
        {
            x = 243.0f;
            y = 260.0f;
        }
        break;
    default:
        return Flow::Continue;
    }
    game.showShoppingArrowAt(ax::Vec2(x, y));
    return Flow::Continue;
}

// PORT-ACTION: Shop
// Original branch: ie.m lines 5207-5258.
EventActions::Flow EventActions::Shop(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    GameData* gd = GameData::sharedData();
    gd->setPlayerDirection(playerDirection(game._player));
    gd->setTempScreenshot(nullptr);
    // PORT: [GameData setTempScreenshot:[AWScreenshot takeAsTexture]] not done: no synchronous
    // screen capture helper exists in the port yet (tempScreenshot stays nil).
    TODO_PORT();
    gd->setInventorySceneSource("map");
    Audio::shared().playEffect("UI Open Menu.wav");
    gd->setTempShopType("Normal");
    gd->setTempShopName(at(action, "Name").asString());
    game.savePlayerPosition();
    pushSceneIfAny(Agora::scene());
    if (game._actionButton)
        game._actionButton->setEnabled(false);  // [actionButton setIsEnabled:NO]
    return Flow::Stop;  // LAB_00087d06 then return
}

}  // namespace mm
