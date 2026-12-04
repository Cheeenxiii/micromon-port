#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class PROBattleScene : public ax::Layer
{
public:
    PROBattleScene() = default;
    ~PROBattleScene() override;

    void setPassiveLabelTextTo(const std::string& to0);     // -[PROBattleScene setPassiveLabelTextTo:]
    bool init() override;                                   // -[PROBattleScene init]
    void showGoSprite();                                    // -[PROBattleScene showGoSprite]
    void goSound();                                         // -[PROBattleScene goSound]
    void noBattleReadyMessageFromEnemy();                   // -[PROBattleScene noBattleReadyMessageFromEnemy]
    void zoom(int zoom0);                                   // -[PROBattleScene zoom:]
    void reportReadyForBattle();                            // -[PROBattleScene reportReadyForBattle]
    void postIntro();                                       // -[PROBattleScene postIntro]
    void onEnter() override;                                // -[PROBattleScene onEnter]
    void loadBattleTester();                                // -[PROBattleScene loadBattleTester]
    void toggleBattleTester();                              // -[PROBattleScene toggleBattleTester]
    void loadBattleInformation();                           // -[PROBattleScene loadBattleInformation]
    void loadBackground();                                  // -[PROBattleScene loadBackground]
    void loadBGM();                                         // -[PROBattleScene loadBGM]
    void loadBase();                                        // -[PROBattleScene loadBase]
    void loadIslands();                                     // -[PROBattleScene loadIslands]
    void loadEnemyAI();                                     // -[PROBattleScene loadEnemyAI]
    void loadFrontPartyIndicator();                         // -[PROBattleScene loadFrontPartyIndicator]
    void loadBattleMenu();                                  // -[PROBattleScene loadBattleMenu]
    void loadTurnManager();                                 // -[PROBattleScene loadTurnManager]
    void loadStatus();                                      // -[PROBattleScene loadStatus]
    void loadDebugWindow();                                 // -[PROBattleScene loadDebugWindow]
    void loadStatScreen();                                  // -[PROBattleScene loadStatScreen]
    void loadScoreScreen();                                 // -[PROBattleScene loadScoreScreen]
    void loadLootScreen();                                  // -[PROBattleScene loadLootScreen]
    void loadStaminaBar();                                  // -[PROBattleScene loadStaminaBar]
    void loadBuffers();                                     // -[PROBattleScene loadBuffers]
    void loadCommentaryWithText(const std::string& text0);  // -[PROBattleScene loadCommentaryWithText:]
    void loadPostScreenWithMode(const std::string& mode0);  // -[PROBattleScene loadPostScreenWithMode:]
    void loadTutorial();                                    // -[PROBattleScene loadTutorial]
    void loadCaptureButton();                               // -[PROBattleScene loadCaptureButton]
    void loadSpawnEffect();                                 // -[PROBattleScene loadSpawnEffect]
    void spawnEffectForDirectionWithDelay(const std::string& direction0,
                                          float delay1);  // -[PROBattleScene spawnEffectForDirection:withDelay:]
    void captureButtonPressed();                          // -[PROBattleScene captureButtonPressed]
    void cancelChipsSelector();                           // -[PROBattleScene cancelChipsSelector]
    void updateDebugWindow();                             // -[PROBattleScene updateDebugWindow]
    void killTimer(ax::Node* timer0);                     // -[PROBattleScene killTimer:]
    void showOnlineTimerForSubject(int subject0);         // -[PROBattleScene showOnlineTimerForSubject:]
    void lastTimerFullyAnimated();                        // -[PROBattleScene lastTimerFullyAnimated]
    void enemyTakingTooLong();                            // -[PROBattleScene enemyTakingTooLong]
    void onlineTimeOut();                                 // -[PROBattleScene onlineTimeOut]
    void removeOnlineTimer();                             // -[PROBattleScene removeOnlineTimer]
    void onlineTimerIsOverForSubject(int subject0);       // -[PROBattleScene onlineTimerIsOverForSubject:]
    void performDelayedMonsterSummon();                   // -[PROBattleScene performDelayedMonsterSummon]
    void summonMonsterWithDataAndDirection(
        ax::ValueMap& data0,
        const std::string& direction1);  // -[PROBattleScene summonMonsterWithData:andDirection:]
    void applyTerrainElementOnMonster(const std::string& monster0);  // -[PROBattleScene applyTerrainElementOnMonster:]
    void executeSkillNamedFrom(const std::string& named0,
                               const std::string& from1);  // -[PROBattleScene executeSkillNamed:from:]
    void executeSkillNamedFromWithPrecalculatedData(
        const std::string& named0,
        const std::string& from1,
        const ax::ValueMap& data2);  // -[PROBattleScene executeSkillNamed:from:withPrecalculatedData:]
    void executeItemNamedFrom(const std::string& named0,
                              const std::string& from1);  // -[PROBattleScene executeItemNamed:from:]
    void replaceFrontMonsterWithFrontPartyIndex(
        int index0);  // -[PROBattleScene replaceFrontMonsterWithFrontPartyIndex:]
    void replaceMonsterAtDirectionWithData(
        const std::string& direction0,
        ax::ValueMap& data1);                         // -[PROBattleScene replaceMonsterAtDirection:withData:]
    void reviveMonsterWithData(ax::ValueMap& data0);  // -[PROBattleScene reviveMonsterWithData:]
    void resumeAfterRevivingMonster();                // -[PROBattleScene resumeAfterRevivingMonster]
    void interpretSkill();                            // -[PROBattleScene interpretSkill]
    void interpretSkillFromToCalled(const std::string& from0,
                                    const std::string& to1,
                                    const std::string& called2);  // -[PROBattleScene interpretSkillFrom:to:called:]
    void interpretSkillFromToCalledWithPrecalculatedData(
        const std::string& from0,
        const std::string& to1,
        const std::string& called2,
        const ax::ValueMap& data3);  // -[PROBattleScene interpretSkillFrom:to:called:withPrecalculatedData:]
    void interpretItemOnMonsterDataCalled(
        ax::ValueMap& data0,
        const std::string& called1);  // -[PROBattleScene interpretItemOnMonsterData:called:]
    void attemptToUseItemFromCalled(const std::string& from0,
                                    const std::string& called1);  // -[PROBattleScene attemptToUseItemFrom:called:]
    void attemptToUseItem();                                      // -[PROBattleScene attemptToUseItem]
    void monsterChosenForItem(ax::ValueMap& item0);               // -[PROBattleScene monsterChosenForItem:]
    void confirmedPartyWideItemUse(const std::string& use0);      // -[PROBattleScene confirmedPartyWideItemUse:]
    void interpretStatusEffectsForMonster(
        const std::string& monster0);  // -[PROBattleScene interpretStatusEffectsForMonster:]
    void interpretStatusEffectsForMonsterWithPrecalculatedData(
        const std::string& monster0,
        const ax::ValueMap& data1);  // -[PROBattleScene interpretStatusEffectsForMonster:withPrecalculatedData:]
    void attemptToCaptureMicromonWithChancesAndChipNamed(
        float chances0,
        const std::string& named1);  // -[PROBattleScene attemptToCaptureMicromonWithChances:andChipNamed:]
    void captureMonster();           // -[PROBattleScene captureMonster]
    void failToCaptureMonster();     // -[PROBattleScene failToCaptureMonster]
    void sendDamageToWithValue(const std::string& to0, int value1);  // -[PROBattleScene sendDamageTo:withValue:]
    void shakeInterface();                                           // -[PROBattleScene shakeInterface]
    void spawnTextAtWithStringWithColorAndSize(
        const ax::Vec2& at0,
        const std::string& string1,
        const ax::Color3B& color2,
        float size3);  // -[PROBattleScene spawnTextAt:withString:withColor:andSize:]
    void storeRevivalItemTempDataWithItem(
        const std::string& item0);  // -[PROBattleScene storeRevivalItemTempDataWithItem:]
    void grantExperienceFromDeadEnemyMicromonIDAndData(
        int id0,
        const ax::ValueMap& data1);        // -[PROBattleScene grantExperienceFromDeadEnemyMicromonID:andData:]
    void animateFrontIsland();             // -[PROBattleScene animateFrontIsland]
    void beginBattle();                    // -[PROBattleScene beginBattle]
    void executeTurn();                    // -[PROBattleScene executeTurn]
    void updateBuffers();                  // -[PROBattleScene updateBuffers]
    void checkSpeedBuffers();              // -[PROBattleScene checkSpeedBuffers]
    void forceMicromonChange();            // -[PROBattleScene forceMicromonChange]
    void checkForBattleEnd();              // -[PROBattleScene checkForBattleEnd]
    void checkForEnemyStatusEffects();     // -[PROBattleScene checkForEnemyStatusEffects]
    void checkForPlayerStatusEffects();    // -[PROBattleScene checkForPlayerStatusEffects]
    void enemyTurn();                      // -[PROBattleScene enemyTurn]
    void updateStatusBars();               // -[PROBattleScene updateStatusBars]
    void beginCaughtMonsterSequence();     // -[PROBattleScene beginCaughtMonsterSequence]
    void beginEvolutionMonsterSequence();  // -[PROBattleScene beginEvolutionMonsterSequence]
    void executeEvolutionLogic();          // -[PROBattleScene executeEvolutionLogic]
    ax::ValueMap evolutionMonsterDataForMonster(
        const ax::ValueMap& monster0);  // -[PROBattleScene evolutionMonsterDataForMonster:]
    void performEvolutionAnimationFromMonsterToTarget(
        ax::ValueMap& monster0,
        const ax::ValueMap& target1);    // -[PROBattleScene performEvolutionAnimationFromMonster:toTarget:]
    void removeFrontMicromon();          // -[PROBattleScene removeFrontMicromon]
    void allowTouchOnEvolutionScreen();  // -[PROBattleScene allowTouchOnEvolutionScreen]
    ax::ValueMap& getMonsterInstanceDataForDirection(
        const std::string& direction0);  // -[PROBattleScene getMonsterInstanceDataForDirection:]
    float getDamageModifierForSourceElementAgainstTargetElement(
        const std::string& element0,
        const std::string& element1);  // -[PROBattleScene getDamageModifierForSourceElement:againstTargetElement:]
    int getDamageTakenWithAttackerDataSkillDataAndDefenderData(
        const ax::ValueMap& data0,
        const ax::ValueMap& data1,
        const ax::ValueMap& data2);  // -[PROBattleScene getDamageTakenWithAttackerData:skillData:andDefenderData:]
    ax::Vec2 getBasePositionForDirection(
        const std::string& direction0);  // -[PROBattleScene getBasePositionForDirection:]
    bool bothMonstersStillAlive();       // -[PROBattleScene bothMonstersStillAlive]
    PROBattleMonster* deadMonster();     // -[PROBattleScene deadMonster]
    bool playerHasAliveMicromon();       // -[PROBattleScene playerHasAliveMicromon]
    float getCaptureChancesUsingChipNamedAndElement(
        const std::string& named0,
        const std::string& element1);              // -[PROBattleScene getCaptureChancesUsingChipNamed:andElement:]
    void reviveCancelled();                        // -[PROBattleScene reviveCancelled]
    void itemCancelled();                          // -[PROBattleScene itemCancelled]
    bool isRevivalItem(const std::string& item0);  // -[PROBattleScene isRevivalItem:]
    bool isCaptureItem(const std::string& item0);  // -[PROBattleScene isCaptureItem:]
    std::string chipElementForItem(const std::string& item0);  // -[PROBattleScene chipElementForItem:]
    void scoreScreenDone();                                    // -[PROBattleScene scoreScreenDone]
    void statDistributionScreenDone();                         // -[PROBattleScene statDistributionScreenDone]
    void showInterface();                                      // -[PROBattleScene showInterface]
    void hideInterface();                                      // -[PROBattleScene hideInterface]
    void hideInterfaceForCapture();                            // -[PROBattleScene hideInterfaceForCapture]
    void allowExitFromCaughtMicromonScene();                   // -[PROBattleScene allowExitFromCaughtMicromonScene]
    void allowExitFromLootScene();                             // -[PROBattleScene allowExitFromLootScene]
    void attemptToRun();                                       // -[PROBattleScene attemptToRun]
    void successRun();                                         // -[PROBattleScene successRun]
    void failRun();                                            // -[PROBattleScene failRun]
    void createRunDialogWithText(const std::string& text0);    // -[PROBattleScene createRunDialogWithText:]
    void killSprite(ax::Node* sprite0);                        // -[PROBattleScene killSprite:]
    ax::ValueVector getBattleLoot();                           // -[PROBattleScene getBattleLoot]
    PROBattleMonster* monsterForDirection(const std::string& direction0);  // -[PROBattleScene monsterForDirection:]
    ax::ValueVector& getLocalPlayerPartyData();                            // -[PROBattleScene getLocalPlayerPartyData]
    int getPartyMonsterIndex();                                            // -[PROBattleScene getPartyMonsterIndex]
    void setPartyMonsterIndex(int index0);                                 // -[PROBattleScene setPartyMonsterIndex:]
    void removeSender(ax::Node* sender0);                                  // -[PROBattleScene removeSender:]
    void goToMap();                                                        // -[PROBattleScene goToMap]
    void saveBattleData();                                                 // -[PROBattleScene saveBattleData]
    ax::ValueMap& getBattleInformation();                                  // -[PROBattleScene getBattleInformation]
    ax::ValueMap* firstAliveMicromonInPlayerParty();  // -[PROBattleScene firstAliveMicromonInPlayerParty]
    int indexOfFirstAliveMicromonInPlayerParty();     // -[PROBattleScene indexOfFirstAliveMicromonInPlayerParty]
    void ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0,
                                 ax::Event* event1);   // -[PROBattleScene ccTouchesEnded:withEvent:]
    void updateHatchingEggs();                         // -[PROBattleScene updateHatchingEggs]
    ax::ValueMap* getCapturedMonsterData();            // -[PROBattleScene getCapturedMonsterData]
    int backMaxStamina();                              // -[PROBattleScene backMaxStamina]
    int backStamina();                                 // -[PROBattleScene backStamina]
    bool backHasRetributionBuffer();                   // -[PROBattleScene backHasRetributionBuffer]
    int getTimesUsedGreed();                           // -[PROBattleScene getTimesUsedGreed]
    void rebootDeadMicromon();                         // -[PROBattleScene rebootDeadMicromon]
    int numberOfAliveMicromonInParty();                // -[PROBattleScene numberOfAliveMicromonInParty]
    void cannotRunFromTrainerBattle();                 // -[PROBattleScene cannotRunFromTrainerBattle]
    void disableAllInteractions();                     // -[PROBattleScene disableAllInteractions]
    void enableAllInteractions();                      // -[PROBattleScene enableAllInteractions]
    PROBattleMenu* getBattleMenu();                    // -[PROBattleScene getBattleMenu]
    PROBattleBuffers* getBattleBuffers();              // -[PROBattleScene getBattleBuffers]
    float getBasicCaptureChance();                     // -[PROBattleScene getBasicCaptureChance]
    void disableCaptureButton();                       // -[PROBattleScene disableCaptureButton]
    void enableCaptureButton();                        // -[PROBattleScene enableCaptureButton]
    void lootLayerNextButtonPressed();                 // -[PROBattleScene lootLayerNextButtonPressed]
    void respondToBattleTesterButtonTag(int tag0);     // -[PROBattleScene respondToBattleTesterButtonTag:]
    void healBackMicromonHPFor(int for0);              // -[PROBattleScene healBackMicromonHPFor:]
    void healBackMicromonStaminaFor(int for0);         // -[PROBattleScene healBackMicromonStaminaFor:]
    float captureChancesUsingChipOfLevel(int level0);  // -[PROBattleScene captureChancesUsingChipOfLevel:]
    unsigned int memoryUsage();                        // -[PROBattleScene memoryUsage]
    void changeStaminaZOrderTo(int to0);               // -[PROBattleScene changeStaminaZOrderTo:]
    void changeStaminaOpacityTo(int to0);              // -[PROBattleScene changeStaminaOpacityTo:]
    void hideStamina();                                // -[PROBattleScene hideStamina]
    void showStamina();                                // -[PROBattleScene showStamina]
    void setBufferForMonsterWithValue(const std::string& buffer0,
                                      const std::string& monster1,
                                      int value2);  // -[PROBattleScene setBuffer:forMonster:withValue:]
    void setBufferFromMultiplayerHostForMonsterWithValue(
        const std::string& host0,
        const std::string& monster1,
        int value2);                            // -[PROBattleScene setBufferFromMultiplayerHost:forMonster:withValue:]
    void updateChanceToReboot(int reboot0);     // -[PROBattleScene updateChanceToReboot:]
    PROBattleTurnManager* getTurnManager();     // -[PROBattleScene getTurnManager]
    void multiplayerLocalPlayerDisconnected();  // -[PROBattleScene multiplayerLocalPlayerDisconnected]
    void multiplayerEnemyPlayerDisconnected();  // -[PROBattleScene multiplayerEnemyPlayerDisconnected]
    void zoomToEnemy();                         // -[PROBattleScene zoomToEnemy]
    void zoomToLocal();                         // -[PROBattleScene zoomToLocal]
    void playTurnSound();                       // -[PROBattleScene playTurnSound]
    void playMissAnimationOnMonster(const std::string& monster0);  // -[PROBattleScene playMissAnimationOnMonster:]
    PROBattleMonster* frontMonster() const
    {
        return _frontMonster;
    }  // PORT: -[PROBattleScene frontMonster] (generated)
    PROBattleMonster* backMonster() const { return _backMonster; }  // PORT: -[PROBattleScene backMonster] (generated)
    PROBattleTutorial* tutorial() const { return _tutorial; }       // PORT: -[PROBattleScene tutorial] (generated)
    void setTutorial(PROBattleTutorial* v) { _tutorial = v; }       // PORT: -[PROBattleScene setTutorial:] (generated)
    PROBattleChips* chipsSelector() const
    {
        return _chipsSelector;
    }  // PORT: -[PROBattleScene chipsSelector] (generated)
    void setChipsSelector(PROBattleChips* v)
    {
        _chipsSelector = v;
    }  // PORT: -[PROBattleScene setChipsSelector:] (generated)
    bool runningFromBattle() const
    {
        return _runningFromBattle;
    }  // PORT: -[PROBattleScene runningFromBattle] (generated)
    void setRunningFromBattle(bool v)
    {
        _runningFromBattle = v;
    }  // PORT: -[PROBattleScene setRunningFromBattle:] (generated)
    bool vaitheBattle() const { return _vaitheBattle; }  // PORT: -[PROBattleScene vaitheBattle] (generated)
    void setVaitheBattle(bool v) { _vaitheBattle = v; }  // PORT: -[PROBattleScene setVaitheBattle:] (generated)
    bool multiplayerBattle() const
    {
        return _multiplayerBattle;
    }  // PORT: -[PROBattleScene multiplayerBattle] (generated)
    void setMultiplayerBattle(bool v)
    {
        _multiplayerBattle = v;
    }  // PORT: -[PROBattleScene setMultiplayerBattle:] (generated)
    ax::ValueMap& tempPrecalculatedData()
    {
        return _tempPrecalculatedData;
    }  // PORT: -[PROBattleScene tempPrecalculatedData] (generated)
    const ax::ValueMap& tempPrecalculatedData() const { return _tempPrecalculatedData; }
    void setTempPrecalculatedData(const ax::ValueMap& v)
    {
        _tempPrecalculatedData = v;
    }  // PORT: -[PROBattleScene setTempPrecalculatedData:] (generated)
    bool leavingBattle() const { return _leavingBattle; }  // PORT: -[PROBattleScene leavingBattle] (generated)
    void setLeavingBattle(bool v) { _leavingBattle = v; }  // PORT: -[PROBattleScene setLeavingBattle:] (generated)
    bool isMultiplayerHost() const
    {
        return _isMultiplayerHost;
    }  // PORT: -[PROBattleScene isMultiplayerHost] (generated)
    void setIsMultiplayerHost(bool v)
    {
        _isMultiplayerHost = v;
    }  // PORT: -[PROBattleScene setIsMultiplayerHost:] (generated)
    bool capturedMicromonIsInParty() const
    {
        return _capturedMicromonIsInParty;
    }  // PORT: -[PROBattleScene capturedMicromonIsInParty] (generated)
    void setCapturedMicromonIsInParty(bool v)
    {
        _capturedMicromonIsInParty = v;
    }  // PORT: -[PROBattleScene setCapturedMicromonIsInParty:] (generated)
    static ax::Scene* scene();  // +[PROBattleScene scene]

