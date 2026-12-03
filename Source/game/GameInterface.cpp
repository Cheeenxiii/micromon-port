#include "game/Game.h"

#include "core/Audio.h"
#include "core/Screenshot.h"
#include "core/Input.h"
#include "core/ObjC.h"
#include "game/Apostoli.h"
#include "game/Backpack.h"
#include "game/CircleBar.h"
#include "game/DialogManager.h"
#include "game/Guardian.h"
#include "game/IntroToGame.h"
#include "game/KeyItems.h"
#include "game/NotificationManager.h"
#include "game/PROBattleScene.h"
#include "game/Pet.h"
#include "game/PopupManager.h"
#include "game/UITutorial.h"
#include "stubs/MLinker.h"
#include "game/Event.h"
#include "game/GameData.h"
#include "game/OMap.h"
#include "game/Player.h"
#include "game/SpriteCharacter.h"
#include "ui/VirtualJoystick.h"

#include <cmath>
#include <cstdlib>

namespace
{
// -[Game checkJoystick:] constants (read from the binary).
constexpr float kStepWalk                      = 1.9f;  // DAT_0008db6c, per axis
[[maybe_unused]] constexpr float kStepVehicle  = 3.5f;  // DAT_0008db70
constexpr float kWalkFactor                    = 51.0f;
constexpr float kRunFactor                     = 80.0f;
[[maybe_unused]] constexpr float kCrackFactor  = 8.0f;
[[maybe_unused]] constexpr float kOverburdened = 9.0f;
// PROVISIONAL feet box until -[Game playerCollidesWithCollision] is translated.
constexpr float kFeetWidth  = 20.0f;
constexpr float kFeetHeight = 12.0f;

// [[CCDirector sharedDirector] pushScene:scene]. Skipped when the scene class is still a stub
// that returns nullptr (Director::pushScene asserts on null).
void pushSceneIfAny(ax::Scene* scene)
{
    if (scene)
        ax::Director::getInstance()->pushScene(scene);
}
}  // namespace

using namespace ax;

// Game methods: Interface (split by tools/codegen/split_class.py)

