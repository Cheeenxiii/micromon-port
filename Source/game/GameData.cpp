#include "game/GameData.h"

using namespace ax;

namespace mm
{
// PORT: -[GameData party:forMultiplayerWithLevel:]  @ 0x000bfe94
ax::ValueVector GameData::partyForMultiplayerWithLevel(const ax::ValueVector& party0, int level1)
{
    TODO_PORT(); return {};
}

// PORT: -[GameData appBecameActive]  @ 0x000c0080
void GameData::appBecameActive()
{
    TODO_PORT();
}

// PORT: -[GameData downloadPromoData]  @ 0x000c00a4
void GameData::downloadPromoData()
{
    TODO_PORT();
}

// PORT: -[GameData loadIAPProducts]  @ 0x000c0198
void GameData::loadIAPProducts()
{
    TODO_PORT();
}

// PORT: -[GameData downloadSupportData]  @ 0x000c0328
void GameData::downloadSupportData()
{
    TODO_PORT();
}

// PORT: -[GameData cpDownloadFailed:withError:]  @ 0x000c041c
void GameData::cpDownloadFailedWithError(ax::Object* failed0, ax::Object* error1)
{
    TODO_PORT();
}

// PORT: -[GameData cpDownloadFinished:]  @ 0x000c0420
void GameData::cpDownloadFinished(ax::Object* finished0)
{
    TODO_PORT();
}

// PORT: -[GameData machineName]  @ 0x000c0a8c
std::string GameData::machineName()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData randomWildCategory]  @ 0x000c0ae8
std::string GameData::randomWildCategory()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData randomWildCategoryForSafari]  @ 0x000c0b48
std::string GameData::randomWildCategoryForSafari()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData starsForMicromon:]  @ 0x000c0bb0
int GameData::starsForMicromon(ax::Object* micromon0)
{
    TODO_PORT(); return {};
}

// PORT: -[GameData starsForCategory:]  @ 0x000c0c10
int GameData::starsForCategory(const std::string& category0)
{
    TODO_PORT(); return {};
}

// PORT: -[GameData request:finishedWithData:]  @ 0x000c0cf0
void GameData::requestFinishedWithData(ax::Object* request0, const ax::ValueMap& data1)
{
    TODO_PORT();
}

// PORT: -[GameData request:failedWithError:]  @ 0x000c12b8
void GameData::requestFailedWithError(ax::Object* request0, ax::Object* error1)
{
    TODO_PORT();
}

// PORT: -[GameData requestPlayerProfileData:]  @ 0x000c15c0
void GameData::requestPlayerProfileData(const ax::ValueMap& data0)
{
    TODO_PORT();
}

// PORT: -[GameData requestEnemyProfileData:]  @ 0x000c16a0
void GameData::requestEnemyProfileData(const ax::ValueMap& data0)
{
    TODO_PORT();
}

// PORT: -[GameData createPartyBackup]  @ 0x000c1788
void GameData::createPartyBackup()
{
    TODO_PORT();
}

// PORT: -[GameData restorePartyBackup]  @ 0x000c1808
void GameData::restorePartyBackup()
{
    TODO_PORT();
}

// PORT: -[GameData leagueWithName:andScore:andLevel:andGraphic:]  @ 0x000c189c
std::string GameData::leagueWithNameAndScoreAndLevelAndGraphic(const std::string& name0, int score1, int level2, ax::Object* graphic3)
{
    TODO_PORT(); return {};
}

// PORT: -[GameData leagueForScore:]  @ 0x000c1958
ax::Object* GameData::leagueForScore(int score0)
{
    TODO_PORT(); return nullptr;
}