protected:
    int _currentZoom{};                                // 0xec
    int _onlineBattleReadyMessagesSent{};              // 0xf0
    int _partyMonsterIndex{};                          // 0xf4
    int _turn{};                                       // 0xf8
    bool _someoneLeveledUp{};                          // 0xfc
    bool _canExitFromCaughtMicromonScene{};            // 0xfd
    bool _canExitFromEvolutionScreen{};                // 0xfe
    bool _canExitFromLootScreen{};                     // 0xff
    bool _runningFromBattle{};                         // 0x100
    bool _forcingMicromonChange{};                     // 0x101
    ax::ValueMap _battleInformation{};                 // 0x104
    ax::ValueVector* _localPlayerPartyData = nullptr;  // 0x108, GameData's PlayerMobimon, or _multiplayerPartyCopy
    ax::ValueVector _multiplayerPartyCopy{};
    // The party saveBattleData replaced: the battle's monsters still point into it, as the original's
    // still held their (retained) dictionaries.
    ax::ValueVector _replacedParty{};
    PROBattleBackground* _background{nullptr};                      // 0x10c
    ax::Layer* _base{nullptr};                                      // 0x110
    ax::Layer* _statusBase{nullptr};                                // 0x114
    PROBattleMonster* _backMonster{nullptr};                        // 0x118
    PROBattleMonster* _frontMonster{nullptr};                       // 0x11c
    PROBattleMonster* _originalMonsterEvolution{nullptr};           // 0x120
    PROBattleMonster* _targetMonsterEvolution{nullptr};             // 0x124
    PROBattleStatus* _backStatus{nullptr};                          // 0x128
    PROBattleStatus* _frontStatus{nullptr};                         // 0x12c
    PROBattlePartyIndicator* _frontPartyIndicator{nullptr};         // 0x130
    PROBattleAI* _enemyAI{nullptr};                                 // 0x134
    PROBattleTurnManager* _turnManager{nullptr};                    // 0x138
    void* /*PRODebugWindow*/ _debugWindow{};                        // 0x13c
    PROBattleMenu* _battleMenu{nullptr};                            // 0x140
    PROBattleStatDistribution* _statScreen{nullptr};                // 0x144
    PROBattleScore* _scoreScreen{nullptr};                          // 0x148
    PROBattleLoot* _lootScreen{nullptr};                            // 0x14c
    ax::ValueMap _tempInfo{};                                       // 0x150
    ax::ValueMap _tempItemUsageInfo{};                              // 0x154
    float _lastAttackElementEfficiency{};                           // 0x158
    bool _lastAttackCritical{};                                     // 0x15c
    bool _lastAttackMissed{};                                       // 0x15d
    bool _lastAttackDumb{};                                         // 0x15e
    float _tempHPPercentageRecoveredWhenRevived{};                  // 0x160
    float _tempStaminaPercentageRecoveredWhenRevived{};             // 0x164
    std::string _tempRevivalItemBeingUsed{};                        // 0x168
    std::vector<ax::ValueMap*> _queuedMonstersToEvolve{};           // 0x16c, entries of the battle party
    std::vector<ax::ValueMap*> _queuedMonstersToDistributeStats{};  // 0x170, entries of the battle party
    PROBar* _staminaBar{nullptr};                                   // 0x174
    ax::Label* _staminaLabel{nullptr};                              // 0x178
    ax::Sprite* _staminaBarBackground{nullptr};                     // 0x17c
    ax::Sprite* _commentary{nullptr};                               // 0x180
    PROBattlePostScreen* _postScreen{nullptr};                      // 0x184
    ax::ValueVector _partyIndexesUsed{};                            // 0x188
    ax::ValueMap* _capturedMonsterData = nullptr;                   // 0x18c
    bool _capturedMicromonIsInParty{};                              // 0x190
    bool _captuedAMicromon{};                                       // 0x191
    PROBattleBuffers* _buffers{nullptr};                            // 0x194
    PROBattleTutorial* _tutorial{nullptr};                          // 0x198
    int _timesUsedGreed{};                                          // 0x19c
    ax::Sprite* _captureBase{nullptr};                              // 0x1a0
    ax::MenuItemImage* _captureButton{nullptr};                     // 0x1a4
    PROBattleChips* _chipsSelector{nullptr};                        // 0x1a8
    bool _alreadyAttemptedToCapture{};                              // 0x1ac
    bool _vaitheBattle{};                                           // 0x1ad
    bool _pebbleMandrillBattle{};                                   // 0x1ae
    LootLayer* _lootLayer{nullptr};                                 // 0x1b0
    int _testIndex{};                                               // 0x1b4
    void* /*BattleTester*/ _tester{};                               // 0x1b8
    ax::MenuItemImage* _testButton{nullptr};                        // 0x1bc
    bool _showingBattleTester{};                                    // 0x1c0
    ax::ValueMap _testData{};                                       // 0x1c4
    ax::Label* _passiveLabel{nullptr};                              // 0x1c8
    int _backPersonalTurns{};                                       // 0x1cc
    int _frontPersonalTurns{};                                      // 0x1d0
    int _accumulatedLootReward{};                                   // 0x1d4
    int _currentBackStaminaConsumed{};                              // 0x1d8
    bool _multiplayerBattle{};                                      // 0x1dc
    bool _isMultiplayerHost{};                                      // 0x1dd
    ax::ValueMap _tempPrecalculatedData{};                          // 0x1e0
    OnlineTimer* _onlineTimer{nullptr};                             // 0x1e4
    int _currentChanceForReboot{};                                  // 0x1e8
    bool _leavingBattle{};                                          // 0x1ec
    bool _enteredOnce{};                                            // 0x1ed
    bool _usingIPad{};                                              // 0x1ee
    bool _startingBattle{};                                         // 0x1ef
    int _captureAttempts{};                                         // 0x1f0
    ax::ValueMap* _delayedSummonMonsterData = nullptr;              // 0x1f4
    std::string _delayedSummonMonsterDirection{};                   // 0x1f8
    int _lastTimerSubject{};                                        // 0x1fc
    bool _lastTimerFullyAnimated{};                                 // 0x200
    bool _shouldBegoneInstantly{};                                  // 0x201
    ax::Vector<ax::Node*> _existingTimers;                          // 0x204 (OnlineTimer nodes)
    int _tempDelayedMaxStamina{};                                   // 0x208
    int _tempDelayedCurrentStamina{};                               // 0x20c
};
}  // namespace mm
