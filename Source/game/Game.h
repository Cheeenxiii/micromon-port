#pragma once

#include "core/Compat.h"
#include "game/Forward.h"
#include "world/Collisions.h"
#include "game/Aguja.h"
#include "game/Bubblex.h"
#include "game/Foam.h"
#include "game/Grass.h"
#include "game/WaterGlow.h"

namespace mm
{
struct EventActions;  // event-script action handlers (Source/game/EventActions*.cpp)

class Game : public ax::Layer
{
    friend struct EventActions;

public:
    Game()           = default;
    ~Game() override = default;

    void thereWasNoConfirmationBox();                               // -[Game thereWasNoConfirmationBox]
    void updateTrainerTimers();                                     // -[Game updateTrainerTimers]
    void generateDebugInfo();                                       // -[Game generateDebugInfo]
    bool init() override;                                           // -[Game init]
    void showNowSavingForAutoSave();                                // -[Game showNowSavingForAutoSave]
    void checkForQueuedSupportData();                               // -[Game checkForQueuedSupportData]
    void loadSpawnPoints();                                         // -[Game loadSpawnPoints]
    void startCheckingForPlayerStuck();                             // -[Game startCheckingForPlayerStuck]
    void checkForPlayerStuck();                                     // -[Game checkForPlayerStuck]
    bool isPlayerStuck();                                           // -[Game isPlayerStuck]
    bool isPointWalkable(const ax::Vec2& walkable0);                // -[Game isPointWalkable:]
    void gah();                                                     // -[Game gah]
    void loadCanisterSystem();                                      // -[Game loadCanisterSystem]
    void spawnSmokeAt(const ax::Vec2& at0);                         // -[Game spawnSmokeAt:]
    void popupWithText(const std::string& text0);                   // -[Game popupWithText:]
    void noMorePopups();                                            // -[Game noMorePopups]
    void disableButtonTouches();                                    // -[Game disableButtonTouches]
    void enableButtonTouches();                                     // -[Game enableButtonTouches]
    bool popupManagerActive();                                      // -[Game popupManagerActive]
    bool getParticleOnGrassThatIsVibrating(bool vibrating0);        // -[Game getParticleOnGrassThatIsVibrating:]
    void loadPopupManager();                                        // -[Game loadPopupManager]
    void spawnGreenParticlesAt(const ax::Vec2& at0);                // -[Game spawnGreenParticlesAt:]
    void spawnTopGreenParticlesAt(const ax::Vec2& at0);             // -[Game spawnTopGreenParticlesAt:]
    void loadLeaves();                                              // -[Game loadLeaves]
    void loadFlorcitas();                                           // -[Game loadFlorcitas]
    void loadHypnos();                                              // -[Game loadHypnos]
    void updateHypnos();                                            // -[Game updateHypnos]
    void enableActionButton();                                      // -[Game enableActionButton]
    void disableActionButton();                                     // -[Game disableActionButton]
    void checkSafariTimerFinished();                                // -[Game checkSafariTimerFinished]
    void loadVehicleMenu();                                         // -[Game loadVehicleMenu]
    void vehicleButtonPressed();                                    // -[Game vehicleButtonPressed]
    void report_memory();                                           // -[Game report_memory]
    void checkOrientation();                                        // -[Game checkOrientation]
    void loadNotifications();                                       // -[Game loadNotifications]
    void updateHatchingEggs();                                      // -[Game updateHatchingEggs]
    void closeQuestView();                                          // -[Game closeQuestView]
    int randomMobIDFromString(const std::string& string0);          // -[Game randomMobIDFromString:]
    std::string monsterInfoFromString(const std::string& string0);  // -[Game monsterInfoFromString:]
    void loadStairs();                                              // -[Game loadStairs]
    void showShoppingArrowAt(const ax::Vec2& at0);                  // -[Game showShoppingArrowAt:]
    void killShoppingArrow();                                       // -[Game killShoppingArrow]
    const ax::ValueMap* currentStair();                             // -[Game currentStair]
    void e();                                                       // -[Game e]
    void checkForInventoryCapacity();                               // -[Game checkForInventoryCapacity]
    void requestReview();                                           // -[Game requestReview]
    void onEnter() override;                                        // -[Game onEnter]
    void interpretAutomaticEvents();                                // -[Game interpretAutomaticEvents]
    void loadWaterGlows();                                          // -[Game loadWaterGlows]
    void onExit() override;                                         // -[Game onExit]
    void playRunningSound();                                        // -[Game playRunningSound]
    void loadDexAndBackpackButtons();                               // -[Game loadDexAndBackpackButtons]
    void enterMicroDex();                                           // -[Game enterMicroDex]
    void openInventory();                                           // -[Game openInventory]
    void enterBackpack();                                           // -[Game enterBackpack]
    void checkAutoBGM();                                            // -[Game checkAutoBGM]
    void checkForCPAd();                                            // -[Game checkForCPAd]
    void loadRectCollisions();                                      // -[Game loadRectCollisions]
    void loadRegions();                                             // -[Game loadRegions]
    void reportMemoryUsage();                                       // -[Game reportMemoryUsage]
    void loadEntradas();                                            // -[Game loadEntradas]
    void loadBackpackBar();                                         // -[Game loadBackpackBar]
    void loadEncounterLeaves();                                     // -[Game loadEncounterLeaves]
    void loadGrassBlocks();                                         // -[Game loadGrassBlocks]
    void loadGrassPatches();                                        // -[Game loadGrassPatches]
    void loadGrassEncounters();                                     // -[Game loadGrassEncounters]
    void assignMonstersToGrasses();                                 // -[Game assignMonstersToGrasses]
    void assignMonsterToGrass(ax::Object* grass0);                  // -[Game assignMonsterToGrass:]
    void loadGrasses();                                             // -[Game loadGrasses]
    void loadEncounters();                                          // -[Game loadEncounters]
    int getRegionID();                                              // -[Game getRegionID]
    ax::ValueMap getCurrentRegionData();                            // -[Game getCurrentRegionData]
    ax::Object* getCurrentRegionForGrass(ax::Object* grass0);       // -[Game getCurrentRegionForGrass:]
    int chanceForItemsInRegion();                                   // -[Game chanceForItemsInRegion]
    int chanceForNothingInRegion();                                 // -[Game chanceForNothingInRegion]
    void toBattle();                                                // -[Game toBattle]
    void hideMeta();                                                // -[Game hideMeta]
    void createCollisions();                                        // -[Game createCollisions]
    void dayTransition(const std::string& transition0);             // -[Game dayTransition:]
    void recoverFromDayTransition();                                // -[Game recoverFromDayTransition]
    void executeDayChange();                                        // -[Game executeDayChange]
    void createActionButton();                                      // -[Game createActionButton]
    void buttonPressed(ax::Object* pressed0);                       // -[Game buttonPressed:]
    void actionButtonPressed();                                     // -[Game actionButtonPressed]
    bool interpretCondition(const ax::ValueVector& condition0);     // -[Game interpretCondition:]
    void executeQuestSignalChange(const ax::ValueVector& change0);  // -[Game executeQuestSignalChange:]
    void interpretEvent(Event* event0);                             // -[Game interpretEvent:]
    void activatePuzzleMode();                                      // -[Game activatePuzzleMode]
    void cancelPuzzleMode();                                        // -[Game cancelPuzzleMode]
    void completePuzzle();                                          // -[Game completePuzzle]
    void questProgressNotificationFromToAndQuest(int from0,
                                                 int to1,
                                                 int quest2);  // -[Game questProgressNotificationFrom:to:andQuest:]
    void questsMenuGone();                                     // -[Game questsMenuGone]
    void goToMenu();                                           // -[Game goToMenu]
    void removeFromParent(ax::Object* parent0);                // -[Game removeFromParent:]
    void goToQuests();                                         // -[Game goToQuests]
    void saveMapData();                                        // -[Game saveMapData]
    void createMenuButton();                                   // -[Game createMenuButton]
    void createQuestButton();                                  // -[Game createQuestButton]
    void createParticles();                                    // -[Game createParticles]
    void updateParticles();                                    // -[Game updateParticles]
    void registerWithTouchDispatcher();                        // -[Game registerWithTouchDispatcher]
    void setViewpointCenter(const ax::Vec2& center0);          // -[Game setViewpointCenter:]
    void perfectCamera();                                      // -[Game perfectCamera]
    void allowMovement();                                      // -[Game allowMovement]
    void badgeExplosionSound();                                // -[Game badgeExplosionSound]
    void perfectCameraForIpad();                               // -[Game perfectCameraForIpad]
    void checkJoystick(float joystick0);                       // -[Game checkJoystick:]
    void killNode(ax::Object* node0);                          // -[Game killNode:]
    void movePetAndDirectionAndTime(const std::string& direction0,
                                    const ax::Vec2& amount1,
                                    float time2);                           // -[Game movePet:andDirection:andTime:]
    void allowGrassBattles();                                               // -[Game allowGrassBattles]
    void createEventIconAt(const std::string& icon0, const ax::Vec2& at1);  // -[Game createEventIcon:at:]
    bool playerCollidesWithCollision();                                     // -[Game playerCollidesWithCollision]
    void interpretPushWithDirectionMatrixPoint(const std::string& direction0,
                                               int point1);           // -[Game interpretPushWithDirection:matrixPoint:]
    ax::Rect getBodyRectForDirection(const std::string& direction0);  // -[Game getBodyRectForDirection:]
    bool rectCollidesWithCollision(const ax::Rect& collision0);       // -[Game rectCollidesWithCollision:]
    void updateGrassZ();                                              // -[Game updateGrassZ]
    ax::Rect playerViewRect();                                        // -[Game playerViewRect]
    int isPlayerWithinGrassBlock();                                   // -[Game isPlayerWithinGrassBlock]
    void updateAgujaZ();                                              // -[Game updateAgujaZ]
    void transferToMapWithPositionAndDirection(
        const std::string& map0,
        const ax::Vec2& position1,
        const std::string& direction2);                      // -[Game transferToMap:withPosition:andDirection:]
    void sendPlayerBack(const ax::Vec2& back0);              // -[Game sendPlayerBack:]
    Event* eventCollidesWith(const ax::Rect& with0);         // -[Game eventCollidesWith:]
    Event* signCollidesWith(const ax::Rect& with0);          // -[Game signCollidesWith:]
    Event* eventOverlapsWith(const ax::Rect& with0);         // -[Game eventOverlapsWith:]
    ax::Rect getFrontOfPlayer();                             // -[Game getFrontOfPlayer]
    bool checkOutsideBounds(const ax::Vec2& bounds0);        // -[Game checkOutsideBounds:]
    void createEvents();                                     // -[Game createEvents]
    bool canCreateEventWithData(const ax::ValueMap& data0);  // -[Game canCreateEventWithData:]
    void createMapSprites();                                 // -[Game createMapSprites]
    void createIcons();                                      // -[Game createIcons]
    void checkForCostas();                                   // -[Game checkForCostas]
    void fixOla(ax::Object* ola0);                           // -[Game fixOla:]
    void interpretEvents();                                  // -[Game interpretEvents]
    void interpretActionFromEvent(const ax::ValueVector& action0,
                                  const ax::ValueMap& event1);  // -[Game interpretAction:fromEvent:]
    int interpretDirection(const std::string& direction0);      // -[Game interpretDirection:]
    void updateCamera();                                        // -[Game updateCamera]
    ax::Vec2 tileCoordForPosition(const ax::Vec2& position0);   // -[Game tileCoordForPosition:]
    void killSprite(ax::Object* sprite0);                       // -[Game killSprite:]
    void spawnJoystickSplash(const ax::Vec2& splash0);          // -[Game spawnJoystickSplash:]
    void joystick();                                            // -[Game joystick]
    void ccTouchesBeganWithEvent(ax::Object* began0,
                                 const ax::ValueVector& event1);  // -[Game ccTouchesBegan:withEvent:]
    void ccTouchesMovedWithEvent(ax::Object* moved0,
                                 const ax::ValueVector& event1);  // -[Game ccTouchesMoved:withEvent:]
    void ccTouchesEndedWithEvent(ax::Object* ended0,
                                 const ax::ValueVector& event1);  // -[Game ccTouchesEnded:withEvent:]
    void checkForFloorSwitchesWithEvent(Event* event0);           // -[Game checkForFloorSwitchesWithEvent:]
    void checkForBoxPuzzleCompletion();                           // -[Game checkForBoxPuzzleCompletion]
    bool boxTrackCollidesWith(const ax::Rect& with0);             // -[Game boxTrackCollidesWith:]
    void enterMapBlackTransition();                               // -[Game enterMapBlackTransition]
    void exitMapBlackTransition();                                // -[Game exitMapBlackTransition]
    void executeMapTransition();                                  // -[Game executeMapTransition]
    void checkPlayerCollisionWithGrass();                         // -[Game checkPlayerCollisionWithGrass]
    void spawnCanisterParticleForIndex(int index0);               // -[Game spawnCanisterParticleForIndex:]
    void killParticleSprite();                                    // -[Game killParticleSprite]
    void transitionToBattle();                                    // -[Game transitionToBattle]
    void triggerGrassBattle();                                    // -[Game triggerGrassBattle]
    void triggerBattleForGrass(const std::string& grass0);        // -[Game triggerBattleForGrass:]
    void triggerRareBattle();                                     // -[Game triggerRareBattle]
    void battleLoading();                                         // -[Game battleLoading]
    int getRandomIncomingMob();                                   // -[Game getRandomIncomingMob]
    void reportGrassStatus();                                     // -[Game reportGrassStatus]
    void addTimerForGrass(int grass0);                            // -[Game addTimerForGrass:]
    void updateTimerForGrasses();                                 // -[Game updateTimerForGrasses]
    void recoverOneGrassFromOld(int old0);                        // -[Game recoverOneGrassFromOld:]
    void checkForFootprints();                                    // -[Game checkForFootprints]
    void spawnFootprintAtWithDirection(const ax::Vec2& at0,
                                       const std::string& direction1);  // -[Game spawnFootprintAt:withDirection:]
    void removeSpriteFromParent(ax::Object* parent0);                   // -[Game removeSpriteFromParent:]
    bool insideFootprintAera(const ax::Vec2& aera0);                    // -[Game insideFootprintAera:]
    void checkForSkyLighting();                                         // -[Game checkForSkyLighting]
    void checkForFoam();                                                // -[Game checkForFoam]
    void updateFoam();                                                  // -[Game updateFoam]
    bool isPointInsideScreen(const ax::Vec2& screen0);                  // -[Game isPointInsideScreen:]
    void checkForClouds();                                              // -[Game checkForClouds]
    void updateCloudsFromPlayerPosition();                              // -[Game updateCloudsFromPlayerPosition]
    void checkForCustoms();                                             // -[Game checkForCustoms]
    void updateSkyParticles();                                          // -[Game updateSkyParticles]
    void spawnAeraCloudAt(const ax::Vec2& at0);                         // -[Game spawnAeraCloudAt:]
    void updateAeraClouds();                                            // -[Game updateAeraClouds]
    void killAeraCloud(ax::Object* cloud0);                             // -[Game killAeraCloud:]
    void checkForWind();                                                // -[Game checkForWind]
    void relocateWind(ax::Object* wind0);                               // -[Game relocateWind:]
    void updateTilesFromPlayerPosition();                               // -[Game updateTilesFromPlayerPosition]
    void leavingMap();                                                  // -[Game leavingMap]
    void checkForAgujas();                                              // -[Game checkForAgujas]
    void updateAgujaLowering();                                         // -[Game updateAgujaLowering]
    void checkForIcebergs();                                            // -[Game checkForIcebergs]
    void checkForSeagulls();                                            // -[Game checkForSeagulls]
    void spawnSeagull();                                                // -[Game spawnSeagull]
    void checkForLavaGlow();                                            // -[Game checkForLavaGlow]
    void checkForMagmaSparks();                                         // -[Game checkForMagmaSparks]
    void spawnMagmaSparkAtRandom(bool random0);                         // -[Game spawnMagmaSparkAtRandom:]
    void killMagmaSpark(ax::Object* spark0);                            // -[Game killMagmaSpark:]
    void killSeagull(ax::Object* seagull0);                             // -[Game killSeagull:]
    void checkLavaBubbles();                                            // -[Game checkLavaBubbles]
    void checkForGrassView();                                           // -[Game checkForGrassView]
    void executeGrassViewChangeWhereVisibleAreAndInvisiblesAre(
        ax::Object* are0,
        ax::Object* are1);                          // -[Game executeGrassViewChangeWhereVisibleAre:andInvisiblesAre:]
    void killEncounterLeaves(ax::Object* leaves0);  // -[Game killEncounterLeaves:]
    void spawnEncounterLeaves();                    // -[Game spawnEncounterLeaves]
    void allowSpawnEncounterLeaves();               // -[Game allowSpawnEncounterLeaves]
    void checkForPlayerBehindHUD();                 // -[Game checkForPlayerBehindHUD]
    void checkForSkyEmitter();                      // -[Game checkForSkyEmitter]
    void loadTeleportButton();                      // -[Game loadTeleportButton]
    void teleportInterface();                       // -[Game teleportInterface]
    void loadStaminaBar();                          // -[Game loadStaminaBar]
    void followStaminaBar();                        // -[Game followStaminaBar]
    void displayStaminaBar();                       // -[Game displayStaminaBar]
    void hideStaminaBar();                          // -[Game hideStaminaBar]
    void recoverFromWeakStamina();                  // -[Game recoverFromWeakStamina]
    void recoverStamina();                          // -[Game recoverStamina]
    void checkForEventZPosition();                  // -[Game checkForEventZPosition]
    void changeActionButtonState(const std::string& state0);          // -[Game changeActionButtonState:]
    void confirmationBoxReported();                                   // -[Game confirmationBoxReported]
    void checkForPressedActionButton();                               // -[Game checkForPressedActionButton]
    void loadWalkSmokeEmitter();                                      // -[Game loadWalkSmokeEmitter]
    void allowWalkSmoke();                                            // -[Game allowWalkSmoke]
    void spawnWalkSmoke();                                            // -[Game spawnWalkSmoke]
    void killSmokeSprite(ax::Object* sprite0);                        // -[Game killSmokeSprite:]
    void loadKeyItems();                                              // -[Game loadKeyItems]
    ax::Size getMapSize();                                            // -[Game getMapSize]
    void closeMessageBox();                                           // -[Game closeMessageBox]
    void displayBubbleOfType(const std::string& type0);               // -[Game displayBubbleOfType:]
    void savePlayerPosition();                                        // -[Game savePlayerPosition]
    void removeBubble();                                              // -[Game removeBubble]
    void enterBattle();                                               // -[Game enterBattle]
    void demoBlockMessage();                                          // -[Game demoBlockMessage]
    void allowDemoBlockMessage();                                     // -[Game allowDemoBlockMessage]
    void goToShopMessage();                                           // -[Game goToShopMessage]
    void allowGoToShopMessage();                                      // -[Game allowGoToShopMessage]
    void cleanCache();                                                // -[Game cleanCache]
    void createBalanceObjects();                                      // -[Game createBalanceObjects]
    void beginBalanceSequence();                                      // -[Game beginBalanceSequence]
    ax::Object* closestBalanceStartPoint();                           // -[Game closestBalanceStartPoint]
    ax::Object* closestBalanceEndPoint();                             // -[Game closestBalanceEndPoint]
    ax::Object* balanceAxis();                                        // -[Game balanceAxis]
    void updateBalanceLogic();                                        // -[Game updateBalanceLogic]
    ax::Rect balanceRectForDirection(const std::string& direction0);  // -[Game balanceRectForDirection:]
    void accelerometerDidAccelerate(ax::Object* accelerometer0,
                                    ax::Object* accelerate1);      // -[Game accelerometer:didAccelerate:]
    void playerBalanceWalk();                                      // -[Game playerBalanceWalk]
    void balanceDirectionChosen(const std::string& chosen0);       // -[Game balanceDirectionChosen:]
    void changeWindDirection();                                    // -[Game changeWindDirection]
    ax::Vec2 balanceJumpByPointToEnd(ax::Object* end0);            // -[Game balanceJumpByPointToEnd:]
    void balancePlayerFallOfType(int type0);                       // -[Game balancePlayerFallOfType:]
    void hideInterface();                                          // -[Game hideInterface]
    void showInterface();                                          // -[Game showInterface]
    void fadeOut();                                                // -[Game fadeOut]
    void fadeIn();                                                 // -[Game fadeIn]
    void repositionPlayerAtBalanceCheckPoint();                    // -[Game repositionPlayerAtBalanceCheckPoint]
    void recoverFromBalanceSequence();                             // -[Game recoverFromBalanceSequence]
    void loseBalanceMode();                                        // -[Game loseBalanceMode]
    void unlockBalanceAcceleration();                              // -[Game unlockBalanceAcceleration]
    void createFloorCracks();                                      // -[Game createFloorCracks]
    void loadCrackCheckpoints();                                   // -[Game loadCrackCheckpoints]
    void updateFloorCrackLogic();                                  // -[Game updateFloorCrackLogic]
    int playerOnWhatCrack();                                       // -[Game playerOnWhatCrack]
    void breakCurrentFloorCrack();                                 // -[Game breakCurrentFloorCrack]
    void recoverFromFloorCrackFall();                              // -[Game recoverFromFloorCrackFall]
    void resetAllFloorCracks();                                    // -[Game resetAllFloorCracks]
    int totalItems();                                              // -[Game totalItems]
    int amountForCategory(int category0);                          // -[Game amountForCategory:]
    void playerFloorCrackFall();                                   // -[Game playerFloorCrackFall]
    void closeInventoryScene();                                    // -[Game closeInventoryScene]
    void checkForCrackCheckpoints();                               // -[Game checkForCrackCheckpoints]
    ax::Object* currentGrassBlock();                               // -[Game currentGrassBlock]
    ax::Object* cocos2DScreenShot();                               // -[Game cocos2DScreenShot]
    void loadPet();                                                // -[Game loadPet]
    void loadQueuedPetSteps();                                     // -[Game loadQueuedPetSteps]
    void updatePetZOrder();                                        // -[Game updatePetZOrder]
    void reloadAvatarSprite();                                     // -[Game reloadAvatarSprite]
    void reloadPetSprite();                                        // -[Game reloadPetSprite]
    void loadEagleMap();                                           // -[Game loadEagleMap]
    void loadCurrencyView();                                       // -[Game loadCurrencyView]
    void loadInfiniteDessertLayer();                               // -[Game loadInfiniteDessertLayer]
    void checkForOverburden();                                     // -[Game checkForOverburden]
    void monsterYellBubble();                                      // -[Game monsterYellBubble]
    void updateMonsterYellBubble();                                // -[Game updateMonsterYellBubble]
    void removeBubble(ax::Object* bubble0);                        // -[Game removeBubble:]
    void killBlackScreen();                                        // -[Game killBlackScreen]
    void grassHadNothing();                                        // -[Game grassHadNothing]
    void updateGrassRecovery();                                    // -[Game updateGrassRecovery]
    void recoverGrassForGrassGroup(ax::Object* group0);            // -[Game recoverGrassForGrassGroup:]
    void moveAllGrasses();                                         // -[Game moveAllGrasses]
    void executeGrassRecoveryQueue();                              // -[Game executeGrassRecoveryQueue]
    void moveGlowingGrass();                                       // -[Game moveGlowingGrass]
    int vibratingGrassesFromArray(const ax::ValueVector& array0);  // -[Game vibratingGrassesFromArray:]
    void updateGlowingGrassTimer();                                // -[Game updateGlowingGrassTimer]
    void spawnGlowingGrass();                                      // -[Game spawnGlowingGrass]
    void grassesMovedLongAgo();                                    // -[Game grassesMovedLongAgo]
    void spawnBalanceWind();                                       // -[Game spawnBalanceWind]
    void updateDarknessDisplay();                                  // -[Game updateDarknessDisplay]
    void goToInitialMicromonSelection();                           // -[Game goToInitialMicromonSelection]
    void resumeWaitingEvent();                                     // -[Game resumeWaitingEvent]
    void dismissInterfaceTutorial();                               // -[Game dismissInterfaceTutorial]
    void createBubblexOnTargetOfType(const std::string& target0,
                                     const std::string& type1);  // -[Game createBubblexOnTarget:ofType:]
    void updateBubblexes();                                      // -[Game updateBubblexes]
    void shakeScreenWithDurationAndIntensity(float duration0,
                                             float intensity1);  // -[Game shakeScreenWithDuration:andIntensity:]
    void stopShake();                                            // -[Game stopShake]
    void checkForAutoFootprintsAndSmoke();                       // -[Game checkForAutoFootprintsAndSmoke]
    void rockExplosionAt(const ax::Vec2& at0);                   // -[Game rockExplosionAt:]
    void startFrenzyRun();                                       // -[Game startFrenzyRun]
    void stopFrenzyRun();                                        // -[Game stopFrenzyRun]
    void pFaceUp();                                              // -[Game pFaceUp]
    void pFaceDown();                                            // -[Game pFaceDown]
    void pFaceRight();                                           // -[Game pFaceRight]
    void pFaceLeft();                                            // -[Game pFaceLeft]
    void startInfiniteShake();                                   // -[Game startInfiniteShake]
    void stopInfiniteShake();                                    // -[Game stopInfiniteShake]
    void reduceSandstorm();                                      // -[Game reduceSandstorm]
    void startEmergencyRedLight();                               // -[Game startEmergencyRedLight]
    void stopEmergencyRedLight();                                // -[Game stopEmergencyRedLight]
    void doRedFlash();                                           // -[Game doRedFlash]
    void doFlash(const ax::Color3B& flash0);                     // -[Game doFlash:]
    void mightNotDash();                                         // -[Game mightNotDash]
    void allowDash();                                            // -[Game allowDash]
    void dash();                                                 // -[Game dash]
    void dashFinished();                                         // -[Game dashFinished]
    void spawnPlayerShadow();                                    // -[Game spawnPlayerShadow]
    int walkablePixelsFromPlayerTowardsAndLimit(int towards0,
                                                int limit1);  // -[Game walkablePixelsFromPlayerTowards:andLimit:]
    int walkablePixelsAheadOfPlayerUpTo(int to0);             // -[Game walkablePixelsAheadOfPlayerUpTo:]
    bool isRectWalkable(const ax::Rect& walkable0);           // -[Game isRectWalkable:]
    bool checkForTransferCollisionWithFrontRect(
        const ax::Rect& rect0);                    // -[Game checkForTransferCollisionWithFrontRect:]
    void spawnGrassEffectAt(const ax::Vec2& at0);  // -[Game spawnGrassEffectAt:]
    void validateMapGrasses();                     // -[Game validateMapGrasses]
    void validateMapRegions();                     // -[Game validateMapRegions]
    void applicationEnteredForeground();           // -[Game applicationEnteredForeground]
    bool shouldShowCanisterTracker();              // -[Game shouldShowCanisterTracker]
    ax::ValueMap wildMobDataFromGrassRegionData(const ax::ValueMap& data0);  // -[Game wildMobDataFromGrassRegionData:]
    void hitRockSplashAt(const ax::Vec2& at0);                               // -[Game hitRockSplashAt:]
    void finishHitRock();                                                    // -[Game finishHitRock]
    void destroyHitRockLayer();                                              // -[Game destroyHitRockLayer]
    void preDealloc();                                                       // -[Game preDealloc]
    OMap* map() const { return _map; }                                       // PORT: -[Game map] (generated)
    void setMap(OMap* v) { _map = v; }                                       // PORT: -[Game setMap:] (generated)
    Player* player() const { return _player; }                               // PORT: -[Game player] (generated)
    void setPlayer(Player* v) { _player = v; }                               // PORT: -[Game setPlayer:] (generated)
    GradualMessageBox* msg() const { return _msg; }                          // PORT: -[Game msg] (generated)
    void setMsg(GradualMessageBox* v) { _msg = v; }                          // PORT: -[Game setMsg:] (generated)
    WeatherLayer* weatherLayer() const { return _weatherLayer; }             // PORT: -[Game weatherLayer] (generated)
    void setWeatherLayer(WeatherLayer* v) { _weatherLayer = v; }       // PORT: -[Game setWeatherLayer:] (generated)
    bool questSceneActive() const { return _questSceneActive; }        // PORT: -[Game questSceneActive] (generated)
    void setQuestSceneActive(bool v) { _questSceneActive = v; }        // PORT: -[Game setQuestSceneActive:] (generated)
    DialogManager* dialogManager() const { return _dialogManager; }    // PORT: -[Game dialogManager] (generated)
    void setDialogManager(DialogManager* v) { _dialogManager = v; }    // PORT: -[Game setDialogManager:] (generated)
    bool dayTransitionActive() const { return _dayTransitionActive; }  // PORT: -[Game dayTransitionActive] (generated)
    void setDayTransitionActive(bool v)
    {
        _dayTransitionActive = v;
    }                                                            // PORT: -[Game setDayTransitionActive:] (generated)
    bool shopSceneActive() const { return _shopSceneActive; }    // PORT: -[Game shopSceneActive] (generated)
    void setShopSceneActive(bool v) { _shopSceneActive = v; }    // PORT: -[Game setShopSceneActive:] (generated)
    bool puzzleModeActive() const { return _puzzleModeActive; }  // PORT: -[Game puzzleModeActive] (generated)
    void setPuzzleModeActive(bool v) { _puzzleModeActive = v; }  // PORT: -[Game setPuzzleModeActive:] (generated)
    ax::SpriteBatchNode* grassesBatchBottom() const
    {
        return _grassesBatchBottom;
    }  // PORT: -[Game grassesBatchBottom] (generated)
    void setGrassesBatchBottom(ax::SpriteBatchNode* v)
    {
        _grassesBatchBottom = v;
    }  // PORT: -[Game setGrassesBatchBottom:] (generated)
    ax::SpriteBatchNode* grassesBatchTop() const
    {
        return _grassesBatchTop;
    }  // PORT: -[Game grassesBatchTop] (generated)
    void setGrassesBatchTop(ax::SpriteBatchNode* v)
    {
        _grassesBatchTop = v;
    }                                                              // PORT: -[Game setGrassesBatchTop:] (generated)
    ax::SpriteBatchNode* foamBatch() const { return _foamBatch; }  // PORT: -[Game foamBatch] (generated)
    void setFoamBatch(ax::SpriteBatchNode* v) { _foamBatch = v; }  // PORT: -[Game setFoamBatch:] (generated)
    ax::SpriteBatchNode* foamBatchTOP() const { return _foamBatchTOP; }  // PORT: -[Game foamBatchTOP] (generated)
    void setFoamBatchTOP(ax::SpriteBatchNode* v) { _foamBatchTOP = v; }  // PORT: -[Game setFoamBatchTOP:] (generated)
    ax::Node* interactiveLayer() const { return _interactiveLayer; }     // PORT: -[Game interactiveLayer] (generated)
    void setInteractiveLayer(ax::Node* v) { _interactiveLayer = v; }  // PORT: -[Game setInteractiveLayer:] (generated)
    ax::SpriteBatchNode* encounterLeavesBatch() const
    {
        return _encounterLeavesBatch;
    }  // PORT: -[Game encounterLeavesBatch] (generated)
    void setEncounterLeavesBatch(ax::SpriteBatchNode* v)
    {
        _encounterLeavesBatch = v;
    }  // PORT: -[Game setEncounterLeavesBatch:] (generated)
    bool usingConfirmationBox() const
    {
        return _usingConfirmationBox;
    }  // PORT: -[Game usingConfirmationBox] (generated)
    void setUsingConfirmationBox(bool v)
    {
        _usingConfirmationBox = v;
    }                                                  // PORT: -[Game setUsingConfirmationBox:] (generated)
    bool balanceMode() const { return _balanceMode; }  // PORT: -[Game balanceMode] (generated)
    void setBalanceMode(bool v) { _balanceMode = v; }  // PORT: -[Game setBalanceMode:] (generated)
    bool fallingFromFloorCrack() const
    {
        return _fallingFromFloorCrack;
    }  // PORT: -[Game fallingFromFloorCrack] (generated)
    void setFallingFromFloorCrack(bool v)
    {
        _fallingFromFloorCrack = v;
    }  // PORT: -[Game setFallingFromFloorCrack:] (generated)
    ax::Menu* questButtonMenu() const { return _questButtonMenu; }  // PORT: -[Game questButtonMenu] (generated)
    void setQuestButtonMenu(ax::Menu* v) { _questButtonMenu = v; }  // PORT: -[Game setQuestButtonMenu:] (generated)
    ax::SpriteBatchNode* waterGlowBatchNode() const
    {
        return _waterGlowBatchNode;
    }  // PORT: -[Game waterGlowBatchNode] (generated)
    void setWaterGlowBatchNode(ax::SpriteBatchNode* v)
    {
        _waterGlowBatchNode = v;
    }                                                          // PORT: -[Game setWaterGlowBatchNode:] (generated)
    bool movingToMap() const { return _movingToMap; }          // PORT: -[Game movingToMap] (generated)
    void setMovingToMap(bool v) { _movingToMap = v; }          // PORT: -[Game setMovingToMap:] (generated)
    Apostoli* questView() const { return _questView; }         // PORT: -[Game questView] (generated)
    void setQuestView(Apostoli* v) { _questView = v; }         // PORT: -[Game setQuestView:] (generated)
    bool infiniteDessert() const { return _infiniteDessert; }  // PORT: -[Game infiniteDessert] (generated)
    void setInfiniteDessert(bool v) { _infiniteDessert = v; }  // PORT: -[Game setInfiniteDessert:] (generated)
    ax::SpriteBatchNode* bottomFogTerrain() const
    {
        return _bottomFogTerrain;
    }  // PORT: -[Game bottomFogTerrain] (generated)
    void setBottomFogTerrain(ax::SpriteBatchNode* v)
    {
        _bottomFogTerrain = v;
    }  // PORT: -[Game setBottomFogTerrain:] (generated)
    ax::SpriteBatchNode* topFogTerrain() const { return _topFogTerrain; }  // PORT: -[Game topFogTerrain] (generated)
    void setTopFogTerrain(ax::SpriteBatchNode* v)
    {
        _topFogTerrain = v;
    }                                                       // PORT: -[Game setTopFogTerrain:] (generated)
    FogTerrain* fogTerrain() const { return _fogTerrain; }  // PORT: -[Game fogTerrain] (generated)
    void setFogTerrain(FogTerrain* v) { _fogTerrain = v; }  // PORT: -[Game setFogTerrain:] (generated)
    bool teleportInterfaceOpen() const
    {
        return _teleportInterfaceOpen;
    }  // PORT: -[Game teleportInterfaceOpen] (generated)
    void setTeleportInterfaceOpen(bool v)
    {
        _teleportInterfaceOpen = v;
    }                                                        // PORT: -[Game setTeleportInterfaceOpen:] (generated)
    bool movieMode() const { return _movieMode; }            // PORT: -[Game movieMode] (generated)
    bool enteringBattle() const { return _enteringBattle; }  // port: read by the debug route runner
    const ax::Vector<Grass*>& grasses() const { return _grasses; }        // port: read by the debug route runner
    void setMovieMode(bool v) { _movieMode = v; }                         // PORT: -[Game setMovieMode:] (generated)
    UITutorial* interfaceTutorial() const { return _interfaceTutorial; }  // PORT: -[Game interfaceTutorial] (generated)
    void setInterfaceTutorial(UITutorial* v)
    {
        _interfaceTutorial = v;
    }                                                    // PORT: -[Game setInterfaceTutorial:] (generated)
    FogScreen* fogScreen() const { return _fogScreen; }  // PORT: -[Game fogScreen] (generated)
    void setFogScreen(FogScreen* v) { _fogScreen = v; }  // PORT: -[Game setFogScreen:] (generated)
    bool usingHealingConsole() const { return _usingHealingConsole; }  // PORT: -[Game usingHealingConsole] (generated)
    void setUsingHealingConsole(bool v)
    {
        _usingHealingConsole = v;
    }                                  // PORT: -[Game setUsingHealingConsole:] (generated)
    Pet* pet() const { return _pet; }  // PORT: -[Game pet] (generated)
    void setPet(Pet* v) { _pet = v; }  // PORT: -[Game setPet:] (generated)
    static ax::Scene* scene();         // +[Game scene]