// PORT: -[GameData init]  @ 0x000c1a5c
bool GameData::init()
{
    // TODO_PORT: only the data-file loading and starting location are
    // translated; the ~300 lines of state initialisation still need porting.
    _playerDirection = "Down";
    _mapName         = "minisite_research";
    setPlayerPosition(Vec2(22, 4));
    setExtraPostion(Vec2(-16, 0));
    _mapPropertyData    = unencryptFile("MapPropertyData_SYSTEM");
    _actionsData        = unencryptFile("EventActionsData_SYSTEM");
    _shopsData          = unencryptFile("ShopsData_SYSTEM");
    _wheelData          = unencryptFile("MicroWheelSettings_SYSTEM");
    _supportData        = unencryptFile("SupportData_SYSTEM");
    _mobimon            = unencryptFile("Mobimon_SYSTEM");
    _skillsData         = unencryptFile("SkillsData_SYSTEM");
    _elementsData       = unencryptFile("ElementsData_SYSTEM");
    _avatarsAndPetsInfo = unencryptFile("AvatarsAndPets_SYSTEM");
    _playerData         = unencryptFile("PlayerData_SYSTEM");
    _switches           = unencryptFile("Switches_SYSTEM");
    _weatherData        = FileUtils::getInstance()->getValueMapFromFile("WeatherData.plist");
    _evolutionData      = FileUtils::getInstance()->getValueMapFromFile("EvolutionData.plist");
    _boxPuzzleData      = FileUtils::getInstance()->getValueMapFromFile("BoxPuzzleData.plist");
    _mobsData           = FileUtils::getInstance()->getValueMapFromFile("MobsData.plist");
    _statusEffectsData  = FileUtils::getInstance()->getValueMapFromFile("StatusEffectsData.plist");
    _dayDuration        = 600.0f;
    _joystickSpeed      = 0.15f;
    _tempQuestSource    = "MENU";
    return !_mapPropertyData.empty() && !_playerData.empty();
}

// PORT: -[GameData getSpawnAnimationTextures]  @ 0x000c300c
std::string GameData::getSpawnAnimationTextures()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData getRecallAnimationFrames]  @ 0x000c301c
ax::ValueVector GameData::getRecallAnimationFrames()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData getHitAnimationFrames]  @ 0x000c302c
ax::ValueVector GameData::getHitAnimationFrames()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData getHealAnimationFrames]  @ 0x000c303c
ax::ValueVector GameData::getHealAnimationFrames()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData updateMicromonStats:]  @ 0x000c304c
void GameData::updateMicromonStats(const ax::ValueMap& stats0)
{
    TODO_PORT();
}

// PORT: -[GameData createPartyStats]  @ 0x000c3214
void GameData::createPartyStats()
{
    TODO_PORT();
}

// PORT: -[GameData resetAllData]  @ 0x000c33b4
void GameData::resetAllData()
{
    // TODO_PORT: only the location part is translated.
    setMapName("minisite_research");
    setPlayerPosition(Vec2(22, 4));
    setExtraPostion(Vec2(-16, 0));
    setPlayerDirection("Up");
}

// PORT: -[GameData dummyFile]  @ 0x000c3948
void GameData::dummyFile()
{
    TODO_PORT();
}

// PORT: -[GameData saveGame]  @ 0x000c39e4
void GameData::saveGame()
{
    TODO_PORT();
}

// PORT: -[GameData performAutoSave]  @ 0x000c3e24
void GameData::performAutoSave()
{
    TODO_PORT();
}

// PORT: -[GameData createAutoSaveData]  @ 0x000c4284
void GameData::createAutoSaveData()
{
    TODO_PORT();
}

// PORT: -[GameData prepareSprites]  @ 0x000c4348
bool GameData::prepareSprites()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData deleteGame]  @ 0x000c4428
void GameData::deleteGame()
{
    TODO_PORT();
}

// PORT: -[GameData loadGame]  @ 0x000c4480
void GameData::loadGame()
{
    TODO_PORT();
}

// PORT: -[GameData checkForSupport]  @ 0x000c54a4
void GameData::checkForSupport()
{
    TODO_PORT();
}

// PORT: -[GameData productForProductID:]  @ 0x000c55f4
std::string GameData::productForProductID(const std::string& id0)
{
    TODO_PORT(); return {};
}

// PORT: -[GameData reverseString:]  @ 0x000c5708
std::string GameData::reverseString(const std::string& string0)
{
    TODO_PORT(); return {};
}

// PORT: -[GameData showPromptWithText:andDarkScreen:]  @ 0x000c5784
void GameData::showPromptWithTextAndDarkScreen(const std::string& text0, bool screen1)
{
    TODO_PORT();
}

// PORT: -[GameData hasPrompt]  @ 0x000c5838
bool GameData::hasPrompt()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData removePrompt]  @ 0x000c5850
void GameData::removePrompt()
{
    TODO_PORT();
}

