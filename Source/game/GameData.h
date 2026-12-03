#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class GameData : public ax::Object
{
public:
    GameData()           = default;
    ~GameData() override = default;

    ax::ValueVector partyForMultiplayerWithLevel(const ax::ValueVector& party0,
                                                 int level1);  // -[GameData party:forMultiplayerWithLevel:]
    void appBecameActive();                                    // -[GameData appBecameActive]
    void downloadPromoData();                                  // -[GameData downloadPromoData]
    void loadIAPProducts();                                    // -[GameData loadIAPProducts]
    void downloadSupportData();                                // -[GameData downloadSupportData]
    void cpDownloadFailedWithError(ax::Object* failed0, ax::Object* error1);  // -[GameData cpDownloadFailed:withError:]
    void cpDownloadFinished(ax::Object* finished0);                           // -[GameData cpDownloadFinished:]
    std::string machineName();                                                // -[GameData machineName]
    std::string randomWildCategory();                                         // -[GameData randomWildCategory]
    std::string randomWildCategoryForSafari();                                // -[GameData randomWildCategoryForSafari]
    int starsForMicromon(const std::string& micromon0);                       // -[GameData starsForMicromon:]
    int starsForCategory(const std::string& category0);                       // -[GameData starsForCategory:]
    void requestFinishedWithData(WebRequest* request0,
                                 const std::string& data1);                 // -[GameData request:finishedWithData:]
    void requestFailedWithError(WebRequest* request0, ax::Object* error1);  // -[GameData request:failedWithError:]
    void requestPlayerProfileData(const std::string& playerID0);            // -[GameData requestPlayerProfileData:]
    void requestEnemyProfileData(const std::string& playerID0);             // -[GameData requestEnemyProfileData:]
    void createPartyBackup();                                               // -[GameData createPartyBackup]
    void restorePartyBackup();                                              // -[GameData restorePartyBackup]
    ax::ValueMap leagueWithNameAndScoreAndLevelAndGraphic(
        const std::string& name0,
        int score1,
        int level2,
        const std::string& graphic3);         // -[GameData leagueWithName:andScore:andLevel:andGraphic:]
    ax::ValueMap leagueForScore(int score0);  // -[GameData leagueForScore:]
    bool init();                              // -[GameData init]
    ax::Vector<ax::Texture2D*>& getSpawnAnimationTextures();   // -[GameData getSpawnAnimationTextures]
    ax::Vector<ax::SpriteFrame*>& getRecallAnimationFrames();  // -[GameData getRecallAnimationFrames]
    ax::Vector<ax::SpriteFrame*>& getHitAnimationFrames();     // -[GameData getHitAnimationFrames]
    ax::Vector<ax::SpriteFrame*>& getHealAnimationFrames();    // -[GameData getHealAnimationFrames]
    void updateMicromonStats(ax::ValueMap& stats0);            // -[GameData updateMicromonStats:]
    void createPartyStats();                                   // -[GameData createPartyStats]
    void resetAllData();                                       // -[GameData resetAllData]
    void dummyFile();                                          // -[GameData dummyFile]
    void saveGame();                                           // -[GameData saveGame]
    void performAutoSave();                                    // -[GameData performAutoSave]
    void createAutoSaveData();                                 // -[GameData createAutoSaveData]
    bool prepareSprites();                                     // -[GameData prepareSprites]
    void deleteGame();                                         // -[GameData deleteGame]
    void loadGame();                                           // -[GameData loadGame]
    void checkForSupport();                                    // -[GameData checkForSupport]
    ax::ValueMap productForProductID(const std::string& id0);  // -[GameData productForProductID:]
    std::string reverseString(const std::string& string0);     // -[GameData reverseString:]
    void showPromptWithTextAndDarkScreen(const std::string& text0,
                                         bool screen1);  // -[GameData showPromptWithText:andDarkScreen:]
    bool hasPrompt();                                    // -[GameData hasPrompt]
    void removePrompt();                                 // -[GameData removePrompt]
    bool isNormalText(const std::string& text0);         // -[GameData isNormalText:]
    void log(const std::string& log0);                   // -[GameData log:]
    void printLog();                                     // -[GameData printLog]
    void printCurrentLog();                              // -[GameData printCurrentLog]
    bool savedGameExists();                              // -[GameData savedGameExists]
    std::string dataFilePath();                          // -[GameData dataFilePath]
    void healMicromon(ax::ValueMap& micromon0);          // -[GameData healMicromon:]
    void setupInitialPartyStats();                       // -[GameData setupInitialPartyStats]
    void setupMobsStats();                               // -[GameData setupMobsStats]
    void useItemOnMicromon(const std::string& item0, ax::ValueMap& micromon1);  // -[GameData useItem:onMicromon:]
    int totalItems();                                                           // -[GameData totalItems]
    int amountForCategory(int category0);                                       // -[GameData amountForCategory:]
    void captureMicromonWithData(const ax::ValueMap& data0);                    // -[GameData captureMicromonWithData:]
    ax::ValueMap deepMicromonDataCopyFromOriginal(
        const ax::ValueMap& original0);                               // -[GameData deepMicromonDataCopyFromOriginal:]
    bool hasItem(const std::string& item0);                           // -[GameData hasItem:]
    void updateEggHatchingCounters();                                 // -[GameData updateEggHatchingCounters]
    void setNewGlowingGrassTimer();                                   // -[GameData setNewGlowingGrassTimer]
    ax::ValueVector getItemEffectsForItem(const std::string& item0);  // -[GameData getItemEffectsForItem:]
    bool canItemBeUsedOnMicromonItemName(const ax::ValueMap& micromon0,
                                         const std::string& name1);  // -[GameData canItemBeUsedOnMicromon:itemName:]
    void removeAllStatusEffectsFromParty();                          // -[GameData removeAllStatusEffectsFromParty]
    void removeParticipationListsFromParty();                        // -[GameData removeParticipationListsFromParty]
    ax::ValueMap increaseStatsForMicromonTimes(ax::ValueMap& micromon0,
                                               int times1);  // -[GameData increaseStatsForMicromon:times:]
    bool loadGraphicContext();                               // -[GameData loadGraphicContext]
    float increaseStatForLevelUpNamedOnMicromonWithGrowthRate(
        const std::string& named0,
        ax::ValueMap& micromon1,
        float rate2);           // -[GameData increaseStatForLevelUpNamed:onMicromon:withGrowthRate:]
    void refreshMusicVolume();  // -[GameData refreshMusicVolume]
    void refreshSoundVolume();  // -[GameData refreshSoundVolume]
    int priceForEggOfMicromon(const std::string& micromon0);  // -[GameData priceForEggOfMicromon:]
    ax::ValueMap getSavedData();                              // -[GameData getSavedData]
    int usageForMicromon(const std::string& micromon0);       // -[GameData usageForMicromon:]
    void micromonUsed(const std::string& used0);              // -[GameData micromonUsed:]
    void updateFavoriteMicromon();                            // -[GameData updateFavoriteMicromon]
    void analyzeParty(const ax::ValueVector& party0);         // -[GameData analyzeParty:]
    ax::ValueMap generateDataForMicromonWithLevelAndGrowthRate(
        const std::string& micromon0,
        int level1,
        int rate2);  // -[GameData generateDataForMicromon:withLevel:andGrowthRate:]
    ax::ValueMap generateDataForMicromonWithLevelAndGrowthRateWithLimitedSkillset(
        const std::string& micromon0,
        int level1,
        int rate2,
        bool skillset3);  // -[GameData generateDataForMicromon:withLevel:andGrowthRate:withLimitedSkillset:]
    void calculateMobDataWithMicromonWithLevelAndGrowthRate(
        const std::string& micromon0,
        int level1,
        float rate2);                        // -[GameData calculateMobDataWithMicromon:withLevel:andGrowthRate:]
    int completedQuests();                   // -[GameData completedQuests]
    int totalQuests();                       // -[GameData totalQuests]
    bool hasVehicle();                       // -[GameData hasVehicle]
    bool usingVehicle();                     // -[GameData usingVehicle]
    void development_rebuildItems();         // -[GameData development_rebuildItems]
    bool checkVehicle();                     // -[GameData checkVehicle]
    void development_rebuildQuests();        // -[GameData development_rebuildQuests]
    void development_rebuildSwitches();      // -[GameData development_rebuildSwitches]
    void development_rebuildPlayerData();    // -[GameData development_rebuildPlayerData]
    void development_rebuildQuestSignals();  // -[GameData development_rebuildQuestSignals]
    bool iphone5();                          // -[GameData iphone5]
    bool ipad();                             // -[GameData ipad]
    bool ipadRetina();                       // -[GameData ipadRetina]
    void superMemoryFlush();                 // -[GameData superMemoryFlush]
    int normalChips();                       // -[GameData normalChips]
    int superChips();                        // -[GameData superChips]
    int masterChips();                       // -[GameData masterChips]
    void consumeNormalChip();                // -[GameData consumeNormalChip]
    void consumeSuperChip();                 // -[GameData consumeSuperChip]
    void consumeMasterChip();                // -[GameData consumeMasterChip]
    int normalChipPrice();                   // -[GameData normalChipPrice]
    int superChipPrice();                    // -[GameData superChipPrice]
    int masterChipPrice();                   // -[GameData masterChipPrice]
    int gold();                              // -[GameData gold]
    int diamonds();                          // -[GameData diamonds]
    void setGold(int gold0);                 // -[GameData setGold:]
    void setDiamonds(int diamonds0);         // -[GameData setDiamonds:]
    void addGold(int gold0);                 // -[GameData addGold:]
    void addDiamonds(int diamonds0);         // -[GameData addDiamonds:]
    int silverEggs();                        // -[GameData silverEggs]
    int goldenEggs();                        // -[GameData goldenEggs]
    void setSilverEggs(int eggs0);           // -[GameData setSilverEggs:]
    void setGoldenEggs(int eggs0);           // -[GameData setGoldenEggs:]
    int silverEggPrice();                    // -[GameData silverEggPrice]
    int goldenEggPrice();                    // -[GameData goldenEggPrice]
    void clearPartyStatusEffects();          // -[GameData clearPartyStatusEffects]
    ax::ValueVector allMicromonNamesExcluding(
        const ax::ValueVector& excluding0);  // -[GameData allMicromonNamesExcluding:]
    ax::ValueVector allMicromonNamesExcludingOfCategory(
        const ax::ValueVector& excluding0,
        const std::string& category1);  // -[GameData allMicromonNamesExcluding:ofCategory:]
    ax::ValueVector allMicromonNamesExcludingOfQuality(
        const ax::ValueVector& excluding0,
        int quality1);                   // -[GameData allMicromonNamesExcluding:ofQuality:]
    int highestQualityIndexPossessed();  // -[GameData highestQualityIndexPossessed]
    ax::ValueVector monstersWithQualityFromToWithin(
        int from0,
        int to1,
        const ax::ValueVector& within2);  // -[GameData monstersWithQualityFrom:to:within:]
    ax::ValueVector extractRandomElementsFrom(int extract0,
                                              const ax::ValueVector& from1);  // -[GameData extract:randomElementsFrom:]
    ax::ValueVector extractWithRepeatsRandomElementsFrom(
        int repeats0,
        const ax::ValueVector& from1);               // -[GameData extractWithRepeats:randomElementsFrom:]
    void addCompletedQuest(int quest0);              // -[GameData addCompletedQuest:]
    void addIncompleteQuest(int quest0);             // -[GameData addIncompleteQuest:]
    ax::ValueVector& getOrderedCompletedQuests();    // -[GameData getOrderedCompletedQuests]
    ax::ValueVector& getOrderedIncompleteQuests();   // -[GameData getOrderedIncompleteQuests]
    bool boolForSwitch(const std::string& switch0);  // -[GameData boolForSwitch:]
    void absoluteReleaseDesired(ax::Object* release0, int desired1);  // -[GameData absoluteRelease:desired:]
    void generateMicromonOrderList();                                 // -[GameData generateMicromonOrderList]
    std::string preEvolutionForMicromonFromList(
        const std::string& micromon0,
        const ax::ValueVector& list1);  // -[GameData preEvolutionForMicromon:fromList:]
    std::string evolutionForMicromonFromList(
        const std::string& micromon0,
        const ax::ValueVector& list1);  // -[GameData evolutionForMicromon:fromList:]
    ax::ValueVector allMicromonWithElementFromList(
        const std::string& element0,
        const ax::ValueVector& list1);                                 // -[GameData allMicromonWithElement:fromList:]
    ax::Object* randomMicromonWithQuality(int quality0);               // -[GameData randomMicromonWithQuality:]
    int chosenMobIndexFromMobsInfo(const ax::ValueVector& info0);      // -[GameData chosenMobIndexFromMobsInfo:]
    int apparitionRateForMicromon(const std::string& micromon0);       // -[GameData apparitionRateForMicromon:]
    void receiveItemsFromPurchaseWithData(const ax::ValueMap& data0);  // -[GameData receiveItemsFromPurchaseWithData:]
    ax::ValueVector lootItems();                                       // -[GameData lootItems]
    int averageLevelOfThreeStrongestMicromon();  // -[GameData averageLevelOfThreeStrongestMicromon]
    int indexOfHighestLevelMicromonFromArray(
        const ax::ValueVector& array0);                          // -[GameData indexOfHighestLevelMicromonFromArray:]
    int wheelGrowthForMicromonNamed(const std::string& named0);  // -[GameData wheelGrowthForMicromonNamed:]
    int indexOfHighestGrowthMicromonFromArray(
        const ax::ValueVector& array0);  // -[GameData indexOfHighestGrowthMicromonFromArray:]
    void addNumbersWithValueInto(int add0,
                                 int value1,
                                 ax::ValueVector& into2);  // -[GameData add:numbersWithValue:into:]
    void removeOneStringFromArray(const std::string& string0,
                                  ax::ValueVector& array1);           // -[GameData removeOneString:fromArray:]
    bool connectedToInternet();                                       // -[GameData connectedToInternet]
    std::string categoryForMicromon(const std::string& micromon0);    // -[GameData categoryForMicromon:]
    int qualityForMicromon(const std::string& micromon0);             // -[GameData qualityForMicromon:]
    void validateSkillTrees();                                        // -[GameData validateSkillTrees]
    void validateSkillTreeConsistency();                              // -[GameData validateSkillTreeConsistency]
    void validateATBPortraits();                                      // -[GameData validateATBPortraits]
    void validateMicromonStats();                                     // -[GameData validateMicromonStats]
    void validateTrainerData();                                       // -[GameData validateTrainerData]
    void validateExamineEvents();                                     // -[GameData validateExamineEvents]
    ax::ValueVector partyForTrainerNamed(const std::string& named0);  // -[GameData partyForTrainerNamed:]
    ax::Vec2 frontPositionForMonster(const std::string& monster0);    // -[GameData frontPositionForMonster:]
    ax::ValueVector skillsOfCategoryInArray(const std::string& category0,
                                            const ax::ValueVector& array1);  // -[GameData skillsOfCategory:inArray:]
    ax::ValueVector skillsOfCategoriesInArray(
        const ax::ValueVector& categories0,
        const ax::ValueVector& array1);  // -[GameData skillsOfCategories:inArray:]
    bool isSkillOfCategory(const std::string& skill0, const std::string& category1);  // -[GameData isSkill:ofCategory:]
    bool isSkillOfACategoryIn(const std::string& skill0,
                              const ax::ValueVector& in1);  // -[GameData isSkill:ofACategoryIn:]
    bool monsterHasSkillInSkillTree(const ax::ValueMap& monster0,
                                    const std::string& tree1);  // -[GameData monster:hasSkillInSkillTree:]
    int randomGrowthRateForWildMicromon();                      // -[GameData randomGrowthRateForWildMicromon]
    void showNowSaving();                                       // -[GameData showNowSaving]
    void killNode(ax::Node* node0);                             // -[GameData killNode:]
    void setPaddingForLabelTo(ax::Node* label0, float to1);     // -[GameData setPaddingForLabel:to:]
    void checkLanguage();                                       // -[GameData checkLanguage]
    void createEncryptionPassword();                            // -[GameData createEncryptionPassword]
    std::string getEncryptionPassword();                        // -[GameData getEncryptionPassword]
    void reportMemoryUsage();                                   // -[GameData reportMemoryUsage]
    int getMemoryUsage();                                       // -[GameData getMemoryUsage]
    bool shouldUseAnotherFormatForLowQualityMapFile(
        const std::string& file0);  // -[GameData shouldUseAnotherFormatForLowQualityMapFile:]
    void setMenuToEnabledValue(ax::Menu* menu0, bool value1);               // -[GameData setMenu:toEnabledValue:]
    bool canVibrate();                                                      // -[GameData canVibrate]
    int averagePartyLevel();                                                // -[GameData averagePartyLevel]
    void defeatedTrainer(const std::string& trainer0);                      // -[GameData defeatedTrainer:]
    void updateTrainerTimers();                                             // -[GameData updateTrainerTimers]
    int timesDefeatedTrainer(const std::string& trainer0);                  // -[GameData timesDefeatedTrainer:]
    std::string encodeStringTimes(const std::string& string0, int times1);  // -[GameData encodeString:times:]
    std::string decodeStringTimes(const std::string& string0, int times1);  // -[GameData decodeString:times:]
    void untaintPlayerDataWithTaintingLevel(ax::ValueMap& data0,
                                            int level1);  // -[GameData untaintPlayerData:withTaintingLevel:]
    void taintPlayerDataWithTaintingLevel(ax::ValueMap& data0,
                                          int level1);          // -[GameData taintPlayerData:withTaintingLevel:]
    int diamondPriceForMicromon(const std::string& micromon0);  // -[GameData diamondPriceForMicromon:]
    int corrections();                                          // -[GameData corrections]
    void addCorrection();                                       // -[GameData addCorrection]
    void requestReview();                                       // -[GameData requestReview]
    void alertViewClickedButtonAtIndex(ax::Object* view0, int index1);  // -[GameData alertView:clickedButtonAtIndex:]
    void alertViewCancel(ax::Object* cancel0);                          // -[GameData alertViewCancel:]
    ax::Sprite* healAnimation();                                        // -[GameData healAnimation]
    ax::Color3B useColorForItem(const std::string& item0);              // -[GameData useColorForItem:]
    bool loadGameSounds();                                              // -[GameData loadGameSounds]
    ax::ValueMap unencryptFile(const std::string& file0);               // -[GameData unencryptFile:]
    bool usingCanisterSystem() const
    {
        return _usingCanisterSystem;
    }  // PORT: -[GameData usingCanisterSystem] (generated)
    void setUsingCanisterSystem(bool v)
    {
        _usingCanisterSystem = v;
    }  // PORT: -[GameData setUsingCanisterSystem:] (generated)
    ax::ValueMap& tempPartyLevelUpInfo()
    {
        return _tempPartyLevelUpInfo;
    }  // PORT: -[GameData tempPartyLevelUpInfo] (generated)
    const ax::ValueMap& tempPartyLevelUpInfo() const { return _tempPartyLevelUpInfo; }
    void setTempPartyLevelUpInfo(const ax::ValueMap& v)
    {
        _tempPartyLevelUpInfo = v;
    }                                                       // PORT: -[GameData setTempPartyLevelUpInfo:] (generated)
    float joystickSpeed() const { return _joystickSpeed; }  // PORT: -[GameData joystickSpeed] (generated)
    void setJoystickSpeed(float v) { _joystickSpeed = v; }  // PORT: -[GameData setJoystickSpeed:] (generated)
    ax::ValueMap& mobsData() { return _mobsData; }          // PORT: -[GameData mobsData] (generated)
    const ax::ValueMap& mobsData() const { return _mobsData; }
    void setMobsData(const ax::ValueMap& v) { _mobsData = v; }        // PORT: -[GameData setMobsData:] (generated)
    ax::ValueMap& statusEffectsData() { return _statusEffectsData; }  // PORT: -[GameData statusEffectsData] (generated)
    const ax::ValueMap& statusEffectsData() const { return _statusEffectsData; }
    void setStatusEffectsData(const ax::ValueMap& v)
    {
        _statusEffectsData = v;
    }                                                    // PORT: -[GameData setStatusEffectsData:] (generated)
    std::string& weatherName() { return _weatherName; }  // PORT: -[GameData weatherName] (generated)
    const std::string& weatherName() const { return _weatherName; }
    void setWeatherName(const std::string& v) { _weatherName = v; }  // PORT: -[GameData setWeatherName:] (generated)
    ax::ValueMap& weatherData() { return _weatherData; }             // PORT: -[GameData weatherData] (generated)
    const ax::ValueMap& weatherData() const { return _weatherData; }
    void setWeatherData(const ax::ValueMap& v) { _weatherData = v; }  // PORT: -[GameData setWeatherData:] (generated)
    ax::ValueVector& latestSchedulerCalls()
    {
        return _latestSchedulerCalls;
    }  // PORT: -[GameData latestSchedulerCalls] (generated)
    const ax::ValueVector& latestSchedulerCalls() const { return _latestSchedulerCalls; }
    void setLatestSchedulerCalls(const ax::ValueVector& v)
    {
        _latestSchedulerCalls = v;
    }                                            // PORT: -[GameData setLatestSchedulerCalls:] (generated)
    std::string& mapName() { return _mapName; }  // PORT: -[GameData mapName] (generated)
    const std::string& mapName() const { return _mapName; }
    void setMapName(const std::string& v) { _mapName = v; }      // PORT: -[GameData setMapName:] (generated)
    std::string& tempQuestSource() { return _tempQuestSource; }  // PORT: -[GameData tempQuestSource] (generated)
    const std::string& tempQuestSource() const { return _tempQuestSource; }
    void setTempQuestSource(const std::string& v)
    {
        _tempQuestSource = v;
    }                                                            // PORT: -[GameData setTempQuestSource:] (generated)
    ax::Vec2 playerPosition() const { return _playerPosition; }  // PORT: -[GameData playerPosition] (generated)
    void setPlayerPosition(const ax::Vec2& v)
    {
        _playerPosition = v;
    }                                                            // PORT: -[GameData setPlayerPosition:] (generated)
    std::string& playerDirection() { return _playerDirection; }  // PORT: -[GameData playerDirection] (generated)
    const std::string& playerDirection() const { return _playerDirection; }
    void setPlayerDirection(const std::string& v)
    {
        _playerDirection = v;
    }                                                             // PORT: -[GameData setPlayerDirection:] (generated)
    ax::ValueMap& mapPropertyData() { return _mapPropertyData; }  // PORT: -[GameData mapPropertyData] (generated)
    const ax::ValueMap& mapPropertyData() const { return _mapPropertyData; }
    void setMapPropertyData(const ax::ValueMap& v)
    {
        _mapPropertyData = v;
    }                                                 // PORT: -[GameData setMapPropertyData:] (generated)
    ax::ValueMap& questData() { return _questData; }  // PORT: -[GameData questData] (generated)
    const ax::ValueMap& questData() const { return _questData; }
    void setQuestData(const ax::ValueMap& v) { _questData = v; }  // PORT: -[GameData setQuestData:] (generated)
    ax::ValueMap& actionsData() { return _actionsData; }          // PORT: -[GameData actionsData] (generated)
    const ax::ValueMap& actionsData() const { return _actionsData; }
    void setActionsData(const ax::ValueMap& v) { _actionsData = v; }  // PORT: -[GameData setActionsData:] (generated)
    ax::ValueMap& eventQuestSignalData()
    {
        return _eventQuestSignalData;
    }  // PORT: -[GameData eventQuestSignalData] (generated)
    const ax::ValueMap& eventQuestSignalData() const { return _eventQuestSignalData; }
    void setEventQuestSignalData(const ax::ValueMap& v)
    {
        _eventQuestSignalData = v;
    }                                               // PORT: -[GameData setEventQuestSignalData:] (generated)
    ax::ValueMap& switches() { return _switches; }  // PORT: -[GameData switches] (generated)
    const ax::ValueMap& switches() const { return _switches; }
    void setSwitches(const ax::ValueMap& v) { _switches = v; }  // PORT: -[GameData setSwitches:] (generated)
    ax::ValueMap& variables() { return _variables; }            // PORT: -[GameData variables] (generated)
    const ax::ValueMap& variables() const { return _variables; }
    void setVariables(const ax::ValueMap& v) { _variables = v; }  // PORT: -[GameData setVariables:] (generated)
    ax::ValueMap& stuckInfo() { return _stuckInfo; }              // PORT: -[GameData stuckInfo] (generated)
    const ax::ValueMap& stuckInfo() const { return _stuckInfo; }
    void setStuckInfo(const ax::ValueMap& v) { _stuckInfo = v; }  // PORT: -[GameData setStuckInfo:] (generated)
    bool greenTransferAnimation() const
    {
        return _greenTransferAnimation;
    }  // PORT: -[GameData greenTransferAnimation] (generated)
    void setGreenTransferAnimation(bool v)
    {
        _greenTransferAnimation = v;
    }                                                 // PORT: -[GameData setGreenTransferAnimation:] (generated)
    ax::ValueMap& shopsData() { return _shopsData; }  // PORT: -[GameData shopsData] (generated)
    const ax::ValueMap& shopsData() const { return _shopsData; }
    void setShopsData(const ax::ValueMap& v) { _shopsData = v; }  // PORT: -[GameData setShopsData:] (generated)
    ax::ValueMap& wheelData() { return _wheelData; }              // PORT: -[GameData wheelData] (generated)
    const ax::ValueMap& wheelData() const { return _wheelData; }
    void setWheelData(const ax::ValueMap& v) { _wheelData = v; }  // PORT: -[GameData setWheelData:] (generated)
    ax::ValueMap& supportData() { return _supportData; }          // PORT: -[GameData supportData] (generated)
    const ax::ValueMap& supportData() const { return _supportData; }
    void setSupportData(const ax::ValueMap& v) { _supportData = v; }  // PORT: -[GameData setSupportData:] (generated)
    ax::ValueMap& playerData() { return _playerData; }                // PORT: -[GameData playerData] (generated)
    const ax::ValueMap& playerData() const { return _playerData; }
    void setPlayerData(const ax::ValueMap& v) { _playerData = v; }  // PORT: -[GameData setPlayerData:] (generated)
    bool weather() const { return _weather; }                       // PORT: -[GameData weather] (generated)
    void setWeather(bool v) { _weather = v; }                       // PORT: -[GameData setWeather:] (generated)
    ax::ValueMap& boxPuzzleData() { return _boxPuzzleData; }        // PORT: -[GameData boxPuzzleData] (generated)
    const ax::ValueMap& boxPuzzleData() const { return _boxPuzzleData; }
    void setBoxPuzzleData(const ax::ValueMap& v)
    {
        _boxPuzzleData = v;
    }  // PORT: -[GameData setBoxPuzzleData:] (generated)
    bool needTransferRefresh() const
    {
        return _needTransferRefresh;
    }  // PORT: -[GameData needTransferRefresh] (generated)
    void setNeedTransferRefresh(bool v)
    {
        _needTransferRefresh = v;
    }                                             // PORT: -[GameData setNeedTransferRefresh:] (generated)
    ax::ValueMap& mobimon() { return _mobimon; }  // PORT: -[GameData mobimon] (generated)
    const ax::ValueMap& mobimon() const { return _mobimon; }
    void setMobimon(const ax::ValueMap& v) { _mobimon = v; }  // PORT: -[GameData setMobimon:] (generated)
    ax::ValueMap& skillsData() { return _skillsData; }        // PORT: -[GameData skillsData] (generated)
    const ax::ValueMap& skillsData() const { return _skillsData; }
    void setSkillsData(const ax::ValueMap& v) { _skillsData = v; }  // PORT: -[GameData setSkillsData:] (generated)
    ax::ValueVector& temp_lastParticipationList()
    {
        return _temp_lastParticipationList;
    }  // PORT: -[GameData temp_lastParticipationList] (generated)
    const ax::ValueVector& temp_lastParticipationList() const { return _temp_lastParticipationList; }
    void setTemp_lastParticipationList(const ax::ValueVector& v)
    {
        _temp_lastParticipationList = v;
    }  // PORT: -[GameData setTemp_lastParticipationList:] (generated)
    int temp_lastBattleTurns() const
    {
        return _temp_lastBattleTurns;
    }  // PORT: -[GameData temp_lastBattleTurns] (generated)
    void setTemp_lastBattleTurns(int v)
    {
        _temp_lastBattleTurns = v;
    }  // PORT: -[GameData setTemp_lastBattleTurns:] (generated)
    int temp_lastBattleDeaths() const
    {
        return _temp_lastBattleDeaths;
    }  // PORT: -[GameData temp_lastBattleDeaths] (generated)
    void setTemp_lastBattleDeaths(int v)
    {
        _temp_lastBattleDeaths = v;
    }  // PORT: -[GameData setTemp_lastBattleDeaths:] (generated)
    int temp_lastExperienceReward() const
    {
        return _temp_lastExperienceReward;
    }  // PORT: -[GameData temp_lastExperienceReward] (generated)
    void setTemp_lastExperienceReward(int v)
    {
        _temp_lastExperienceReward = v;
    }  // PORT: -[GameData setTemp_lastExperienceReward:] (generated)
    ax::ValueMap& tempGrassStatus() { return _tempGrassStatus; }  // PORT: -[GameData tempGrassStatus] (generated)
    const ax::ValueMap& tempGrassStatus() const { return _tempGrassStatus; }
    void setTempGrassStatus(const ax::ValueMap& v)
    {
        _tempGrassStatus = v;
    }  // PORT: -[GameData setTempGrassStatus:] (generated)
    bool returningFromBattle() const
    {
        return _returningFromBattle;
    }  // PORT: -[GameData returningFromBattle] (generated)
    void setReturningFromBattle(bool v)
    {
        _returningFromBattle = v;
    }  // PORT: -[GameData setReturningFromBattle:] (generated)
    ax::ValueMap& allMapsGrassTimers()
    {
        return _allMapsGrassTimers;
    }  // PORT: -[GameData allMapsGrassTimers] (generated)
    const ax::ValueMap& allMapsGrassTimers() const { return _allMapsGrassTimers; }
    void setAllMapsGrassTimers(const ax::ValueMap& v)
    {
        _allMapsGrassTimers = v;
    }                                                 // PORT: -[GameData setAllMapsGrassTimers:] (generated)
    int incomingMob() const { return _incomingMob; }  // PORT: -[GameData incomingMob] (generated)
    void setIncomingMob(int v) { _incomingMob = v; }  // PORT: -[GameData setIncomingMob:] (generated)
    std::string& tempBGMBeingPlayed()
    {
        return _tempBGMBeingPlayed;
    }  // PORT: -[GameData tempBGMBeingPlayed] (generated)
    const std::string& tempBGMBeingPlayed() const { return _tempBGMBeingPlayed; }
    void setTempBGMBeingPlayed(const std::string& v)
    {
        _tempBGMBeingPlayed = v;
    }                                               // PORT: -[GameData setTempBGMBeingPlayed:] (generated)
    ax::ValueMap& newsData() { return _newsData; }  // PORT: -[GameData newsData] (generated)
    const ax::ValueMap& newsData() const { return _newsData; }
    void setNewsData(const ax::ValueMap& v) { _newsData = v; }      // PORT: -[GameData setNewsData:] (generated)
    bool timeLayerDay() const { return _timeLayerDay; }             // PORT: -[GameData timeLayerDay] (generated)
    void setTimeLayerDay(bool v) { _timeLayerDay = v; }             // PORT: -[GameData setTimeLayerDay:] (generated)
    float timeLayerTimer() const { return _timeLayerTimer; }        // PORT: -[GameData timeLayerTimer] (generated)
    void setTimeLayerTimer(float v) { _timeLayerTimer = v; }        // PORT: -[GameData setTimeLayerTimer:] (generated)
    float timeCycleRotation() const { return _timeCycleRotation; }  // PORT: -[GameData timeCycleRotation] (generated)
    void setTimeCycleRotation(float v)
    {
        _timeCycleRotation = v;
    }  // PORT: -[GameData setTimeCycleRotation:] (generated)
    bool lastConfirmationBoxAnswer() const
    {
        return _lastConfirmationBoxAnswer;
    }  // PORT: -[GameData lastConfirmationBoxAnswer] (generated)
    void setLastConfirmationBoxAnswer(bool v)
    {
        _lastConfirmationBoxAnswer = v;
    }                                                   // PORT: -[GameData setLastConfirmationBoxAnswer:] (generated)
    float dayDuration() const { return _dayDuration; }  // PORT: -[GameData dayDuration] (generated)
    void setDayDuration(float v) { _dayDuration = v; }  // PORT: -[GameData setDayDuration:] (generated)
    int testValue() const { return _testValue; }        // PORT: -[GameData testValue] (generated)
    void setTestValue(int v) { _testValue = v; }        // PORT: -[GameData setTestValue:] (generated)
    ax::ValueVector& cachedBackPNGMobimonFiles()
    {
        return _cachedBackPNGMobimonFiles;
    }  // PORT: -[GameData cachedBackPNGMobimonFiles] (generated)
    const ax::ValueVector& cachedBackPNGMobimonFiles() const { return _cachedBackPNGMobimonFiles; }
    void setCachedBackPNGMobimonFiles(const ax::ValueVector& v)
    {
        _cachedBackPNGMobimonFiles = v;
    }  // PORT: -[GameData setCachedBackPNGMobimonFiles:] (generated)
    ax::ValueVector& cachedBackPLISTMobimonFiles()
    {
        return _cachedBackPLISTMobimonFiles;
    }  // PORT: -[GameData cachedBackPLISTMobimonFiles] (generated)
    const ax::ValueVector& cachedBackPLISTMobimonFiles() const { return _cachedBackPLISTMobimonFiles; }
    void setCachedBackPLISTMobimonFiles(const ax::ValueVector& v)
    {
        _cachedBackPLISTMobimonFiles = v;
    }  // PORT: -[GameData setCachedBackPLISTMobimonFiles:] (generated)
    ax::ValueVector& cachedFrontPNGMobimonFiles()
    {
        return _cachedFrontPNGMobimonFiles;
    }  // PORT: -[GameData cachedFrontPNGMobimonFiles] (generated)
    const ax::ValueVector& cachedFrontPNGMobimonFiles() const { return _cachedFrontPNGMobimonFiles; }
    void setCachedFrontPNGMobimonFiles(const ax::ValueVector& v)
    {
        _cachedFrontPNGMobimonFiles = v;
    }  // PORT: -[GameData setCachedFrontPNGMobimonFiles:] (generated)
    ax::ValueVector& cachedFrontPLISTMobimonFiles()
    {
        return _cachedFrontPLISTMobimonFiles;
    }  // PORT: -[GameData cachedFrontPLISTMobimonFiles] (generated)
    const ax::ValueVector& cachedFrontPLISTMobimonFiles() const { return _cachedFrontPLISTMobimonFiles; }
    void setCachedFrontPLISTMobimonFiles(const ax::ValueVector& v)
    {
        _cachedFrontPLISTMobimonFiles = v;
    }  // PORT: -[GameData setCachedFrontPLISTMobimonFiles:] (generated)
    ax::ValueMap& tempExpMap() { return _tempExpMap; }  // PORT: -[GameData tempExpMap] (generated)
    const ax::ValueMap& tempExpMap() const { return _tempExpMap; }
    void setTempExpMap(const ax::ValueMap& v) { _tempExpMap = v; }  // PORT: -[GameData setTempExpMap:] (generated)
    ax::ValueVector& tempEvolutionData()
    {
        return _tempEvolutionData;
    }  // PORT: -[GameData tempEvolutionData] (generated)
    const ax::ValueVector& tempEvolutionData() const { return _tempEvolutionData; }
    void setTempEvolutionData(const ax::ValueVector& v)
    {
        _tempEvolutionData = v;
    }  // PORT: -[GameData setTempEvolutionData:] (generated)
    ax::ValueMap& evolutionSceneAssets()
    {
        return _evolutionSceneAssets;
    }  // PORT: -[GameData evolutionSceneAssets] (generated)
    const ax::ValueMap& evolutionSceneAssets() const { return _evolutionSceneAssets; }
    void setEvolutionSceneAssets(const ax::ValueMap& v)
    {
        _evolutionSceneAssets = v;
    }  // PORT: -[GameData setEvolutionSceneAssets:] (generated)
    bool lookingForDeadMicromon() const
    {
        return _lookingForDeadMicromon;
    }  // PORT: -[GameData lookingForDeadMicromon] (generated)
    void setLookingForDeadMicromon(bool v)
    {
        _lookingForDeadMicromon = v;
    }  // PORT: -[GameData setLookingForDeadMicromon:] (generated)
    ax::ValueVector& tempCapturedMicromonData()
    {
        return _tempCapturedMicromonData;
    }  // PORT: -[GameData tempCapturedMicromonData] (generated)
    const ax::ValueVector& tempCapturedMicromonData() const { return _tempCapturedMicromonData; }
    void setTempCapturedMicromonData(const ax::ValueVector& v)
    {
        _tempCapturedMicromonData = v;
    }  // PORT: -[GameData setTempCapturedMicromonData:] (generated)
    ax::ValueMap& evolutionData() { return _evolutionData; }  // PORT: -[GameData evolutionData] (generated)
    const ax::ValueMap& evolutionData() const { return _evolutionData; }
    void setEvolutionData(const ax::ValueMap& v)
    {
        _evolutionData = v;
    }                                                        // PORT: -[GameData setEvolutionData:] (generated)
    std::string& tempBattleBGM() { return _tempBattleBGM; }  // PORT: -[GameData tempBattleBGM] (generated)
    const std::string& tempBattleBGM() const { return _tempBattleBGM; }
    void setTempBattleBGM(const std::string& v)
    {
        _tempBattleBGM = v;
    }                                                              // PORT: -[GameData setTempBattleBGM:] (generated)
    int tempMobToFight() const { return _tempMobToFight; }         // PORT: -[GameData tempMobToFight] (generated)
    void setTempMobToFight(int v) { _tempMobToFight = v; }         // PORT: -[GameData setTempMobToFight:] (generated)
    bool transitioningMaps() const { return _transitioningMaps; }  // PORT: -[GameData transitioningMaps] (generated)
    void setTransitioningMaps(bool v)
    {
        _transitioningMaps = v;
    }                                                 // PORT: -[GameData setTransitioningMaps:] (generated)
    ax::ValueMap& itemsData() { return _itemsData; }  // PORT: -[GameData itemsData] (generated)
    const ax::ValueMap& itemsData() const { return _itemsData; }
    void setItemsData(const ax::ValueMap& v) { _itemsData = v; }    // PORT: -[GameData setItemsData:] (generated)
    ax::Vec2 extraPostion() const { return _extraPostion; }         // PORT: -[GameData extraPostion] (generated)
    void setExtraPostion(const ax::Vec2& v) { _extraPostion = v; }  // PORT: -[GameData setExtraPostion:] (generated)
    ax::ValueVector& questAnnouncementQueue()
    {
        return _questAnnouncementQueue;
    }  // PORT: -[GameData questAnnouncementQueue] (generated)
    const ax::ValueVector& questAnnouncementQueue() const { return _questAnnouncementQueue; }
    void setQuestAnnouncementQueue(const ax::ValueVector& v)
    {
        _questAnnouncementQueue = v;
    }  // PORT: -[GameData setQuestAnnouncementQueue:] (generated)
    int inventoryCapacity() const { return _inventoryCapacity; }  // PORT: -[GameData inventoryCapacity] (generated)
    void setInventoryCapacity(int v) { _inventoryCapacity = v; }  // PORT: -[GameData setInventoryCapacity:] (generated)
    std::string& partyMenuSource() { return _partyMenuSource; }   // PORT: -[GameData partyMenuSource] (generated)
    const std::string& partyMenuSource() const { return _partyMenuSource; }
    void setPartyMenuSource(const std::string& v)
    {
        _partyMenuSource = v;
    }                                                        // PORT: -[GameData setPartyMenuSource:] (generated)
    std::string& tempItemToUse() { return _tempItemToUse; }  // PORT: -[GameData tempItemToUse] (generated)
    const std::string& tempItemToUse() const { return _tempItemToUse; }
    void setTempItemToUse(const std::string& v)
    {
        _tempItemToUse = v;
    }                                                      // PORT: -[GameData setTempItemToUse:] (generated)
    std::string& tempShopName() { return _tempShopName; }  // PORT: -[GameData tempShopName] (generated)
    const std::string& tempShopName() const { return _tempShopName; }
    void setTempShopName(const std::string& v) { _tempShopName = v; }  // PORT: -[GameData setTempShopName:] (generated)
    ax::ValueMap& elementsData() { return _elementsData; }             // PORT: -[GameData elementsData] (generated)
    const ax::ValueMap& elementsData() const { return _elementsData; }
    void setElementsData(const ax::ValueMap& v)
    {
        _elementsData = v;
    }  // PORT: -[GameData setElementsData:] (generated)
    bool initialLoadComplete() const
    {
        return _initialLoadComplete;
    }  // PORT: -[GameData initialLoadComplete] (generated)
    void setInitialLoadComplete(bool v)
    {
        _initialLoadComplete = v;
    }  // PORT: -[GameData setInitialLoadComplete:] (generated)
    ax::Texture2D* tempScreenshot() const { return _tempScreenshot; }  // PORT: -[GameData tempScreenshot] (generated)
    void setTempScreenshot(ax::Texture2D* v)
    {
        _tempScreenshot = v;
    }  // PORT: -[GameData setTempScreenshot:] (generated)
    ax::ValueMap& tempBattleInformation()
    {
        return _tempBattleInformation;
    }  // PORT: -[GameData tempBattleInformation] (generated)
    const ax::ValueMap& tempBattleInformation() const { return _tempBattleInformation; }
    void setTempBattleInformation(const ax::ValueMap& v)
    {
        _tempBattleInformation = v;
    }                                                     // PORT: -[GameData setTempBattleInformation:] (generated)
    ax::ValueMap& trainerData() { return _trainerData; }  // PORT: -[GameData trainerData] (generated)
    const ax::ValueMap& trainerData() const { return _trainerData; }
    void setTrainerData(const ax::ValueMap& v) { _trainerData = v; }  // PORT: -[GameData setTrainerData:] (generated)
    int tempBattleTurns() const { return _tempBattleTurns; }          // PORT: -[GameData tempBattleTurns] (generated)
    void setTempBattleTurns(int v) { _tempBattleTurns = v; }      // PORT: -[GameData setTempBattleTurns:] (generated)
    int tempBattleEnemies() const { return _tempBattleEnemies; }  // PORT: -[GameData tempBattleEnemies] (generated)
    void setTempBattleEnemies(int v) { _tempBattleEnemies = v; }  // PORT: -[GameData setTempBattleEnemies:] (generated)
    std::string& microPartySelectionSource()
    {
        return _microPartySelectionSource;
    }  // PORT: -[GameData microPartySelectionSource] (generated)
    const std::string& microPartySelectionSource() const { return _microPartySelectionSource; }
    void setMicroPartySelectionSource(const std::string& v)
    {
        _microPartySelectionSource = v;
    }  // PORT: -[GameData setMicroPartySelectionSource:] (generated)
    std::string& inventorySceneSource()
    {
        return _inventorySceneSource;
    }  // PORT: -[GameData inventorySceneSource] (generated)
    const std::string& inventorySceneSource() const { return _inventorySceneSource; }
    void setInventorySceneSource(const std::string& v)
    {
        _inventorySceneSource = v;
    }                                                  // PORT: -[GameData setInventorySceneSource:] (generated)
    std::string& playerName() { return _playerName; }  // PORT: -[GameData playerName] (generated)
    const std::string& playerName() const { return _playerName; }
    void setPlayerName(const std::string& v) { _playerName = v; }  // PORT: -[GameData setPlayerName:] (generated)
    std::string& currentAvatar() { return _currentAvatar; }        // PORT: -[GameData currentAvatar] (generated)
    const std::string& currentAvatar() const { return _currentAvatar; }
    void setCurrentAvatar(const std::string& v)
    {
        _currentAvatar = v;
    }                                                  // PORT: -[GameData setCurrentAvatar:] (generated)
    std::string& currentPet() { return _currentPet; }  // PORT: -[GameData currentPet] (generated)
    const std::string& currentPet() const { return _currentPet; }
    void setCurrentPet(const std::string& v) { _currentPet = v; }  // PORT: -[GameData setCurrentPet:] (generated)
    ax::ValueMap& avatarsAndPetsInfo()
    {
        return _avatarsAndPetsInfo;
    }  // PORT: -[GameData avatarsAndPetsInfo] (generated)
    const ax::ValueMap& avatarsAndPetsInfo() const { return _avatarsAndPetsInfo; }
    void setAvatarsAndPetsInfo(const ax::ValueMap& v)
    {
        _avatarsAndPetsInfo = v;
    }                                                // PORT: -[GameData setAvatarsAndPetsInfo:] (generated)
    std::string& oldAvatar() { return _oldAvatar; }  // PORT: -[GameData oldAvatar] (generated)
    const std::string& oldAvatar() const { return _oldAvatar; }
    void setOldAvatar(const std::string& v) { _oldAvatar = v; }  // PORT: -[GameData setOldAvatar:] (generated)
    std::string& oldPet() { return _oldPet; }                    // PORT: -[GameData oldPet] (generated)
    const std::string& oldPet() const { return _oldPet; }
    void setOldPet(const std::string& v) { _oldPet = v; }  // PORT: -[GameData setOldPet:] (generated)
    std::string& tempShopType() { return _tempShopType; }  // PORT: -[GameData tempShopType] (generated)
    const std::string& tempShopType() const { return _tempShopType; }
    void setTempShopType(const std::string& v) { _tempShopType = v; }  // PORT: -[GameData setTempShopType:] (generated)
    ax::ValueMap& specialItemUsage() { return _specialItemUsage; }     // PORT: -[GameData specialItemUsage] (generated)
    const ax::ValueMap& specialItemUsage() const { return _specialItemUsage; }
    void setSpecialItemUsage(const ax::ValueMap& v)
    {
        _specialItemUsage = v;
    }  // PORT: -[GameData setSpecialItemUsage:] (generated)
    ax::ValueMap& micromonTemplates() { return _micromonTemplates; }  // PORT: -[GameData micromonTemplates] (generated)
    const ax::ValueMap& micromonTemplates() const { return _micromonTemplates; }
    void setMicromonTemplates(const ax::ValueMap& v)
    {
        _micromonTemplates = v;
    }                                                             // PORT: -[GameData setMicromonTemplates:] (generated)
    bool eggHatched() const { return _eggHatched; }               // PORT: -[GameData eggHatched] (generated)
    void setEggHatched(bool v) { _eggHatched = v; }               // PORT: -[GameData setEggHatched:] (generated)
    int glowingGrassTimer() const { return _glowingGrassTimer; }  // PORT: -[GameData glowingGrassTimer] (generated)
    void setGlowingGrassTimer(int v) { _glowingGrassTimer = v; }  // PORT: -[GameData setGlowingGrassTimer:] (generated)
    ax::ValueMap& passiveSkillsData() { return _passiveSkillsData; }  // PORT: -[GameData passiveSkillsData] (generated)
    const ax::ValueMap& passiveSkillsData() const { return _passiveSkillsData; }
    void setPassiveSkillsData(const ax::ValueMap& v)
    {
        _passiveSkillsData = v;
    }  // PORT: -[GameData setPassiveSkillsData:] (generated)
    bool willLoadSavedData() const { return _willLoadSavedData; }  // PORT: -[GameData willLoadSavedData] (generated)
    void setWillLoadSavedData(bool v)
    {
        _willLoadSavedData = v;
    }  // PORT: -[GameData setWillLoadSavedData:] (generated)
    bool saveDataWasLoaded() const { return _saveDataWasLoaded; }  // PORT: -[GameData saveDataWasLoaded] (generated)
    void setSaveDataWasLoaded(bool v)
    {
        _saveDataWasLoaded = v;
    }                                                            // PORT: -[GameData setSaveDataWasLoaded:] (generated)
    bool willStartNewGame() const { return _willStartNewGame; }  // PORT: -[GameData willStartNewGame] (generated)
    void setWillStartNewGame(bool v) { _willStartNewGame = v; }  // PORT: -[GameData setWillStartNewGame:] (generated)
    ax::ValueVector& memoryUsageLog() { return _memoryUsageLog; }  // PORT: -[GameData memoryUsageLog] (generated)
    const ax::ValueVector& memoryUsageLog() const { return _memoryUsageLog; }
    void setMemoryUsageLog(const ax::ValueVector& v)
    {
        _memoryUsageLog = v;
    }                                                         // PORT: -[GameData setMemoryUsageLog:] (generated)
    ax::ValueMap& temp_mob_data() { return _temp_mob_data; }  // PORT: -[GameData temp_mob_data] (generated)
    const ax::ValueMap& temp_mob_data() const { return _temp_mob_data; }
    void setTemp_mob_data(const ax::ValueMap& v)
    {
        _temp_mob_data = v;
    }                                                            // PORT: -[GameData setTemp_mob_data:] (generated)
    bool comingFromBattle() const { return _comingFromBattle; }  // PORT: -[GameData comingFromBattle] (generated)
    void setComingFromBattle(bool v) { _comingFromBattle = v; }  // PORT: -[GameData setComingFromBattle:] (generated)
    std::string& lastMapName() { return _lastMapName; }          // PORT: -[GameData lastMapName] (generated)
    const std::string& lastMapName() const { return _lastMapName; }
    void setLastMapName(const std::string& v) { _lastMapName = v; }  // PORT: -[GameData setLastMapName:] (generated)
    bool hideDialogBackground() const
    {
        return _hideDialogBackground;
    }  // PORT: -[GameData hideDialogBackground] (generated)
    void setHideDialogBackground(bool v)
    {
        _hideDialogBackground = v;
    }                                                        // PORT: -[GameData setHideDialogBackground:] (generated)
    bool movieMode() const { return _movieMode; }            // PORT: -[GameData movieMode] (generated)
    void setMovieMode(bool v) { _movieMode = v; }            // PORT: -[GameData setMovieMode:] (generated)
    bool comingFromShop() const { return _comingFromShop; }  // PORT: -[GameData comingFromShop] (generated)
    void setComingFromShop(bool v) { _comingFromShop = v; }  // PORT: -[GameData setComingFromShop:] (generated)
    bool minimapOpen() const { return _minimapOpen; }        // PORT: -[GameData minimapOpen] (generated)
    void setMinimapOpen(bool v) { _minimapOpen = v; }        // PORT: -[GameData setMinimapOpen:] (generated)
    bool capturedIsInParty() const { return _capturedIsInParty; }  // PORT: -[GameData capturedIsInParty] (generated)
    void setCapturedIsInParty(bool v)
    {
        _capturedIsInParty = v;
    }  // PORT: -[GameData setCapturedIsInParty:] (generated)
    int shoppingTutorialStage() const
    {
        return _shoppingTutorialStage;
    }  // PORT: -[GameData shoppingTutorialStage] (generated)
    void setShoppingTutorialStage(int v)
    {
        _shoppingTutorialStage = v;
    }  // PORT: -[GameData setShoppingTutorialStage:] (generated)
    int friendlyLastDirection() const
    {
        return _friendlyLastDirection;
    }  // PORT: -[GameData friendlyLastDirection] (generated)
    void setFriendlyLastDirection(int v)
    {
        _friendlyLastDirection = v;
    }                                                  // PORT: -[GameData setFriendlyLastDirection:] (generated)
    ax::ValueVector& debugLog() { return _debugLog; }  // PORT: -[GameData debugLog] (generated)
    const ax::ValueVector& debugLog() const { return _debugLog; }
    void setDebugLog(const ax::ValueVector& v) { _debugLog = v; }  // PORT: -[GameData setDebugLog:] (generated)
    bool VERBOSE() const { return _VERBOSE; }                      // PORT: -[GameData VERBOSE] (generated)
    void setVERBOSE(bool v) { _VERBOSE = v; }                      // PORT: -[GameData setVERBOSE:] (generated)
    IAPBuyer* currentBuyer() const { return _currentBuyer; }       // PORT: -[GameData currentBuyer] (generated)
    void setCurrentBuyer(IAPBuyer* v) { _currentBuyer = v; }       // PORT: -[GameData setCurrentBuyer:] (generated)
    bool ToOnlineArena() const { return _ToOnlineArena; }          // PORT: -[GameData ToOnlineArena] (generated)
    void setToOnlineArena(bool v) { _ToOnlineArena = v; }          // PORT: -[GameData setToOnlineArena:] (generated)
    int gameState() const { return _gameState; }                   // PORT: -[GameData gameState] (generated)
    void setGameState(int v) { _gameState = v; }                   // PORT: -[GameData setGameState:] (generated)
    bool premiumShopPushed() const { return _premiumShopPushed; }  // PORT: -[GameData premiumShopPushed] (generated)
    void setPremiumShopPushed(bool v)
    {
        _premiumShopPushed = v;
    }  // PORT: -[GameData setPremiumShopPushed:] (generated)
    bool showingInviteHandler() const
    {
        return _showingInviteHandler;
    }  // PORT: -[GameData showingInviteHandler] (generated)
    void setShowingInviteHandler(bool v)
    {
        _showingInviteHandler = v;
    }                                                         // PORT: -[GameData setShowingInviteHandler:] (generated)
    int currentLanguage() const { return _currentLanguage; }  // PORT: -[GameData currentLanguage] (generated)
    void setCurrentLanguage(int v) { _currentLanguage = v; }  // PORT: -[GameData setCurrentLanguage:] (generated)
    std::string& musicBeforeOnlineBattle()
    {
        return _musicBeforeOnlineBattle;
    }  // PORT: -[GameData musicBeforeOnlineBattle] (generated)
    const std::string& musicBeforeOnlineBattle() const { return _musicBeforeOnlineBattle; }
    void setMusicBeforeOnlineBattle(const std::string& v)
    {
        _musicBeforeOnlineBattle = v;
    }  // PORT: -[GameData setMusicBeforeOnlineBattle:] (generated)
    bool usingIPadRetina() const { return _usingIPadRetina; }      // PORT: -[GameData usingIPadRetina] (generated)
    void setUsingIPadRetina(bool v) { _usingIPadRetina = v; }      // PORT: -[GameData setUsingIPadRetina:] (generated)
    bool willFightReVaithe() const { return _willFightReVaithe; }  // PORT: -[GameData willFightReVaithe] (generated)
    void setWillFightReVaithe(bool v)
    {
        _willFightReVaithe = v;
    }                                                         // PORT: -[GameData setWillFightReVaithe:] (generated)
    bool lowQualityMode() const { return _lowQualityMode; }   // PORT: -[GameData lowQualityMode] (generated)
    void setLowQualityMode(bool v) { _lowQualityMode = v; }   // PORT: -[GameData setLowQualityMode:] (generated)
    bool fastTraveling() const { return _fastTraveling; }     // PORT: -[GameData fastTraveling] (generated)
    void setFastTraveling(bool v) { _fastTraveling = v; }     // PORT: -[GameData setFastTraveling:] (generated)
    int fastTravelIndex() const { return _fastTravelIndex; }  // PORT: -[GameData fastTravelIndex] (generated)
    void setFastTravelIndex(int v) { _fastTravelIndex = v; }  // PORT: -[GameData setFastTravelIndex:] (generated)
    bool guardianActivated() const { return _guardianActivated; }  // PORT: -[GameData guardianActivated] (generated)
    void setGuardianActivated(bool v)
    {
        _guardianActivated = v;
    }  // PORT: -[GameData setGuardianActivated:] (generated)
    bool willInvitePlayerAtOnlineArena() const
    {
        return _willInvitePlayerAtOnlineArena;
    }  // PORT: -[GameData willInvitePlayerAtOnlineArena] (generated)
    void setWillInvitePlayerAtOnlineArena(bool v)
    {
        _willInvitePlayerAtOnlineArena = v;
    }  // PORT: -[GameData setWillInvitePlayerAtOnlineArena:] (generated)
    void* /*GKPlayer*/ playerToInvite() const
    {
        return _playerToInvite;
    }  // PORT: -[GameData playerToInvite] (generated)
    void setPlayerToInvite(void* /*GKPlayer*/ v)
    {
        _playerToInvite = v;
    }                                                      // PORT: -[GameData setPlayerToInvite:] (generated)
    bool friendlyMatch() const { return _friendlyMatch; }  // PORT: -[GameData friendlyMatch] (generated)
    void setFriendlyMatch(bool v) { _friendlyMatch = v; }  // PORT: -[GameData setFriendlyMatch:] (generated)
    int hatcheryRetrieveSwitchIndex() const
    {
        return _hatcheryRetrieveSwitchIndex;
    }  // PORT: -[GameData hatcheryRetrieveSwitchIndex] (generated)
    void setHatcheryRetrieveSwitchIndex(int v)
    {
        _hatcheryRetrieveSwitchIndex = v;
    }  // PORT: -[GameData setHatcheryRetrieveSwitchIndex:] (generated)
    int knownCaptureAttempts() const
    {
        return _knownCaptureAttempts;
    }  // PORT: -[GameData knownCaptureAttempts] (generated)
    void setKnownCaptureAttempts(int v)
    {
        _knownCaptureAttempts = v;
    }  // PORT: -[GameData setKnownCaptureAttempts:] (generated)
    int levelOfMonsterToCapture() const
    {
        return _levelOfMonsterToCapture;
    }  // PORT: -[GameData levelOfMonsterToCapture] (generated)
    void setLevelOfMonsterToCapture(int v)
    {
        _levelOfMonsterToCapture = v;
    }  // PORT: -[GameData setLevelOfMonsterToCapture:] (generated)
    int growthOfMonsterToCapture() const
    {
        return _growthOfMonsterToCapture;
    }  // PORT: -[GameData growthOfMonsterToCapture] (generated)
    void setGrowthOfMonsterToCapture(int v)
    {
        _growthOfMonsterToCapture = v;
    }                                              // PORT: -[GameData setGrowthOfMonsterToCapture:] (generated)
    bool toBuyGold() const { return _toBuyGold; }  // PORT: -[GameData toBuyGold] (generated)
    void setToBuyGold(bool v) { _toBuyGold = v; }  // PORT: -[GameData setToBuyGold:] (generated)
    bool willGoToTitleScreen() const
    {
        return _willGoToTitleScreen;
    }  // PORT: -[GameData willGoToTitleScreen] (generated)
    void setWillGoToTitleScreen(bool v)
    {
        _willGoToTitleScreen = v;
    }  // PORT: -[GameData setWillGoToTitleScreen:] (generated)
    int numberOfHitEffects() const { return _numberOfHitEffects; }  // PORT: -[GameData numberOfHitEffects] (generated)
    void setNumberOfHitEffects(int v)
    {
        _numberOfHitEffects = v;
    }                                                          // PORT: -[GameData setNumberOfHitEffects:] (generated)
    bool proBarPlaySound() const { return _proBarPlaySound; }  // PORT: -[GameData proBarPlaySound] (generated)
    void setProBarPlaySound(bool v) { _proBarPlaySound = v; }  // PORT: -[GameData setProBarPlaySound:] (generated)
    bool utterCPSceneDestruction() const
    {
        return _utterCPSceneDestruction;
    }  // PORT: -[GameData utterCPSceneDestruction] (generated)
    void setUtterCPSceneDestruction(bool v)
    {
        _utterCPSceneDestruction = v;
    }  // PORT: -[GameData setUtterCPSceneDestruction:] (generated)
    bool ultraLowQualityMode() const
    {
        return _ultraLowQualityMode;
    }  // PORT: -[GameData ultraLowQualityMode] (generated)
    void setUltraLowQualityMode(bool v)
    {
        _ultraLowQualityMode = v;
    }                                                    // PORT: -[GameData setUltraLowQualityMode:] (generated)
    bool proBarDoEcho() const { return _proBarDoEcho; }  // PORT: -[GameData proBarDoEcho] (generated)
    void setProBarDoEcho(bool v) { _proBarDoEcho = v; }  // PORT: -[GameData setProBarDoEcho:] (generated)
    bool wasInSinglePlayerBattle() const
    {
        return _wasInSinglePlayerBattle;
    }  // PORT: -[GameData wasInSinglePlayerBattle] (generated)
    void setWasInSinglePlayerBattle(bool v)
    {
        _wasInSinglePlayerBattle = v;
    }                                                   // PORT: -[GameData setWasInSinglePlayerBattle:] (generated)
    int unseenNews() const { return _unseenNews; }      // PORT: -[GameData unseenNews] (generated)
    void setUnseenNews(int v) { _unseenNews = v; }      // PORT: -[GameData setUnseenNews:] (generated)
    int unseenOffers() const { return _unseenOffers; }  // PORT: -[GameData unseenOffers] (generated)
    void setUnseenOffers(int v) { _unseenOffers = v; }  // PORT: -[GameData setUnseenOffers:] (generated)
    bool loadedOnce() const { return _loadedOnce; }     // PORT: -[GameData loadedOnce] (generated)
    void setLoadedOnce(bool v) { _loadedOnce = v; }     // PORT: -[GameData setLoadedOnce:] (generated)
    bool directorAnimationRunning() const
    {
        return _directorAnimationRunning;
    }  // PORT: -[GameData directorAnimationRunning] (generated)
    void setDirectorAnimationRunning(bool v)
    {
        _directorAnimationRunning = v;
    }  // PORT: -[GameData setDirectorAnimationRunning:] (generated)
    ax::ValueMap& autoSaveInfo() { return _autoSaveInfo; }  // PORT: -[GameData autoSaveInfo] (generated)
    const ax::ValueMap& autoSaveInfo() const { return _autoSaveInfo; }
    void setAutoSaveInfo(const ax::ValueMap& v)
    {
        _autoSaveInfo = v;
    }                                                    // PORT: -[GameData setAutoSaveInfo:] (generated)
    bool needAutoSave() const { return _needAutoSave; }  // PORT: -[GameData needAutoSave] (generated)
    void setNeedAutoSave(bool v) { _needAutoSave = v; }  // PORT: -[GameData setNeedAutoSave:] (generated)
    ax::ValueMap& lastPurchasedProduct()
    {
        return _lastPurchasedProduct;
    }  // PORT: -[GameData lastPurchasedProduct] (generated)
    const ax::ValueMap& lastPurchasedProduct() const { return _lastPurchasedProduct; }
    void setLastPurchasedProduct(const ax::ValueMap& v)
    {
        _lastPurchasedProduct = v;
    }  // PORT: -[GameData setLastPurchasedProduct:] (generated)
    bool shouldShowNowSavingOnMapStart() const
    {
        return _shouldShowNowSavingOnMapStart;
    }  // PORT: -[GameData shouldShowNowSavingOnMapStart] (generated)
    void setShouldShowNowSavingOnMapStart(bool v)
    {
        _shouldShowNowSavingOnMapStart = v;
    }  // PORT: -[GameData setShouldShowNowSavingOnMapStart:] (generated)
    ax::ValueVector& iapProducts() { return _iapProducts; }  // PORT: -[GameData iapProducts] (generated)
    const ax::ValueVector& iapProducts() const { return _iapProducts; }
    void setIapProducts(const ax::ValueVector& v)
    {
        _iapProducts = v;
    }  // PORT: -[GameData setIapProducts:] (generated)
    bool requestingIAPProducts() const
    {
        return _requestingIAPProducts;
    }  // PORT: -[GameData requestingIAPProducts] (generated)
    void setRequestingIAPProducts(bool v)
    {
        _requestingIAPProducts = v;
    }  // PORT: -[GameData setRequestingIAPProducts:] (generated)
    bool waited6SecondsInTitleScreen() const
    {
        return __waited6SecondsInTitleScreen;
    }  // PORT: -[GameData waited6SecondsInTitleScreen] (generated)
    void setWaited6SecondsInTitleScreen(bool v)
    {
        __waited6SecondsInTitleScreen = v;
    }  // PORT: -[GameData setWaited6SecondsInTitleScreen:] (generated)
    ax::ValueVector& queuedSupportData()
    {
        return __queuedSupportData;
    }  // PORT: -[GameData queuedSupportData] (generated)
    const ax::ValueVector& queuedSupportData() const { return __queuedSupportData; }
    void setQueuedSupportData(const ax::ValueVector& v)
    {
        __queuedSupportData = v;
    }                                                         // PORT: -[GameData setQueuedSupportData:] (generated)
    ax::ValueVector& partyBackup() { return __partyBackup; }  // PORT: -[GameData partyBackup] (generated)
    const ax::ValueVector& partyBackup() const { return __partyBackup; }
    void setPartyBackup(const ax::ValueVector& v)
    {
        __partyBackup = v;
    }  // PORT: -[GameData setPartyBackup:] (generated)
    std::string& latestPlayerProfileData()
    {
        return __latestPlayerProfileData;
    }  // PORT: -[GameData latestPlayerProfileData] (generated)
    const std::string& latestPlayerProfileData() const { return __latestPlayerProfileData; }
    void setLatestPlayerProfileData(const std::string& v)
    {
        __latestPlayerProfileData = v;
    }  // PORT: -[GameData setLatestPlayerProfileData:] (generated)
    std::string& latestEnemyProfileData()
    {
        return __latestEnemyProfileData;
    }  // PORT: -[GameData latestEnemyProfileData] (generated)
    const std::string& latestEnemyProfileData() const { return __latestEnemyProfileData; }
    void setLatestEnemyProfileData(const std::string& v)
    {
        __latestEnemyProfileData = v;
    }  // PORT: -[GameData setLatestEnemyProfileData:] (generated)
    std::string& lockedFrontMonster()
    {
        return __lockedFrontMonster;
    }  // PORT: -[GameData lockedFrontMonster] (generated)
    const std::string& lockedFrontMonster() const { return __lockedFrontMonster; }
    void setLockedFrontMonster(const std::string& v)
    {
        __lockedFrontMonster = v;
    }  // PORT: -[GameData setLockedFrontMonster:] (generated)
    std::string& lockedBackMonster() { return __lockedBackMonster; }  // PORT: -[GameData lockedBackMonster] (generated)
    const std::string& lockedBackMonster() const { return __lockedBackMonster; }
    void setLockedBackMonster(const std::string& v)
    {
        __lockedBackMonster = v;
    }                                                            // PORT: -[GameData setLockedBackMonster:] (generated)
    static GameData* sharedData();                               // +[GameData sharedData]
    static std::string base64forData(const std::string& data0);  // +[GameData base64forData:]
    static GameData* alloc();                                    // +[GameData alloc]

protected:
    int _currentLanguage{};                                 // 0x4
    bool _guardianActivated{};                              // 0x8
    int _reviewStage{};                                     // 0xc
    float _joystickSpeed{};                                 // 0x10
    std::string _weatherName{};                             // 0x14
    ax::ValueVector _debugLog{};                            // 0x18
    ax::ValueMap _weatherData{};                            // 0x1c
    ax::ValueMap _elementsData{};                           // 0x20
    ax::ValueMap _playerData{};                             // 0x24
    ax::ValueMap _mobimon{};                                // 0x28
    ax::ValueMap _skillsData{};                             // 0x2c
    ax::ValueMap _mobsData{};                               // 0x30
    ax::ValueMap _statusEffectsData{};                      // 0x34
    ax::ValueVector _temp_lastParticipationList{};          // 0x38
    int _temp_lastExperienceReward{};                       // 0x3c
    int _temp_lastBattleDeaths{};                           // 0x40
    int _temp_lastBattleTurns{};                            // 0x44
    std::string _mapName{};                                 // 0x48
    std::string _tempQuestSource{};                         // 0x4c
    std::string _playerDirection{};                         // 0x50
    ax::Vec2 _playerPosition{};                             // 0x54
    ax::ValueMap _mapPropertyData{};                        // 0x5c
    ax::ValueMap _questData{};                              // 0x60
    ax::ValueMap _actionsData{};                            // 0x64
    ax::ValueMap _eventQuestSignalData{};                   // 0x68
    ax::ValueMap _switches{};                               // 0x6c
    ax::ValueMap _variables{};                              // 0x70
    ax::ValueMap _wheelData{};                              // 0x74
    ax::ValueMap _supportData{};                            // 0x78
    ax::ValueMap _shopsData{};                              // 0x7c
    ax::ValueMap _boxPuzzleData{};                          // 0x80
    bool _needTransferRefresh{};                            // 0x84
    bool _returningFromBattle{};                            // 0x85
    ax::ValueMap _tempGrassStatus{};                        // 0x88
    ax::ValueMap _allMapsGrassTimers{};                     // 0x8c
    int _incomingMob{};                                     // 0x90
    std::string _tempBGMBeingPlayed{};                      // 0x94
    ax::ValueMap _newsData{};                               // 0x98
    float _timeCycleRotation{};                             // 0x9c
    float _timeLayerTimer{};                                // 0xa0
    bool _timeLayerDay{};                                   // 0xa4
    bool _lastConfirmationBoxAnswer{};                      // 0xa5
    float _dayDuration{};                                   // 0xa8
    int _testValue{};                                       // 0xac
    ax::ValueVector _cachedBackPNGMobimonFiles{};           // 0xb0
    ax::ValueVector _cachedBackPLISTMobimonFiles{};         // 0xb4
    ax::ValueVector _cachedFrontPNGMobimonFiles{};          // 0xb8
    ax::ValueVector _cachedFrontPLISTMobimonFiles{};        // 0xbc
    ax::ValueMap _tempExpMap{};                             // 0xc0
    ax::ValueVector _tempEvolutionData{};                   // 0xc4
    ax::ValueMap _evolutionSceneAssets{};                   // 0xc8
    ax::ValueMap _itemsData{};                              // 0xcc
    bool _lookingForDeadMicromon{};                         // 0xd0
    ax::ValueVector _tempCapturedMicromonData{};            // 0xd4
    ax::ValueMap _evolutionData{};                          // 0xd8
    std::string _tempBattleBGM{};                           // 0xdc
    int _tempMobToFight{};                                  // 0xe0
    ax::Vec2 _extraPostion{};                               // 0xe4
    ax::ValueVector _questAnnouncementQueue{};              // 0xec
    int _inventoryCapacity{};                               // 0xf0
    std::string _partyMenuSource{};                         // 0xf4
    std::string _tempItemToUse{};                           // 0xf8
    std::string _tempShopName{};                            // 0xfc
    ax::Texture2D* _tempScreenshot{nullptr};                // 0x100
    ax::ValueMap _tempBattleInformation{};                  // 0x104
    ax::ValueMap _trainerData{};                            // 0x108
    ax::ValueMap _avatarsAndPetsInfo{};                     // 0x10c
    int _tempBattleEnemies{};                               // 0x110
    int _tempBattleTurns{};                                 // 0x114
    std::string _microPartySelectionSource{};               // 0x118
    std::string _inventorySceneSource{};                    // 0x11c
    std::string _playerName{};                              // 0x120
    std::string _currentAvatar{};                           // 0x124
    std::string _currentPet{};                              // 0x128
    std::string _oldAvatar{};                               // 0x12c
    std::string _oldPet{};                                  // 0x130
    std::string _tempShopType{};                            // 0x134
    ax::ValueMap _micromonTemplates{};                      // 0x138
    bool _eggHatched{};                                     // 0x13c
    int _glowingGrassTimer{};                               // 0x140
    ax::ValueMap _passiveSkillsData{};                      // 0x144
    ax::ValueMap _tempPartyLevelUpInfo{};                   // 0x148
    bool _willLoadSavedData{};                              // 0x14c
    bool _saveDataWasLoaded{};                              // 0x14d
    bool _willStartNewGame{};                               // 0x14e
    ax::ValueVector _memoryUsageLog{};                      // 0x150
    ax::ValueMap _temp_mob_data{};                          // 0x154
    bool _comingFromBattle{};                               // 0x158
    std::string _lastMapName{};                             // 0x15c
    bool _hideDialogBackground{};                           // 0x160
    bool _movieMode{};                                      // 0x161
    bool _comingFromShop{};                                 // 0x162
    bool _minimapOpen{};                                    // 0x163
    bool _capturedIsInParty{};                              // 0x164
    int _shoppingTutorialStage{};                           // 0x168
    int _friendlyLastDirection{};                           // 0x16c
    bool _VERBOSE{};                                        // 0x170
    bool _ToOnlineArena{};                                  // 0x171
    bool _weather{};                                        // 0x172
    IAPBuyer* _currentBuyer{nullptr};                       // 0x174
    int _gameState{};                                       // 0x178
    bool _showingInviteHandler{};                           // 0x17c
    std::string _musicBeforeOnlineBattle{};                 // 0x180
    bool _usingIPadRetina{};                                // 0x184
    bool _willFightReVaithe{};                              // 0x185
    bool _ultraLowQualityMode{};                            // 0x186
    bool _lowQualityMode{};                                 // 0x187
    bool _usingCanisterSystem{};                            // 0x188
    bool _fastTraveling{};                                  // 0x189
    int _fastTravelIndex{};                                 // 0x18c
    ax::Vector<ax::Texture2D*> _spawnAnimationTextures{};   // 0x190
    ax::Vector<ax::SpriteFrame*> _recallAnimationFrames{};  // 0x194
    ax::Vector<ax::SpriteFrame*> _hitAnimationFrames{};     // 0x198
    ax::Vector<ax::SpriteFrame*> _healAnimationFrames{};    // 0x19c
    bool _willInvitePlayerAtOnlineArena{};                  // 0x1a0
    void* /*GKPlayer*/ _playerToInvite{};                   // 0x1a4
    bool _friendlyMatch{};                                  // 0x1a8
    SystemPrompt* _prompt{nullptr};                         // 0x1ac
    int _hatcheryRetrieveSwitchIndex{};                     // 0x1b0
    int _knownCaptureAttempts{};                            // 0x1b4
    int _levelOfMonsterToCapture{};                         // 0x1b8
    int _growthOfMonsterToCapture{};                        // 0x1bc
    bool _toBuyGold{};                                      // 0x1c0
    bool _willGoToTitleScreen{};                            // 0x1c1
    bool _initialLoadComplete{};                            // 0x1c2
    int _numberOfHitEffects{};                              // 0x1c4
    bool _proBarPlaySound{};                                // 0x1c8
    bool _proBarDoEcho{};                                   // 0x1c9
    ax::ValueVector _latestSchedulerCalls{};                // 0x1cc
    ax::ValueMap _stuckInfo{};                              // 0x1d0
    bool _greenTransferAnimation{};                         // 0x1d4
    bool _wasInSinglePlayerBattle{};                        // 0x1d5
    std::string _lockedFrontMonster{};                      // 0x1d8
    std::string _lockedBackMonster{};                       // 0x1dc
    bool _premiumShopPushed{};                              // 0x1e0
    bool _utterCPSceneDestruction{};                        // 0x1e1
    bool _transitioningMaps{};                              // 0x1e2
    int _unseenNews{};                                      // 0x1e4
    int _unseenOffers{};                                    // 0x1e8
    bool _loadedOnce{};                                     // 0x1ec
    void* /*CPDownload*/ _promoDownload{};                  // 0x1f0
    void* /*CPDownload*/ _supportDownload{};                // 0x1f4
    bool _directorAnimationRunning{};                       // 0x1f8
    ax::ValueMap _autoSaveInfo{};                           // 0x1fc
    bool _needAutoSave{};                                   // 0x200
    WebRequest* _playerProfileRequest{nullptr};             // 0x204
    WebRequest* _enemyProfileRequest{nullptr};              // 0x208
    std::string _latestPlayerProfileData{};                 // 0x20c
    std::string _latestEnemyProfileData{};                  // 0x210
    ax::ValueVector _partyBackup{};                         // 0x214
    ax::ValueVector _leaguesTable{};                        // 0x218
    ax::ValueMap _lastPurchasedProduct{};                   // 0x21c
    bool _requestedSupport{};                               // 0x220
    WebRequest* _supportRequest{nullptr};                   // 0x224
    ax::ValueVector _queuedSupportData{};                   // 0x228
    bool _waited6SecondsInTitleScreen{};                    // 0x22c
    bool _shouldShowNowSavingOnMapStart{};                  // 0x22d
    ax::ValueVector _iapProducts{};                         // 0x230
    bool _requestingIAPProducts{};                          // 0x234
    bool __waited6SecondsInTitleScreen{};                   // 0x235
    ax::ValueMap _specialItemUsage{};                       // 0x238
    ax::ValueVector __queuedSupportData{};                  // 0x23c
    ax::ValueVector __partyBackup{};                        // 0x240
    std::string __latestPlayerProfileData{};                // 0x244
    std::string __latestEnemyProfileData{};                 // 0x248
    std::string __lockedFrontMonster{};                     // 0x24c
    std::string __lockedBackMonster{};                      // 0x250
};
}  // namespace mm