    // ---- Port helpers (not in the original) ----
    ax::Rect playerCollisionRect(const ax::Vec2& pos) const;
    void toggleDebugOverlay();
    void drawDebugOverlay();

protected:
    Collisions _collisions;          // port: built by createCollisions/loadRectCollisions
    ax::Vector<Event*> _eventNodes;  // port: the original "events" array (Event objects)
    ax::DrawNode* _debugOverlay = nullptr;
    HitRock* _hitRockLayer{nullptr};                    // 0xec
    CanisterTracker* _canisterTracker{nullptr};         // 0xf0
    FallingRocks* _fallingRocks{nullptr};               // 0xf4
    SafariTimer* _safariTimer{nullptr};                 // 0xf8
    UITutorial* _interfaceTutorial{nullptr};            // 0xfc
    Pet* _pet{nullptr};                                 // 0x100
    Player* _player{nullptr};                           // 0x104
    ax::Node* _joystick{nullptr};                       // 0x108
    ax::Node* _joystickbase{nullptr};                   // 0x10c
    OMap* _map{nullptr};                                // 0x110
    ax::Menu* _questButtonMenu{nullptr};                // 0x114
    std::string _mapName{};                             // 0x118
    ax::Vec2 _savedPlayerPosition{};                    // 0x11c
    ax::ValueVector _events{};                          // 0x124
    GradualMessageBox* _msg{nullptr};                   // 0x128
    WeatherLayer* _weatherLayer{nullptr};               // 0x12c
    ax::Vector<ax::Node*> _particles;                   // 0x130
    bool _questSceneActive{};                           // 0x134
    DialogManager* _dialogManager{nullptr};             // 0x138
    bool _dayTransitionActive{};                        // 0x13c
    bool _shopSceneActive{};                            // 0x13d
    bool _puzzleModeActive{};                           // 0x13e
    int _puzzleModeID{};                                // 0x140
    ax::ValueVector _tileCollisions{};                  // 0x144
    ax::ValueVector _boxTrackCollisions{};              // 0x148
    ax::ValueVector _transferCollisions{};              // 0x14c
    ax::MenuItemImage* _actionButton{nullptr};          // 0x150
    ax::Vec2 _startingTouch{};                          // 0x154
    ax::Vec2 _currentTouch{};                           // 0x15c
    bool _touching{};                                   // 0x164
    bool _canMoveBox{};                                 // 0x165
    Event* _touchingEvent{nullptr};                     // 0x168
    ax::SpriteBatchNode* _grassesBatchBottom{nullptr};  // 0x16c
    ax::SpriteBatchNode* _grassesBatchTop{nullptr};     // 0x170
    int _steps{};                                       // 0x174
    ax::Node* _interactiveLayer{nullptr};               // 0x178
    ax::ValueMap _encounterPatches{};                   // 0x17c
    ax::Vector<Grass*> _grasses;                        // 0x180
    bool _enteringBattle{};                             // 0x184
    std::string _footprints{};                          // 0x188
    int _footprintsSteps{};                             // 0x18c
    ax::SpriteBatchNode* _footprintsBatch{nullptr};     // 0x190
    ax::ValueVector _footprintAreas{};                  // 0x194
    ax::SpriteBatchNode* _foamBatch{nullptr};           // 0x198
    ax::SpriteBatchNode* _foamBatchTOP{nullptr};        // 0x19c
    ax::Vector<Foam*> _foams;
    bool _foamsExist{};                                    // 0x1a0
    ax::Vector<ax::Node*> _aeraClouds;                     // 0x1a4
    CloudEngine* _cloudEngine{nullptr};                    // 0x1a8
    ax::ParticleSystemQuad* _skyEmitter{nullptr};          // 0x1ac
    bool _movingToMap{};                                   // 0x1b0
    bool _usingJoystick{};                                 // 0x1b1
    ax::ValueVector _rectCollisions{};                     // 0x1b4
    ax::ValueVector _regionRects{};                        // 0x1b8
    ax::Vector<Aguja*> _agujas;                            // 0x1bc
    ax::ValueVector _agujaCollisions{};                    // 0x1c0
    int _tempAguja{};                                      // 0x1c4
    ax::ValueVector _icebergs{};                           // 0x1c8
    ax::SpriteBatchNode* _icebergBatch{nullptr};           // 0x1cc
    ax::SpriteBatchNode* _seagullBatch{nullptr};           // 0x1d0
    ax::SpriteBatchNode* _magmaSparksBatch{nullptr};       // 0x1d4
    ax::ValueVector _grassBlocks{};                        // 0x1d8
    ax::ValueMap _grassGroups{};                           // 0x1dc
    ax::ValueVector _lastVisibles{};                       // 0x1e0
    ax::ValueVector _lastInvisibles{};                     // 0x1e4
    ax::SpriteBatchNode* _encounterLeavesBatch{nullptr};   // 0x1e8
    ax::ValueVector _encounterLeaves{};                    // 0x1ec
    bool _canSpawnEncounterLeaves{};                       // 0x1f0
    ax::ValueVector _encounterLeavesBlocks{};              // 0x1f4
    ax::Vec2 _tempPlayerBehindHUDPosition{};               // 0x1f8
    ax::MenuItemImage* _teleportButton{nullptr};           // 0x200
    CircleBar* _staminaBar{nullptr};                       // 0x204
    bool _weakStamina{};                                   // 0x208
    bool _playerRunning{};                                 // 0x209
    std::string _actionButtonState{};                      // 0x20c
    bool _lastConfirmationBoxAnswer{};                     // 0x210
    bool _usingConfirmationBox{};                          // 0x211
    bool _canInteract{};                                   // 0x212
    bool _actionButtonDowned{};                            // 0x213
    bool _playerRan{};                                     // 0x214
    bool _canTalkToEvent{};                                // 0x215
    ax::SpriteBatchNode* _walkSmokeBatchNode{nullptr};     // 0x218
    bool _canWalkSmoke{};                                  // 0x21c
    ax::MenuItemImage* _microDexButton{nullptr};           // 0x220
    ax::MenuItemImage* _backpackButton{nullptr};           // 0x224
    KeyItems* _keyItems{nullptr};                          // 0x228
    Bubble* _bubble{nullptr};                              // 0x22c
    int _runningSoundIndex{};                              // 0x230
    ax::Sprite* _interfaz{nullptr};                        // 0x234
    bool _canShowDemoBlockMessage{};                       // 0x238
    bool _demoBlockScheduled{};                            // 0x239
    bool _canGoToShopMessage{};                            // 0x23a
    bool _goToShopMessageScheduled{};                      // 0x23b
    std::string _lastPushDirection{};                      // 0x23c
    std::string _lastJoystickDirection{};                  // 0x240
    bool _balanceMode{};                                   // 0x244
    bool _choosingBalanceDirection{};                      // 0x245
    ax::ValueMap _lastBalanceObjectChecked{};              // 0x248
    float _balanceControl{};                               // 0x24c
    float _ax{};                                           // 0x250
    float _ay{};                                           // 0x254
    float _balanceWind{};                                  // 0x258
    bool _balanceLost{};                                   // 0x25c
    ax::Vec2 _balanceCheckPoint{};                         // 0x260
    bool _balanceAccelerometerLocked{};                    // 0x268
    ax::Vector<ax::Sprite*> _floorCracks;                  // 0x26c
    int _lastFloorCrackTag{};                              // 0x270
    bool _floorCrackFallScheduled{};                       // 0x274
    bool _fallingFromFloorCrack{};                         // 0x275
    float _nextCrackVibrationValue{};                      // 0x278
    bool _crackVibrationRight{};                           // 0x27c
    ax::SpriteBatchNode* _waterGlowBatchNode{nullptr};     // 0x280
    ax::Vector<WaterGlow*> _waterGlows;                    // 0x284
    ax::Menu* _teleportMenu{nullptr};                      // 0x288
    ax::ValueVector _crackCheckpoints{};                   // 0x28c
    bool _petOnTop{};                                      // 0x290
    ax::ValueVector _queuedPetSteps{};                     // 0x294
    EagleViewController* _eagleMap{nullptr};               // 0x298
    CurrencyView* _currencyView{nullptr};                  // 0x29c
    bool _infiniteDessert{};                               // 0x2a0
    InfiniteDessertLayer* _infiniteDessertLayer{nullptr};  // 0x2a4
    ax::Sprite* _overburdenIcon{nullptr};                  // 0x2a8
    ax::Sprite* _overburdenSmallIcon{nullptr};             // 0x2ac
    ax::MenuItemImage* _newQuestButton{nullptr};           // 0x2b0
    ax::Sprite* _monsterBubble{nullptr};                   // 0x2b4
    ax::ValueVector _stairs{};                             // 0x2b8
    int _stairY{};                                         // 0x2bc
    ax::Sprite* _backpackBarBG{nullptr};                   // 0x2c0
    PROBar* _backpackBar{nullptr};                         // 0x2c4
    ax::ValueVector _entradas{};                           // 0x2c8
    ax::Sprite* _blackScreen{nullptr};                     // 0x2cc
    ax::Sprite* _loading{nullptr};                         // 0x2d0
    ax::ValueVector _patchRecoveries{};                    // 0x2d4
    bool _glowingGrassExists{};                            // 0x2d8
    bool _needToMoveGlowingGrass{};                        // 0x2d9
    int _glowingGrassID{};                                 // 0x2dc
    bool _grassesMovedRecently{};                          // 0x2e0
    Apostoli* _questView{nullptr};                         // 0x2e4
    NotificationManager* _notificationManager{nullptr};    // 0x2e8
    Event* _tempEventToRunAfterDialog{nullptr};            // 0x2ec
    int _lastKnownLandscapeOrientation{};                  // 0x2f0
    bool _balanceDirectionChanged{};                       // 0x2f4
    ax::SpriteBatchNode* _topFogTerrain{nullptr};          // 0x2f8
    ax::SpriteBatchNode* _bottomFogTerrain{nullptr};       // 0x2fc
    FogTerrain* _fogTerrain{nullptr};                      // 0x300
    Darkness* _darkness{nullptr};                          // 0x304
    bool _darknessMode{};                                  // 0x308
    bool _teleportInterfaceOpen{};                         // 0x309
    void* /*MemoryChecker*/ _memoryChecker{};              // 0x30c
    bool _displayTalkBubble{};                             // 0x310
    Event* _waitingEvent{nullptr};                         // 0x314
    bool _movieMode{};                                     // 0x318
    bool _automaticEventsInterpreted{};                    // 0x319
    bool _canKillBlackScreenOnEnter{};                     // 0x31a
    bool _foughtWithB002{};                                // 0x31b
    Event* _eventAfterBattle{nullptr};                     // 0x31c
    Event* _eventAfterConfirmation{nullptr};               // 0x320
    ax::Sprite* _blackOverlay{nullptr};                    // 0x324
    bool _keepInterfaceOnDialog{};                         // 0x328
    ax::Map<std::string, Bubblex*> _bubblexes;             // 0x32c
    bool _screenShaking{};                                 // 0x330
    FogScreen* _fogScreen{nullptr};                        // 0x334
    ax::Menu* _vehicleMenu{nullptr};                       // 0x338
    bool _vehicleAllowedOnThisMap{};                       // 0x33c
    bool _randomBattlesActive{};                           // 0x33d
    int _randomBattleSteps{};                              // 0x340
    DigitalFloor* _digitalFloor{nullptr};                  // 0x344
    MatrixFragments* _matrixFragments{nullptr};            // 0x348
    bool _safariMap{};                                     // 0x34c
    LeavesLayer* _leavesLayer{nullptr};                    // 0x350
    PopupManager* _popupManager{nullptr};                  // 0x354
    bool _autoStartupPositionHandled{};                    // 0x358
    bool _handledInvisibilityLethar{};                     // 0x359
    bool _cameraLocked{};                                  // 0x35a
    ax::ValueVector _pointsForFrenzy{};                    // 0x35c
    bool _frenzyMode{};                                    // 0x360
    bool _infiniteShakeActive{};                           // 0x361
    bool _shownTalkingBubble{};                            // 0x362
    bool _foughtVaithe{};                                  // 0x363
    bool _dashing{};                                       // 0x364
    bool _mightDash{};                                     // 0x365
    Grass* _lastGrassTouched{nullptr};                     // 0x368
    bool _preDealloced{};                                  // 0x36c
    ax::Vec2 _cameraOffset{};                              // 0x370
    ax::Sprite* _finalPass{nullptr};                       // 0x378
    bool _canSpawnGrassEffect{};                           // 0x37c
    bool _enteredOnce{};                                   // 0x37d
    std::string _savedDirection{};                         // 0x380
    ax::ValueVector _queuedGrassRecoveries{};              // 0x384
    bool _grassBattlesAllowed{};                           // 0x388
    bool _usingIPad{};                                     // 0x389
    bool _toReVaitheBattle{};                              // 0x38a
    bool _forcingB002Pet{};                                // 0x38b
    bool _usingCanisterSystem{};                           // 0x38c
    int _grassParticleCounter{};                           // 0x390
    Grass* _grassToBeUsedForBattleTrigger{nullptr};        // 0x394
    ax::Node* _particleSprite{nullptr};                    // 0x398
    bool _thereWasAConfirmationBox{};                      // 0x39c
    bool _usingHealingConsole{};                           // 0x39d
    ax::Vec2 _badgeExplosionPosition{};                    // 0x3a0
    ax::ValueVector _hypnoData{};                          // 0x3a8
    bool _movementAllowed{};                               // 0x3ac
    bool _madeRunningShoesErrorSound{};                    // 0x3ad
    bool _forcingCurrencyView{};                           // 0x3ae
    bool _blockedJoystick{};                               // 0x3af
    ax::Label* _runningEventLabel{nullptr};                // 0x3b0
    ax::ValueVector _spawnPoints{};                        // 0x3b4
    int _spawnCorrectionsDone{};                           // 0x3b8
    int _lastKnownJoystickDirection{};                     // 0x3bc
};
}  // namespace mm