// PORT: -[GameData isNormalText:]  @ 0x000c58a8
bool GameData::isNormalText(const std::string& text0)
{
    TODO_PORT(); return {};
}

// PORT: -[GameData log:]  @ 0x000c5914
void GameData::log(ax::Object* log0)
{
    TODO_PORT();
}

// PORT: -[GameData printLog]  @ 0x000c59a0
void GameData::printLog()
{
    TODO_PORT();
}

// PORT: -[GameData printCurrentLog]  @ 0x000c59d0
void GameData::printCurrentLog()
{
    TODO_PORT();
}

// PORT: -[GameData savedGameExists]  @ 0x000c5a14
bool GameData::savedGameExists()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData dataFilePath]  @ 0x000c5a68
std::string GameData::dataFilePath()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData healMicromon:]  @ 0x000c5c10
void GameData::healMicromon(ax::Object* micromon0)
{
    TODO_PORT();
}

// PORT: -[GameData setupInitialPartyStats]  @ 0x000c5d44
void GameData::setupInitialPartyStats()
{
    TODO_PORT();
}

// PORT: -[GameData setupMobsStats]  @ 0x000c5d48
void GameData::setupMobsStats()
{
    TODO_PORT();
}

// PORT: -[GameData useItem:onMicromon:]  @ 0x000c6128
void GameData::useItemOnMicromon(const ax::ValueVector& item0, ax::Object* micromon1)
{
    TODO_PORT();
}

// PORT: -[GameData totalItems]  @ 0x000c65f8
int GameData::totalItems()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData amountForCategory:]  @ 0x000c662c
int GameData::amountForCategory(int category0)
{
    TODO_PORT(); return {};
}

// PORT: -[GameData captureMicromonWithData:]  @ 0x000c67dc
void GameData::captureMicromonWithData(const ax::ValueMap& data0)
{
    TODO_PORT();
}

// PORT: -[GameData deepMicromonDataCopyFromOriginal:]  @ 0x000c6800
ax::ValueMap GameData::deepMicromonDataCopyFromOriginal(const ax::ValueMap& original0)
{
    TODO_PORT(); return {};
}

// PORT: -[GameData hasItem:]  @ 0x000c682c
bool GameData::hasItem(const ax::ValueVector& item0)
{
    TODO_PORT(); return {};
}

// PORT: -[GameData updateEggHatchingCounters]  @ 0x000c687c
void GameData::updateEggHatchingCounters()
{
    TODO_PORT();
}

// PORT: -[GameData setNewGlowingGrassTimer]  @ 0x000c6c04
void GameData::setNewGlowingGrassTimer()
{
    TODO_PORT();
}

// PORT: -[GameData getItemEffectsForItem:]  @ 0x000c6c18
ax::ValueVector GameData::getItemEffectsForItem(const ax::ValueVector& item0)
{
    TODO_PORT(); return {};
}

// PORT: -[GameData canItemBeUsedOnMicromon:itemName:]  @ 0x000c6d90
bool GameData::canItemBeUsedOnMicromonItemName(ax::Object* micromon0, const std::string& name1)
{
    TODO_PORT(); return {};
}

// PORT: -[GameData removeAllStatusEffectsFromParty]  @ 0x000c703c
void GameData::removeAllStatusEffectsFromParty()
{
    TODO_PORT();
}

// PORT: -[GameData removeParticipationListsFromParty]  @ 0x000c712c
void GameData::removeParticipationListsFromParty()
{
    TODO_PORT();
}

// PORT: -[GameData increaseStatsForMicromon:times:]  @ 0x000c722c
ax::ValueMap GameData::increaseStatsForMicromonTimes(const ax::ValueMap& micromon0, int times1)
{
    TODO_PORT(); return {};
}

// PORT: -[GameData loadGraphicContext]  @ 0x000c74f4
bool GameData::loadGraphicContext()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData increaseStatForLevelUpNamed:onMicromon:withGrowthRate:]  @ 0x000c7744
float GameData::increaseStatForLevelUpNamedOnMicromonWithGrowthRate(ax::Object* named0, ax::Object* micromon1, float rate2)
{
    TODO_PORT(); return {};
}