namespace mm
{
// PORT: -[Game updateTrainerTimers]  @ 0x00067200
void Game::updateTrainerTimers()
{
    if (_movieMode)
        return;
    if (!(_dialogManager && _dialogManager->isActive()))
    {
        GameData::sharedData()->updateTrainerTimers();
        Guardian::sharedGuardian()->update();
    }
}

// PORT: -[Game generateDebugInfo]  @ 0x00067298
void Game::generateDebugInfo()
{
    // Original is an empty method.
}

// PORT: -[Game popupWithText:]  @ 0x0006b998
void Game::popupWithText(const std::string& text0)
{
    disableButtonTouches();
    if (_popupManager)
        _popupManager->addWithText(text0);
}

// PORT: -[Game noMorePopups]  @ 0x0006b9d8
void Game::noMorePopups()
{
    enableButtonTouches();
}

// PORT: -[Game popupManagerActive]  @ 0x0006bbc0
bool Game::popupManagerActive()
{
    return _popupManager ? _popupManager->active() : false;
}

// PORT: -[Game vehicleButtonPressed]  @ 0x0006db4c
void Game::vehicleButtonPressed()
{
    if (popupManagerActive())
        return;
    auto* gd = GameData::sharedData();
    if (!gd->hasVehicle())
    {
        Audio::shared().playEffect("UI Error.wav");
        popupWithText("You don't have a vehicle yet!");
    }
    else if (!_vehicleAllowedOnThisMap)
    {
        Audio::shared().playEffect("UI Error.wav");
        popupWithText("You can't mount a vehicle here!");
    }
    else
    {
        if (!gd->usingVehicle())
        {
            gd->playerData()["UsingVehicle"] = Value(1);
            if (pet() != nullptr)
            {
                pet()->removeFromParentAndCleanup(true);
                setPet(nullptr);
            }
        }
        else
        {
            gd->playerData()["UsingVehicle"] = Value(0);
            if (_forcingB002Pet)
                gd->playerData()["CurrentPet"] = Value("B002");
            if (!objc::str(at(gd->playerData(), "CurrentPet")).empty())
                loadPet();
        }
        if (_player)
        {
            Player* player = _player;
            player->schedule([player](float) { player->loadSprite(); }, 0.3f, "loadSprite");
        }
        if (!gd->ultraLowQualityMode())
        {
            auto* tp = Sprite::createWithSpriteFrameName("TeleportAnimation1.png");
            addChild(tp, 100);
            auto* anim = Animate::create(Animation::createWithSpriteFrames(gd->getRecallAnimationFrames(), 0.03f));
            tp->runAction(Sequence::create(anim, CallFuncN::create([this](Node* n) { killSprite(n); }), nullptr));
            tp->setScale(1.0f);
            const Vec2 mp = _map ? _map->getPosition() : Vec2::ZERO;
            const Vec2 pp = _player ? _player->getPosition() : Vec2::ZERO;
            tp->setPosition(Vec2(mp.x + pp.x, mp.y + pp.y + (_usingIPad ? 50.0f : 25.0f)));
        }
        else
        {
            doFlash(Color3B(0xff, 0xff, 0xff));
        }
        Audio::shared().playEffect("SpawningSound.wav");
        _movementAllowed = false;
        schedule([this](float) { allowMovement(); }, 0.4f, "allowMovement");
        return;
    }
    // Error paths: back to idle.
    if (_player && _player->sprite())
        _player->sprite()->playAnimationAndForced("Idle", true);
    if (pet() && pet()->sprite())
        pet()->sprite()->playAnimationAndForced("Idle", true);
}

// PORT: -[Game report_memory]  @ 0x0006e164
void Game::report_memory()
{
    // Original only logged the task memory (TFLog); dropped.
}

// PORT: -[Game updateHatchingEggs]  @ 0x0006e2f4
void Game::updateHatchingEggs()
{
    GameData::sharedData()->updateEggHatchingCounters();
}

// PORT: -[Game closeQuestView]  @ 0x0006e328
void Game::closeQuestView()
{
    if (_questView)
        _questView->removeFromParentAndCleanup(true);
    showInterface();
    _questView = nullptr;
}

// PORT: -[Game showShoppingArrowAt:]  @ 0x0006e804
void Game::showShoppingArrowAt(const ax::Vec2& at0)
{
    Vec2 pos = at0;
    if (GameData::sharedData()->iphone5())
        pos.x += 56.0f;
    removeChildByTag(0x20bf, true);
    auto* arrow = Sprite::create("ApostoliMoreUpArrow.png");
    arrow->setTag(0x20bf);
    addChild(arrow, 10000);
    arrow->runAction(RepeatForever::create(Sequence::create(MoveBy::create(0.1f, Vec2(0.0f, -15.0f)),
                                                            MoveBy::create(0.1f, Vec2(0.0f, 15.0f)),
                                                            DelayTime::create(0.3f), nullptr)));
    arrow->setPosition(pos);
}

// PORT: -[Game killShoppingArrow]  @ 0x0006e9c0
void Game::killShoppingArrow()
{
    removeChildByTag(0x20bf, true);
}

// PORT: -[Game checkForInventoryCapacity]  @ 0x0006edf0
void Game::checkForInventoryCapacity()
{
    // Original is an empty method.
}

// PORT: -[Game requestReview]  @ 0x0006edf4
void Game::requestReview()
{
    unschedule("requestReview");
    if (lowercase(_mapName) == "route_2")
    {
        auto* gd = GameData::sharedData();
        if (!objc::boolValue(at(gd->playerData(), "RequestedReview")))
        {
            gd->playerData()["RequestedReview"] = Value(true);
            gd->requestReview();
        }
    }
}

// PORT: -[Game enterMicroDex]  @ 0x00071ec8
void Game::enterMicroDex()
{
    if (!_fallingFromFloorCrack && !_movieMode && _interfaceTutorial == nullptr && !_movingToMap &&
        !popupManagerActive() && !(_dialogManager && _dialogManager->isActive()))
    {
        auto* gd = GameData::sharedData();
        if (!isYes(at(gd->switches(), "HaveMLinker")))
        {
            Audio::shared().playEffect("UI Error.wav");
        }
        else
        {
            Audio::shared().playEffect("UI Open Menu.wav");
            hideInterface();
            // PORT: [[CCDirector sharedDirector] drawScene] omitted (forced a render before the screenshot).
            saveMapData();
            gd->setPlayerPosition(_player ? _player->getPosition() : Vec2::ZERO);
            gd->setPlayerDirection(_player->sprite()->direction());
            gd->setExtraPostion(Vec2::ZERO);
            gd->setPartyMenuSource("MAP");
            gd->setTempScreenshot(takeScreenshotTexture());
            savePlayerPosition();
            pushSceneIfAny(MLinker::scene());
        }
    }
}

// PORT: -[Game openInventory]  @ 0x000721f0
void Game::openInventory()
{
    unschedule("openInventory");
    if (!(_dialogManager && _dialogManager->isActive()))
    {
        Audio::shared().playEffect("UI Open Menu.wav");
        auto* gd = GameData::sharedData();
        gd->setTempScreenshot(takeScreenshotTexture());
        gd->setInventorySceneSource("map");
        savePlayerPosition();
        pushSceneIfAny(Backpack::scene());
    }
}

// PORT: -[Game enterBackpack]  @ 0x00072368
void Game::enterBackpack()
{
    if (!_fallingFromFloorCrack && !_movieMode && _interfaceTutorial == nullptr)
    {
        if (!isYes(at(GameData::sharedData()->switches(), "HaveBackpack")))
        {
            Audio::shared().playEffect("UI Error.wav");
            return;
        }
        if (!(_dialogManager && _dialogManager->isActive()))
        {
            if (_movingToMap)
                return;
            if (!popupManagerActive())
            {
                Audio::shared().playEffect("UI Open Menu.wav");
                saveMapData();
                if (_actionButton)
                    _actionButton->setVisible(false);
                if (_teleportMenu)
                    _teleportMenu->setVisible(false);
                hideInterface();
                schedule([this](float) { openInventory(); }, 0.001f, "openInventory");
            }
        }
    }
}

// PORT: -[Game reportMemoryUsage]  @ 0x00073584
void Game::reportMemoryUsage()
{
    unschedule("reportMemoryUsage");
}

// PORT: -[Game toBattle]  @ 0x00077250
void Game::toBattle()
{
    // Original is an empty method.
}

// PORT: -[Game questProgressNotificationFrom:to:andQuest:]  @ 0x00089f18
void Game::questProgressNotificationFromToAndQuest(int from0, int to1, int quest2)
{
    if (from0 == to1)
        return;
    auto* gd = GameData::sharedData();
    const std::string desc =
        objc::str(at(asMap(at(asList(at(gd->questData(), "Quests")), quest2)), "ShortDescription"));
    if (to1 == 1)
    {
        if (_notificationManager)
            _notificationManager->addNotificationWithLinesAndIconAndSoundAndDurationAndBackgroundAndHeader(
                ValueVector{Value(nsformat("Completed: %@", desc))}, "", "QuestAchievement.mp3", 2.5f,
                "Notification.png", "NotificationHeader_QuestCompleted.png");
        const int completed = gd->completedQuests();
        const int total     = gd->totalQuests();
        float progress      = static_cast<float>(static_cast<double>(completed) * (100.0 / static_cast<double>(total)));
        if (total == completed)
            progress = 100.0f;
        gd->playerData()["Progress"] = Value(progress);
        gd->addCompletedQuest(quest2);
    }
    else if (to1 == 0)
    {
        if (_notificationManager)
            _notificationManager->addNotificationWithLinesAndIconAndSoundAndDurationAndBackgroundAndHeader(
                ValueVector{Value(nsformat("Assigned: %@", desc))}, "", "QuestAchievement.mp3", 2.5f,
                "Notification.png", "NotificationHeader_QuestReceived.png");
        gd->addIncompleteQuest(quest2);
    }
}

// PORT: -[Game questsMenuGone]  @ 0x0008a20c
void Game::questsMenuGone()
{
    _questSceneActive = false;
}

// PORT: -[Game goToMenu]  @ 0x0008a220
void Game::goToMenu()
{
    if (!_dayTransitionActive && !_questSceneActive)
    {
        if (_dialogManager && _dialogManager->isActive())
            return;
        if (!_shopSceneActive)
            saveMapData();
    }
}

// PORT: -[Game goToQuests]  @ 0x0008a2a8
void Game::goToQuests()
{
    if (_dayTransitionActive)
        return;
    if (_questSceneActive)
    {
        if (_actionButton)
            _actionButton->setVisible(true);
        if (_keyItems)
            _keyItems->setVisible(true);
        if (_backpackButton)
            _backpackButton->setVisible(true);
        if (_microDexButton)
            _microDexButton->setVisible(true);
        _questSceneActive = false;
        if (_questButtonMenu)
            _questButtonMenu->runAction(MoveBy::create(0.2f, Vec2(259.0f, 0.0f)));
        Audio::shared().playEffect("closemenu.wav");
        return;
    }
    if (!(_dialogManager && _dialogManager->isActive()) && !_shopSceneActive && !_usingConfirmationBox)
    {
        Audio::shared().playEffect("openmenu.wav");
        if (_actionButton)
            _actionButton->setVisible(false);
        if (_keyItems)
            _keyItems->setVisible(false);
        if (_backpackButton)
            _backpackButton->setVisible(false);
        if (_microDexButton)
            _microDexButton->setVisible(false);
        _questSceneActive = true;
    }
}

// PORT: -[Game createMenuButton]  @ 0x0008a5ac
void Game::createMenuButton()
{
    auto* item    = MenuItemImage::create("MenuButton1.png", "MenuButton2.png", [this](ax::Object*) { goToMenu(); });
    const Size cs = item->getContentSize();
    // Quirk kept: 480 is a literal in the original, not the window width.
    item->setPosition(Vec2(480.0f - cs.width * 0.5f, cs.height * 0.5f));
    auto* menu = Menu::create(item, nullptr);
    menu->setPosition(Vec2::ZERO);
    addChild(menu, 100);
}

// PORT: -[Game createQuestButton]  @ 0x0008a6cc
void Game::createQuestButton()
{
    auto* item    = MenuItemImage::create("61.png", "62.png", [this](ax::Object*) { goToQuests(); });
    const Size cs = item->getContentSize();
    item->setPosition(Vec2(480.0f - cs.width * 0.5f, 144.0f));
    item->setTag(10);
    _questButtonMenu = Menu::create(item, nullptr);
    _questButtonMenu->setPosition(Vec2::ZERO);
    addChild(_questButtonMenu, 2000);
    _questButtonMenu->setVisible(false);
}

// PORT: -[Game movePet:andDirection:andTime:]  @ 0x0008fbb4
void Game::movePetAndDirectionAndTime(const std::string& direction0, const ax::Vec2& amount1, float time2)
{
    // The pet replays the player's moves with a delay: _queuedPetSteps is a FIFO of
    // [direction, distance] (initially 32 x ["Wait"]).
    const bool horizontal = direction0 == "Right" || direction0 == "Left";
    const bool vertical   = direction0 == "Up" || direction0 == "Down";
    if ((!horizontal && !vertical) || _queuedPetSteps.empty())
        return;
    const float dist        = std::abs((horizontal ? amount1.x : amount1.y) * time2);
    const ValueVector& step = asList(_queuedPetSteps.front());
    const float stepDist    = step.size() < 2 ? dist : step[1].asFloat();
    Pet* pt                 = pet();
    if (pt)
        pt->executeMoveWithDistance(step.empty() ? std::string() : step[0].asString(), stepDist);
    _queuedPetSteps.erase(_queuedPetSteps.begin());
    _queuedPetSteps.push_back(Value(ValueVector{Value(direction0), Value(dist)}));
    if (pt && pt->sprite())
        pt->sprite()->playAnimationAndForced(horizontal && !_playerRunning ? "Walk" : "Run", false);
}

// PORT: -[Game triggerRareBattle]  @ 0x0009c604
void Game::triggerRareBattle()
{
    AXLOGD("RARE MONSTER FIGHT");
    unschedule("triggerRareBattle");
    const int regionID = getRegionID();
    AXLOGD("REGION ID: {}", regionID);
    ValueVector rareMonsters;
    ValueVector items;
    auto* gd              = GameData::sharedData();
    int baseLevel         = 0;  // PORT: uninitialised in the original on the error paths; 0 is the intended value.
    const Value& regionsV = at(asMap(at(gd->mapPropertyData(), _mapName)), "Regions");
    if (regionsV.getType() == Value::Type::NONE)
    {
        AXLOGD("ERROR: No Regions data field found for map {}", _mapName);
    }
    else
    {
        const ValueVector& regions = asList(regionsV);
        if (regionID >= 0 && static_cast<size_t>(regionID) < regions.size())
        {
            const ValueMap& region = asMap(at(regions, regionID));
            if (region.find("RareMonsters") == region.end())
            {
                AXLOGD("ERROR: No RareMonsters entry found for map {}.", _mapName);
            }
            else
            {
                const ValueVector& rm = asList(at(region, "RareMonsters"));
                rareMonsters.insert(rareMonsters.end(), rm.begin(), rm.end());
                if (region.find("RareMonsterBaseLevel") == region.end())
                {
                    AXLOGD("ERROR: No RareMonsterBaseLevel entry found for map {}.", _mapName);
                }
                else
                {
                    baseLevel = objc::intValue(at(region, "RareMonsterBaseLevel"));
                    if (region.find("Items") == region.end())
                    {
                        AXLOGD("ERROR: No Items entry found for map {}.", _mapName);
                    }
                    else
                    {
                        const ValueVector& it = asList(at(region, "Items"));
                        items.insert(items.end(), it.begin(), it.end());
                    }
                }
            }
        }
        else
        {
            AXLOGD("ERROR: No Regions data field found for map {}", _mapName);
        }
    }
    // (The Items entry is read but never used afterwards in the original.)
    if (rareMonsters.empty())
        rareMonsters.push_back(Value("Pococo"));
    if (baseLevel < 1)
        baseLevel = 2;
    const std::string mobName = objc::str(at(rareMonsters, randomUniform(static_cast<uint32_t>(rareMonsters.size()))));
    const uint32_t levelBonus = randomUniform(3);
    auto& battleInfo          = gd->tempBattleInformation();
    battleInfo["BattleType"]  = Value(0);
    battleInfo["Shiny"]       = Value("NO");
    battleInfo["Sleeping"]    = Value("NO");
    battleInfo["Bumped"]      = Value("NO");
    int level                 = baseLevel + static_cast<int>(levelBonus);
    if (level < 1)
        level = 2;
    if (level > 99)
        level = 99;
    const Value& terrain    = at(asMap(at(gd->mapPropertyData(), _mapName)), "TerrainElement");
    std::string terrainName = "Normal";
    if (terrain.getType() != Value::Type::NONE)
    {
        // [[x lowercaseString] capitalizedString]
        terrainName   = lowercase(objc::str(terrain));
        bool wordHead = true;
        for (char& c : terrainName)
        {
            if (wordHead && c >= 'a' && c <= 'z')
                c = static_cast<char>(c - 'a' + 'A');
            wordHead = (c == ' ');
        }
    }
    battleInfo["TerrainElement"] = Value(terrainName);
    grassesMovedLongAgo();
    if (!_grassBattlesAllowed)
        return;
    saveMapData();
    _enteringBattle = true;
    int growth      = static_cast<int>(randomUniform(5)) + 6;
    if (growth > 10)
        growth = 10;
    ValueMap mob = gd->generateDataForMicromonWithLevelAndGrowthRate(mobName, level, growth);
    AXLOGD("WOULD FIGHT RARE");
    if (lowercase(objc::str(at(mob, "Name"))) == "b002")
        _foughtWithB002 = true;
    gd->setTemp_mob_data(mob);
    battleInfo["BGM"]        = Value("BattleBGM_Grass.mp3");
    battleInfo["Background"] = at(asMap(at(gd->mapPropertyData(), _mapName)), "BattleBG");
    Audio::shared().playEffect("SpotBattle.wav");
    createBubblexOnTargetOfType("Player", "battle");
    if (_player && _player->sprite() && _player->sprite()->sprite())
        _player->sprite()->sprite()->stopAllActions();
    runAction(ScaleTo::create(0.2f, 1.6f));
    schedule([this](float) { transitionToBattle(); }, 0.35f, "transitionToBattle");
}

// PORT: -[Game enterBattle]  @ 0x000a5500
void Game::enterBattle()
{
    unschedule("enterBattle");
    unschedule("transitionToBattle");
    unschedule("battleLoading");
    _grassBattlesAllowed = false;
    // PORT: [_joystick setIsActive:NO]: the touch joystick (VirtualJoystick) is replaced by mm::Input.
    Input::shared().setTouchStick(false, 0);
    if (_joystickbase)
    {
        _joystickbase->setPosition(Vec2(-500.0f, -500.0f));
        _joystickbase->setScale(0.01f);
    }
    if (_staminaBar)
        _staminaBar->setVisible(false);
    auto* gd = GameData::sharedData();
    if (_player && _player->sprite())
        gd->setPlayerDirection(_player->sprite()->direction());
    gd->setMapName(_mapName);
    gd->clearPartyStatusEffects();
    ax::Scene* next = nullptr;
    if (!_toReVaitheBattle)
    {
        if (auto* sc = PROBattleScene::scene())
            next = TransitionSplitCols::create(0.8f, sc);
    }
    else
    {
        _toReVaitheBattle = false;
        if (auto* sc = IntroToGame::scene())
            next = TransitionFade::create(0.3f, sc);
    }
    pushSceneIfAny(next);
}

// PORT: -[Game goToShopMessage]  @ 0x000a597c
void Game::goToShopMessage()
{
    if (!_canGoToShopMessage)
    {
        if (!_goToShopMessageScheduled)
        {
            _goToShopMessageScheduled = true;
            schedule([this](float) { allowGoToShopMessage(); }, 1.5f, "allowGoToShopMessage");
        }
    }
    else
    {
        if (_dialogManager)
            _dialogManager->displayDialogWithTextAndPositionAndPortraitAndNameAndPortraitDirection(
                "Go to the shop for your starter items first!", "Bottom", "", "", "");
        if (_actionButton)
            _actionButton->setVisible(false);
        if (_keyItems)
            _keyItems->setVisible(false);
        if (_backpackButton)
            _backpackButton->setVisible(false);
        if (_microDexButton)
            _microDexButton->setVisible(false);
        if (_questButtonMenu)
            _questButtonMenu->setVisible(false);
        hideStaminaBar();
        _canGoToShopMessage = false;
    }
}

// PORT: -[Game allowGoToShopMessage]  @ 0x000a5ab8
void Game::allowGoToShopMessage()
{
    _canGoToShopMessage       = true;
    _goToShopMessageScheduled = false;
    unschedule("allowGoToShopMessage");
}

// PORT: -[Game totalItems]  @ 0x000a7680
int Game::totalItems()
{
    int total = 0;
    for (int i = 0; i != 4; ++i)
        total += amountForCategory(i);
    return total;
}

// PORT: -[Game closeInventoryScene]  @ 0x000a7868
void Game::closeInventoryScene()
{
    showInterface();
}

// PORT: -[Game updatePetZOrder]  @ 0x000a7d58
void Game::updatePetZOrder()
{
    if (pet() == nullptr)
        return;
    const float petY    = pet()->getPositionY();
    const float playerY = _player ? _player->getPositionY() : 0.0f;
    if (playerY <= petY)
    {
        if (!_petOnTop)
            return;
        _petOnTop = false;
        _interactiveLayer->reorderChild(pet(), 1);
    }
    else
    {
        if (_petOnTop)
            return;
        _petOnTop = true;
        _interactiveLayer->reorderChild(pet(), 3);
    }
}

// PORT: -[Game dismissInterfaceTutorial]  @ 0x000aa304
void Game::dismissInterfaceTutorial()
{
    if (_interfaceTutorial == nullptr)
        return;
    _interfaceTutorial->removeFromParentAndCleanup(true);
    setInterfaceTutorial(nullptr);
    if (_tempEventToRunAfterDialog == nullptr)
        return;
    interpretEvent(_tempEventToRunAfterDialog);
}

}  // namespace mm