// PORT: -[GameData refreshMusicVolume]  @ 0x000c7880
void GameData::refreshMusicVolume()
{
    TODO_PORT();
}

// PORT: -[GameData refreshSoundVolume]  @ 0x000c7918
void GameData::refreshSoundVolume()
{
    TODO_PORT();
}

// PORT: -[GameData priceForEggOfMicromon:]  @ 0x000c79b0
int GameData::priceForEggOfMicromon(ax::Object* micromon0)
{
    TODO_PORT(); return {};
}

// PORT: -[GameData getSavedData]  @ 0x000c7b40
ax::ValueMap GameData::getSavedData()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData usageForMicromon:]  @ 0x000c7cb4
int GameData::usageForMicromon(ax::Object* micromon0)
{
    TODO_PORT(); return {};
}

// PORT: -[GameData micromonUsed:]  @ 0x000c7e20
void GameData::micromonUsed(ax::Object* used0)
{
    TODO_PORT();
}

// PORT: -[GameData updateFavoriteMicromon]  @ 0x000c8074
void GameData::updateFavoriteMicromon()
{
    TODO_PORT();
}

// PORT: -[GameData analyzeParty:]  @ 0x000c81f4
void GameData::analyzeParty(const ax::ValueVector& party0)
{
    TODO_PORT();
}

// PORT: -[GameData generateDataForMicromon:withLevel:andGrowthRate:]  @ 0x000c83f4
ax::ValueMap GameData::generateDataForMicromonWithLevelAndGrowthRate(const ax::ValueMap& micromon0, int level1, int rate2)
{
    TODO_PORT(); return {};
}

// PORT: -[GameData generateDataForMicromon:withLevel:andGrowthRate:withLimitedSkillset:]  @ 0x000c8418
ax::ValueMap GameData::generateDataForMicromonWithLevelAndGrowthRateWithLimitedSkillset(const ax::ValueMap& micromon0, int level1, int rate2, bool skillset3)
{
    TODO_PORT(); return {};
}

// PORT: -[GameData calculateMobDataWithMicromon:withLevel:andGrowthRate:]  @ 0x000c8f5c
void GameData::calculateMobDataWithMicromonWithLevelAndGrowthRate(const ax::ValueMap& micromon0, int level1, float rate2)
{
    TODO_PORT();
}

// PORT: -[GameData completedQuests]  @ 0x000c8fa0
int GameData::completedQuests()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData totalQuests]  @ 0x000c90f4
int GameData::totalQuests()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData hasVehicle]  @ 0x000c90f8
bool GameData::hasVehicle()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData usingVehicle]  @ 0x000c9138
bool GameData::usingVehicle()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData development_rebuildItems]  @ 0x000c9178
void GameData::development_rebuildItems()
{
    TODO_PORT();
}

// PORT: -[GameData checkVehicle]  @ 0x000c91f8
bool GameData::checkVehicle()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData development_rebuildQuests]  @ 0x000c923c
void GameData::development_rebuildQuests()
{
    TODO_PORT();
}

// PORT: -[GameData development_rebuildSwitches]  @ 0x000c92bc
void GameData::development_rebuildSwitches()
{
    TODO_PORT();
}

// PORT: -[GameData development_rebuildPlayerData]  @ 0x000c933c
void GameData::development_rebuildPlayerData()
{
    TODO_PORT();
}

// PORT: -[GameData development_rebuildQuestSignals]  @ 0x000c941c
void GameData::development_rebuildQuestSignals()
{
    TODO_PORT();
}

// PORT: -[GameData iphone5]  @ 0x000c949c
bool GameData::iphone5()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData ipad]  @ 0x000c9538
bool GameData::ipad()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData ipadRetina]  @ 0x000c95d4
bool GameData::ipadRetina()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData superMemoryFlush]  @ 0x000c95d8
void GameData::superMemoryFlush()
{
    TODO_PORT();
}

// PORT: -[GameData normalChips]  @ 0x000c95dc
int GameData::normalChips()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData superChips]  @ 0x000c9630
int GameData::superChips()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData masterChips]  @ 0x000c9684
int GameData::masterChips()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData consumeNormalChip]  @ 0x000c96d8
void GameData::consumeNormalChip()
{
    TODO_PORT();
}

// PORT: -[GameData consumeSuperChip]  @ 0x000c975c
void GameData::consumeSuperChip()
{
    TODO_PORT();
}

// PORT: -[GameData consumeMasterChip]  @ 0x000c97e0
void GameData::consumeMasterChip()
{
    TODO_PORT();
}

// PORT: -[GameData normalChipPrice]  @ 0x000c9864
int GameData::normalChipPrice()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData superChipPrice]  @ 0x000c98b8
int GameData::superChipPrice()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData masterChipPrice]  @ 0x000c990c
int GameData::masterChipPrice()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData gold]  @ 0x000c9910
int GameData::gold()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData diamonds]  @ 0x000c9944
int GameData::diamonds()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData setGold:]  @ 0x000c9978
void GameData::setGold(int gold0)
{
    TODO_PORT();
}

// PORT: -[GameData setDiamonds:]  @ 0x000c99b0
void GameData::setDiamonds(int diamonds0)
{
    TODO_PORT();
}

// PORT: -[GameData addGold:]  @ 0x000c99e8
void GameData::addGold(int gold0)
{
    TODO_PORT();
}

// PORT: -[GameData addDiamonds:]  @ 0x000c9a20
void GameData::addDiamonds(int diamonds0)
{
    TODO_PORT();
}

// PORT: -[GameData silverEggs]  @ 0x000c9a58
int GameData::silverEggs()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData goldenEggs]  @ 0x000c9aac
int GameData::goldenEggs()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData setSilverEggs:]  @ 0x000c9b00
void GameData::setSilverEggs(int eggs0)
{
    TODO_PORT();
}

// PORT: -[GameData setGoldenEggs:]  @ 0x000c9b70
void GameData::setGoldenEggs(int eggs0)
{
    TODO_PORT();
}

// PORT: -[GameData silverEggPrice]  @ 0x000c9be0
int GameData::silverEggPrice()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData goldenEggPrice]  @ 0x000c9c34
int GameData::goldenEggPrice()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData clearPartyStatusEffects]  @ 0x000c9c88
void GameData::clearPartyStatusEffects()
{
    TODO_PORT();
}

// PORT: -[GameData allMicromonNamesExcluding:]  @ 0x000c9d80
ax::Object* GameData::allMicromonNamesExcluding(ax::Object* excluding0)
{
    TODO_PORT(); return nullptr;
}

// PORT: -[GameData allMicromonNamesExcluding:ofCategory:]  @ 0x000c9ed4
ax::Object* GameData::allMicromonNamesExcludingOfCategory(ax::Object* excluding0, const std::string& category1)
{
    TODO_PORT(); return nullptr;
}

// PORT: -[GameData allMicromonNamesExcluding:ofQuality:]  @ 0x000ca078
ax::Object* GameData::allMicromonNamesExcludingOfQuality(ax::Object* excluding0, int quality1)
{
    TODO_PORT(); return nullptr;
}

// PORT: -[GameData highestQualityIndexPossessed]  @ 0x000ca1f0
int GameData::highestQualityIndexPossessed()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData monstersWithQualityFrom:to:within:]  @ 0x000ca410
ax::Object* GameData::monstersWithQualityFromToWithin(int from0, int to1, ax::Object* within2)
{
    TODO_PORT(); return nullptr;
}

// PORT: -[GameData extract:randomElementsFrom:]  @ 0x000ca548
ax::Object* GameData::extractRandomElementsFrom(int extract0, ax::Object* from1)
{
    TODO_PORT(); return nullptr;
}

// PORT: -[GameData extractWithRepeats:randomElementsFrom:]  @ 0x000ca628
ax::Object* GameData::extractWithRepeatsRandomElementsFrom(int repeats0, ax::Object* from1)
{
    TODO_PORT(); return nullptr;
}

// PORT: -[GameData addCompletedQuest:]  @ 0x000ca6b4
void GameData::addCompletedQuest(int quest0)
{
    TODO_PORT();
}

// PORT: -[GameData addIncompleteQuest:]  @ 0x000ca7a8
void GameData::addIncompleteQuest(int quest0)
{
    TODO_PORT();
}

// PORT: -[GameData getOrderedCompletedQuests]  @ 0x000ca848
ax::ValueVector GameData::getOrderedCompletedQuests()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData getOrderedIncompleteQuests]  @ 0x000ca870
ax::ValueVector GameData::getOrderedIncompleteQuests()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData boolForSwitch:]  @ 0x000ca898
bool GameData::boolForSwitch(const std::string& switch0)
{
    return at(_switches, switch0).asString() == "YES";
}

// PORT: -[GameData absoluteRelease:desired:]  @ 0x000ca8dc
void GameData::absoluteReleaseDesired(ax::Object* release0, int desired1)
{
    TODO_PORT();
}

// PORT: -[GameData generateMicromonOrderList]  @ 0x000ca924
void GameData::generateMicromonOrderList()
{
    TODO_PORT();
}

// PORT: -[GameData preEvolutionForMicromon:fromList:]  @ 0x000cad5c
ax::Object* GameData::preEvolutionForMicromonFromList(ax::Object* micromon0, const ax::ValueVector& list1)
{
    TODO_PORT(); return nullptr;
}

// PORT: -[GameData evolutionForMicromon:fromList:]  @ 0x000caed8
ax::Object* GameData::evolutionForMicromonFromList(ax::Object* micromon0, const ax::ValueVector& list1)
{
    TODO_PORT(); return nullptr;
}

// PORT: -[GameData allMicromonWithElement:fromList:]  @ 0x000caf58
std::string GameData::allMicromonWithElementFromList(const std::string& element0, const ax::ValueVector& list1)
{
    TODO_PORT(); return {};
}

// PORT: -[GameData randomMicromonWithQuality:]  @ 0x000cb0b0
ax::Object* GameData::randomMicromonWithQuality(int quality0)
{
    TODO_PORT(); return nullptr;
}

// PORT: -[GameData chosenMobIndexFromMobsInfo:]  @ 0x000cb0b4
int GameData::chosenMobIndexFromMobsInfo(const ax::ValueMap& info0)
{
    TODO_PORT(); return {};
}

// PORT: -[GameData apparitionRateForMicromon:]  @ 0x000cb340
int GameData::apparitionRateForMicromon(ax::Object* micromon0)
{
    TODO_PORT(); return {};
}

// PORT: -[GameData receiveItemsFromPurchaseWithData:]  @ 0x000cb504
void GameData::receiveItemsFromPurchaseWithData(const ax::ValueMap& data0)
{
    TODO_PORT();
}

// PORT: -[GameData lootItems]  @ 0x000cb9e0
ax::ValueVector GameData::lootItems()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData averageLevelOfThreeStrongestMicromon]  @ 0x000cbb40
int GameData::averageLevelOfThreeStrongestMicromon()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData indexOfHighestLevelMicromonFromArray:]  @ 0x000cbe78
int GameData::indexOfHighestLevelMicromonFromArray(const ax::ValueVector& array0)
{
    TODO_PORT(); return {};
}

// PORT: -[GameData wheelGrowthForMicromonNamed:]  @ 0x000cbf28
int GameData::wheelGrowthForMicromonNamed(ax::Object* named0)
{
    TODO_PORT(); return {};
}

// PORT: -[GameData indexOfHighestGrowthMicromonFromArray:]  @ 0x000cc298
int GameData::indexOfHighestGrowthMicromonFromArray(const ax::ValueVector& array0)
{
    TODO_PORT(); return {};
}

// PORT: -[GameData add:numbersWithValue:into:]  @ 0x000cc348
void GameData::addNumbersWithValueInto(int add0, int value1, ax::Object* into2)
{
    TODO_PORT();
}

// PORT: -[GameData removeOneString:fromArray:]  @ 0x000cc3a0
void GameData::removeOneStringFromArray(const std::string& string0, const ax::ValueVector& array1)
{
    TODO_PORT();
}

// PORT: -[GameData connectedToInternet]  @ 0x000cc478
bool GameData::connectedToInternet()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData categoryForMicromon:]  @ 0x000cc500
std::string GameData::categoryForMicromon(const std::string& micromon0)
{
    TODO_PORT(); return {};
}

// PORT: -[GameData qualityForMicromon:]  @ 0x000cc548
int GameData::qualityForMicromon(ax::Object* micromon0)
{
    TODO_PORT(); return {};
}

// PORT: -[GameData validateSkillTrees]  @ 0x000cc6bc
void GameData::validateSkillTrees()
{
    TODO_PORT();
}

// PORT: -[GameData validateSkillTreeConsistency]  @ 0x000ccadc
void GameData::validateSkillTreeConsistency()
{
    TODO_PORT();
}

// PORT: -[GameData validateATBPortraits]  @ 0x000ccf70
void GameData::validateATBPortraits()
{
    TODO_PORT();
}

// PORT: -[GameData validateMicromonStats]  @ 0x000cd15c
void GameData::validateMicromonStats()
{
    TODO_PORT();
}

// PORT: -[GameData validateTrainerData]  @ 0x000cd3d0
void GameData::validateTrainerData()
{
    TODO_PORT();
}

// PORT: -[GameData validateExamineEvents]  @ 0x000cd824
void GameData::validateExamineEvents()
{
    TODO_PORT();
}

// PORT: -[GameData partyForTrainerNamed:]  @ 0x000cdb3c
ax::Object* GameData::partyForTrainerNamed(ax::Object* named0)
{
    TODO_PORT(); return nullptr;
}

// PORT: -[GameData frontPositionForMonster:]  @ 0x000cdd64
ax::Vec2 GameData::frontPositionForMonster(const ax::ValueVector& monster0)
{
    TODO_PORT(); return {};
}

// PORT: -[GameData skillsOfCategory:inArray:]  @ 0x000cde20
std::string GameData::skillsOfCategoryInArray(const std::string& category0, const ax::ValueVector& array1)
{
    TODO_PORT(); return {};
}

// PORT: -[GameData skillsOfCategories:inArray:]  @ 0x000cdf70
ax::Object* GameData::skillsOfCategoriesInArray(ax::Object* categories0, const ax::ValueVector& array1)
{
    TODO_PORT(); return nullptr;
}

// PORT: -[GameData isSkill:ofCategory:]  @ 0x000ce0a4
bool GameData::isSkillOfCategory(const ax::ValueVector& skill0, const std::string& category1)
{
    TODO_PORT(); return {};
}

// PORT: -[GameData isSkill:ofACategoryIn:]  @ 0x000ce110
bool GameData::isSkillOfACategoryIn(const ax::ValueVector& skill0, const std::string& in1)
{
    TODO_PORT(); return {};
}

// PORT: -[GameData monster:hasSkillInSkillTree:]  @ 0x000ce160
bool GameData::monsterHasSkillInSkillTree(const ax::ValueVector& monster0, ax::Object* tree1)
{
    TODO_PORT(); return {};
}

// PORT: -[GameData randomGrowthRateForWildMicromon]  @ 0x000ce164
int GameData::randomGrowthRateForWildMicromon()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData showNowSaving]  @ 0x000ce264
void GameData::showNowSaving()
{
    TODO_PORT();
}

// PORT: -[GameData killNode:]  @ 0x000ce55c
void GameData::killNode(ax::Object* node0)
{
    TODO_PORT();
}

// PORT: -[GameData setPaddingForLabel:to:]  @ 0x000ce570
void GameData::setPaddingForLabelTo(const std::string& label0, float to1)
{
    TODO_PORT();
}

// PORT: -[GameData checkLanguage]  @ 0x000ce690
void GameData::checkLanguage()
{
    TODO_PORT();
}

// PORT: -[GameData createEncryptionPassword]  @ 0x000ce708
void GameData::createEncryptionPassword()
{
    TODO_PORT();
}

// PORT: -[GameData getEncryptionPassword]  @ 0x000ce83c
ax::Object* GameData::getEncryptionPassword()
{
    TODO_PORT(); return nullptr;
}

// PORT: -[GameData reportMemoryUsage]  @ 0x000ceb20
void GameData::reportMemoryUsage()
{
    TODO_PORT();
}

// PORT: -[GameData getMemoryUsage]  @ 0x000cebdc
int GameData::getMemoryUsage()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData shouldUseAnotherFormatForLowQualityMapFile:]  @ 0x000cec0c
bool GameData::shouldUseAnotherFormatForLowQualityMapFile(const std::string& file0)
{
    TODO_PORT(); return {};
}

// PORT: -[GameData setMenu:toEnabledValue:]  @ 0x000ceda0
void GameData::setMenuToEnabledValue(ax::Object* menu0, bool value1)
{
    TODO_PORT();
}

// PORT: -[GameData canVibrate]  @ 0x000cee6c
bool GameData::canVibrate()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData averagePartyLevel]  @ 0x000ceeac
int GameData::averagePartyLevel()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData defeatedTrainer:]  @ 0x000ceffc
void GameData::defeatedTrainer(ax::Object* trainer0)
{
    TODO_PORT();
}

// PORT: -[GameData updateTrainerTimers]  @ 0x000cf134
void GameData::updateTrainerTimers()
{
    TODO_PORT();
}

// PORT: -[GameData timesDefeatedTrainer:]  @ 0x000cf384
int GameData::timesDefeatedTrainer(ax::Object* trainer0)
{
    TODO_PORT(); return {};
}

// PORT: -[GameData encodeString:times:]  @ 0x000cf42c
std::string GameData::encodeStringTimes(const std::string& string0, int times1)
{
    TODO_PORT(); return {};
}

// PORT: -[GameData decodeString:times:]  @ 0x000cf4c0
std::string GameData::decodeStringTimes(const std::string& string0, int times1)
{
    TODO_PORT(); return {};
}

// PORT: -[GameData untaintPlayerData:withTaintingLevel:]  @ 0x000cf53c
void GameData::untaintPlayerDataWithTaintingLevel(const ax::ValueMap& data0, int level1)
{
    TODO_PORT();
}

// PORT: -[GameData taintPlayerData:withTaintingLevel:]  @ 0x000cf630
void GameData::taintPlayerDataWithTaintingLevel(const ax::ValueMap& data0, int level1)
{
    TODO_PORT();
}

// PORT: -[GameData diamondPriceForMicromon:]  @ 0x000cf8e0
int GameData::diamondPriceForMicromon(ax::Object* micromon0)
{
    TODO_PORT(); return {};
}

// PORT: -[GameData corrections]  @ 0x000cf9e4
int GameData::corrections()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData addCorrection]  @ 0x000cfa24
void GameData::addCorrection()
{
    TODO_PORT();
}

// PORT: -[GameData requestReview]  @ 0x000cfa88
void GameData::requestReview()
{
    TODO_PORT();
}

// PORT: -[GameData alertView:clickedButtonAtIndex:]  @ 0x000cfb28
void GameData::alertViewClickedButtonAtIndex(ax::Object* view0, int index1)
{
    TODO_PORT();
}

// PORT: -[GameData alertViewCancel:]  @ 0x000cfca8
void GameData::alertViewCancel(ax::Object* cancel0)
{
    TODO_PORT();
}

// PORT: -[GameData healAnimation]  @ 0x000cfcac
std::string GameData::healAnimation()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData useColorForItem:]  @ 0x000cfe1c
ax::Color3B GameData::useColorForItem(const ax::ValueVector& item0)
{
    TODO_PORT(); return {};
}

// PORT: -[GameData loadGameSounds]  @ 0x000cff14
bool GameData::loadGameSounds()
{
    TODO_PORT(); return {};
}

// PORT: -[GameData unencryptFile:]  @ 0x000c6d44
// The original decoded an NSKeyedArchiver file from the bundle; ipa2apk.py has
// already turned it into a plain XML plist with the same contents.
ax::ValueMap GameData::unencryptFile(const std::string& file0)
{
    auto m = FileUtils::getInstance()->getValueMapFromFile(file0 + ".plist");
    if (m.empty())
        AXLOGE("GameData: cannot load {}.plist", file0);
    return m;
}

// PORT: +[GameData sharedData]
GameData* GameData::sharedData()
{
    static GameData* instance = [] {
        auto* g = new GameData();
        g->init();
        return g;  // lives for the whole run, like the ObjC singleton
    }();
    return instance;
}

// PORT: +[GameData base64forData:]  @ 0x000ce9d8
ax::ValueMap GameData::base64forData(const ax::ValueMap& data0)
{
    TODO_PORT(); return {};
}

// PORT: +[GameData alloc]  @ 0x000d00fc
ax::Object* GameData::alloc()
{
    TODO_PORT(); return nullptr;
}

}  // namespace mm
