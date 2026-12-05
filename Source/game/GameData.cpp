#include "game/GameData.h"

#include "core/Audio.h"
#include "game/Game.h"
#include "game/Guardian.h"
#include "game/MicroBoards.h"
#include "game/OnlineBattleManager.h"
#include "game/SystemPrompt.h"
#include "game/Treasure.h"
#include "game/WebRequest.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <unistd.h>
#if !defined(_WIN32)
#    include <sys/utsname.h>
#endif

using namespace ax;

namespace mm
{
namespace
{
// ---- NSNumber / NSString value helpers (messaging nil returns 0 / NO / "") ----
bool isContainer(const Value& v)
{
    auto t = v.getType();
    return t == Value::Type::MAP || t == Value::Type::VECTOR || t == Value::Type::INT_KEY_MAP;
}
bool isNumber(const Value& v)
{
    switch (v.getType())
    {
    case Value::Type::INT_I32:
    case Value::Type::INT_UI32:
    case Value::Type::INT_I64:
    case Value::Type::INT_UI64:
    case Value::Type::FLOAT:
    case Value::Type::DOUBLE:
    case Value::Type::BOOLEAN:
        return true;
    default:
        return false;
    }
}
// [x intValue]
int iv(const Value& v)
{
    return (isContainer(v) || v.isNull()) ? 0 : v.asInt();
}
// [x floatValue]
float fv(const Value& v)
{
    return (isContainer(v) || v.isNull()) ? 0.0f : v.asFloat();
}
// an NSString (or "" for nil)
std::string sv(const Value& v)
{
    return (isContainer(v) || v.isNull()) ? std::string() : v.asString();
}
// [x boolValue] with NSString semantics (YES if it starts with Y/y/T/t or 1-9).
bool bv(const Value& v)
{
    if (v.getType() == Value::Type::STRING)
    {
        const std::string s = v.asString();
        size_t i            = 0;
        while (i < s.size() && (std::isspace((unsigned char)s[i]) || s[i] == '+' || s[i] == '-' || s[i] == '0'))
            ++i;
        if (i >= s.size())
            return false;
        char c = s[i];
        return c == 'Y' || c == 'y' || c == 'T' || c == 't' || (c >= '1' && c <= '9');
    }
    if (isNumber(v))
        return v.asDouble() != 0.0;
    return false;
}
// [a isEqual:b] for plist values (NSNumber compares by value).
bool valueEquals(const Value& a, const Value& b)
{
    if (isNumber(a) && isNumber(b))
        return a.asDouble() == b.asDouble();
    if (a.getType() == Value::Type::STRING && b.getType() == Value::Type::STRING)
        return a.asString() == b.asString();
    return a == b;
}
// [array containsObject:x]
bool containsValue(const ValueVector& v, const Value& x)
{
    for (const auto& e : v)
        if (valueEquals(e, x))
            return true;
    return false;
}
bool containsString(const ValueVector& v, const std::string& s)
{
    return containsValue(v, Value(s));
}
// [array removeObject:x] (removes every equal object)
void removeValue(ValueVector& v, const Value& x)
{
    v.erase(std::remove_if(v.begin(), v.end(), [&](const Value& e) { return valueEquals(e, x); }), v.end());
}
// [[dict allKeys] containsObject:k]
bool hasKey(const ValueMap& m, const std::string& k)
{
    return m.find(k) != m.end();
}
// Mutable access to a nested dictionary/array; nullptr when missing (nil).
ValueMap* pmap(ValueMap& m, const std::string& k)
{
    auto it = m.find(k);
    return (it != m.end() && it->second.getType() == Value::Type::MAP) ? &it->second.asValueMap() : nullptr;
}
ValueVector* pvec(ValueMap& m, const std::string& k)
{
    auto it = m.find(k);
    return (it != m.end() && it->second.getType() == Value::Type::VECTOR) ? &it->second.asValueVector() : nullptr;
}
ValueMap* pmap(Value& v)
{
    return v.getType() == Value::Type::MAP ? &v.asValueMap() : nullptr;
}
// Mutable access that creates the container when missing.
ValueVector& vref(ValueMap& m, const std::string& k)
{
    Value& v = m[k];
    if (v.getType() != Value::Type::VECTOR)
        v = Value(ValueVector());
    return v.asValueVector();
}
const ValueMap& statsOf(const ValueMap& micromon)
{
    return asMap(at(micromon, "Stats"));
}
ValueVector stringsToValues(const std::vector<std::string>& v)
{
    ValueVector out;
    for (const auto& s : v)
        out.push_back(Value(s));
    return out;
}
// localizedCaseInsensitiveCompare: sort
void sortCaseInsensitive(ValueVector& v)
{
    std::stable_sort(v.begin(), v.end(),
                     [](const Value& a, const Value& b) { return lowercase(sv(a)) < lowercase(sv(b)); });
}

// ---- Files ---------------------------------------------------------------------
// NSSearchPathForDirectoriesInDomains(NSDocumentDirectory...)[0] + component
std::string documentsPath(const std::string& component)
{
    return FileUtils::getInstance()->getWritablePath() + component;
}
// Makes a value tree writable by FileUtils' plist writer: it only emits 32-bit
// signed integers and silently drops other integer types and null values,
// which would leave a <key> without a value. ObjC collections can't hold nil,
// so dropping nulls keeps the data identical to the original.
void makePlistSafe(Value& v);
void makePlistSafe(ValueMap& m)
{
    for (auto it = m.begin(); it != m.end();)
    {
        if (it->second.isNull())
            it = m.erase(it);
        else
        {
            makePlistSafe(it->second);
            ++it;
        }
    }
}
void makePlistSafe(ValueVector& vec)
{
    vec.erase(std::remove_if(vec.begin(), vec.end(), [](const Value& e) { return e.isNull(); }), vec.end());
    for (auto& e : vec)
        makePlistSafe(e);
}
void makePlistSafe(Value& v)
{
    switch (v.getType())
    {
    case Value::Type::INT_UI32:
    case Value::Type::INT_I64:
    case Value::Type::INT_UI64:
    {
        double d = v.asDouble();
        v        = (d >= INT32_MIN && d <= INT32_MAX) ? Value((int)v.asInt64()) : Value(d);
        break;
    }
    case Value::Type::MAP:
        makePlistSafe(v.asValueMap());
        break;
    case Value::Type::VECTOR:
        makePlistSafe(v.asValueVector());
        break;
    default:
        break;
    }
}

// Writes a dictionary as a plist next to the target, then renames it over the
// target, so a kill during the write can never leave a half-written save.
bool writeMapAtomically(ValueMap m, const std::string& path)
{
    makePlistSafe(m);
    auto* fu               = FileUtils::getInstance();
    const std::string temp = path + ".tmp";
    if (!fu->writeValueMapToFile(m, temp))
    {
        AXLOGE("GameData: cannot write {}", temp);
        return false;
    }
    if (!fu->renameFile(temp, path))
    {
        AXLOGE("GameData: cannot rename {} to {}", temp, path);
        return false;
    }
    return true;
}
bool writeVectorAtomically(ValueVector v, const std::string& path)
{
    makePlistSafe(v);
    auto* fu               = FileUtils::getInstance();
    const std::string temp = path + ".tmp";
    return fu->writeValueVectorToFile(v, temp) && fu->renameFile(temp, path);
}

// Treasure::getGoldPieces/getDiamondPieces return the 10 float pieces of the
// obfuscated balance (an NSArray of NSNumber in the original). Accept whatever
// type the Treasure port settles on.
ValueVector piecesToValues(const ValueVector& v)
{
    return v;
}
template <class T>
ValueVector piecesToValues(const std::vector<T>& v)
{
    ValueVector out;
    for (const auto& f : v)
        out.push_back(Value((float)f));
    return out;
}

// Sum of the decoded "gg"/"dd" pieces, truncated like the original float->int.
int sumOfDecodedPieces(GameData* gd, const ValueVector& pieces, int taintingLevel)
{
    if (pieces.empty())
        return 0;
    float sum = 0.0f;
    for (const auto& p : pieces)
        sum += Value(gd->decodeStringTimes(sv(p), taintingLevel)).asFloat();
    return (int)sum;
}

GameData* s_sharedData = nullptr;

const char* const kWildCategoryOptions[]   = {"A", "B", "C", "D", "E", "F"};
const char* const kSafariCategoryOptions[] = {"A", "B", "C", "D", "E", "F", "G"};
const char* const kSupportCodeAlphabet     = "ABCDEFGHJKMNPQRSTUVWXYZ23456789";

std::string randomSupportCode()
{
    std::string code;
    const size_t n = std::strlen(kSupportCodeAlphabet);
    for (int i = 8; i != 0; --i)
        code += kSupportCodeAlphabet[randomUniform((uint32_t)n)];
    return code;
}

// The save dictionary is written as an XML plist with the original's keys. The
// original wrapped it in NSKeyedArchiver + base64 under a "CORE" key; that
// wrapping is iOS-only and dropped here.
bool writeSaveDictionary(const ValueMap& save, const std::string& path)
{
    return writeMapAtomically(save, path);
}
}  // namespace

// PORT: -[GameData party:forMultiplayerWithLevel:]  @ 0x000bfe94
ax::ValueVector GameData::partyForMultiplayerWithLevel(const ax::ValueVector& party0, int level1)
{
    ValueVector result;
    for (const auto& entry : party0)
    {
        const ValueMap& micromon = asMap(entry);
        int growth               = iv(at(statsOf(micromon), "GROWTH"));
        std::string name         = sv(at(micromon, "Name"));
        ValueVector skills       = asList(at(micromon, "Skills"));
        if (growth > 9)
            growth = 10;
        ValueMap data  = GameData::sharedData()->generateDataForMicromonWithLevelAndGrowthRate(name, level1, growth);
        data["Skills"] = Value(skills);
        healMicromon(data);
        result.push_back(Value(std::move(data)));
    }
    return result;
}

// PORT: -[GameData appBecameActive]  @ 0x000c0080
void GameData::appBecameActive()
{
    if (!_loadedOnce)
        return;
    downloadPromoData();
}

// PORT: -[GameData downloadPromoData]  @ 0x000c00a4
// Online (CPDownload of the cross-promotion news plist): not implemented
// (see docs/design-principles.md). No download is ever started, so cpDownloadFinished never runs.
void GameData::downloadPromoData() {}

// PORT: -[GameData loadIAPProducts]  @ 0x000c0198
// IAP product list request (MicromonIAPHelper): online, not implemented.
// connectedToInternet always answers NO in the port, like an offline device.
void GameData::loadIAPProducts()
{
    if (GameData::sharedData()->connectedToInternet())
    {
        _requestingIAPProducts = true;
        // [[MicromonIAPHelper sharedInstance] requestProductsWithCompletionHandler:...]: online, not ported.
    }
}

// PORT: -[GameData downloadSupportData]  @ 0x000c0328
// Online (CPDownload of Support.plist): not implemented.
void GameData::downloadSupportData() {}

// PORT: -[GameData cpDownloadFailed:withError:]  @ 0x000c041c
void GameData::cpDownloadFailedWithError(ax::Object* failed0, ax::Object* error1) {}

// PORT: -[GameData cpDownloadFinished:]  @ 0x000c0420
// Delegate of the promo/support CPDownloads, which are never started in the port
// (online features are not implemented), so there is nothing to handle.
void GameData::cpDownloadFinished(ax::Object* finished0) {}

// PORT: -[GameData machineName]  @ 0x000c0a8c
std::string GameData::machineName()
{
#if !defined(_WIN32)
    struct utsname u;
    if (uname(&u) == 0)
        return u.machine;
#endif
    return std::string();
}

// PORT: -[GameData randomWildCategory]  @ 0x000c0ae8
std::string GameData::randomWildCategory()
{
    int roll = (int)randomUniform(1000) + 1;
    int i;
    if (roll < 501)
        i = 0;
    else if (roll < 781)
        i = 1;
    else if (roll < 939)
        i = 2;
    else if (roll < 989)
        i = 3;
    else if (roll < 999)
        i = 4;
    else
        i = roll < 1001 ? 5 : 0;
    return kWildCategoryOptions[i];
}

// PORT: -[GameData randomWildCategoryForSafari]  @ 0x000c0b48
std::string GameData::randomWildCategoryForSafari()
{
    int roll = (int)randomUniform(1000) + 1;
    int i;
    if (roll < 411)
        i = 0;
    else if (roll < 691)
        i = 1;
    else if (roll < 848)
        i = 2;
    else if (roll < 948)
        i = 3;
    else if (roll < 998)
        i = 4;
    else if (roll < 1000)
        i = 5;
    else
        i = roll < 1001 ? 6 : 0;
    return kSafariCategoryOptions[i];
}

// PORT: -[GameData starsForMicromon:]  @ 0x000c0bb0
int GameData::starsForMicromon(const std::string& micromon0)
{
    return starsForCategory(uppercase(sv(at(asMap(at(_mobimon, micromon0)), "Category"))));
}

// PORT: -[GameData starsForCategory:]  @ 0x000c0c10
int GameData::starsForCategory(const std::string& category0)
{
    if (category0 == "A")
        return 1;
    if (category0 == "B")
        return 2;
    if (category0 == "C")
        return 3;
    if (category0 == "D")
        return 4;
    if (category0 == "E")
        return 5;
    if (category0 == "F")
        return 6;
    return category0 == "G" ? 7 : 1;
}

// PORT: -[GameData request:finishedWithData:]  @ 0x000c0cf0
void GameData::requestFinishedWithData(WebRequest* request, const std::string& data)
{
    if (request == _playerProfileRequest)
    {
        setLatestPlayerProfileData(data);
        AX_SAFE_RELEASE_NULL(_playerProfileRequest);
        if (data.size() > 3)
        {
            auto* manager = OnlineBattleManager::sharedManager();
            manager->setMyBattlePoints(MicroBoards::parseProfileForScore(data));
            manager->setMyVictories(MicroBoards::parseProfileForVictories(data));
            manager->setMyBattles(MicroBoards::parseProfileForVictories(data) +
                                  MicroBoards::parseProfileForDefeats(data));
        }
    }
    else if (request == _enemyProfileRequest)
    {
        setLatestEnemyProfileData(data);
        AX_SAFE_RELEASE_NULL(_enemyProfileRequest);
        if (data.size() > 3)
        {
            auto* manager = OnlineBattleManager::sharedManager();
            manager->setEnemyBattlePoints(MicroBoards::parseProfileForScore(data));
            manager->setEnemyVictories(MicroBoards::parseProfileForVictories(data));
            manager->setEnemyBattles(MicroBoards::parseProfileForVictories(data) +
                                     MicroBoards::parseProfileForDefeats(data));
        }
    }
    else if (request == _supportRequest)
    {
        // (TFLog "SUPPORT DATA DOWNLOADED." dropped)
        queuedSupportData().clear();
        // The answer to a support code: "ok", then five lines per gift (diamonds, gold, repositions, heals,
        // seconds) up to an empty line.
        const bool ascii = std::all_of(data.begin(), data.end(), [](unsigned char c) { return c < 0x80; });
        if (data.size() > 6 && ascii && _playerData.count("SupportCode") && _playerData.count("UsedSupportIDs"))
        {
            std::vector<std::string> lines = split(data, "\n");
            if (lowercase(lines[0]) == "ok")
            {
                lines.erase(lines.begin());
                ValueVector gifts;
                if (lines.size() > 3)
                {
                    // The original reads past the end (an exception) when the last gift has fewer than five
                    // lines; the port stops there.
                    for (size_t i = 0; i + 4 < lines.size() && !lines[i].empty(); i += 5)
                    {
                        ValueMap gift;
                        gift["Diamonds"]   = lines[i];
                        gift["Gold"]       = lines[i + 1];
                        gift["Reposition"] = lines[i + 2];
                        gift["Heal"]       = lines[i + 3];
                        gift["Seconds"]    = lines[i + 4];
                        gifts.push_back(Value(gift));
                    }
                }
                auto& queued = queuedSupportData();
                queued.insert(queued.end(), gifts.begin(), gifts.end());
            }
        }
        // (TFLog "SUPPORT DATA: %@" dropped)
        AX_SAFE_RELEASE_NULL(_supportRequest);
    }
}

// PORT: -[GameData request:failedWithError:]  @ 0x000c12b8
void GameData::requestFailedWithError(WebRequest* request, offline::Error* error)
{
    const ValueMap& info = request->userData();
    if (!info.count("Target") || !info.count("PlayerID"))
        return;
    const std::string target   = info.at("Target").asString();
    const std::string playerID = info.at("PlayerID").asString();
    const bool failedOnce      = info.count("FailedOnce") > 0;
    if (target == "Player")
    {
        _playerProfileRequest->cancel();
        AX_SAFE_RELEASE_NULL(_playerProfileRequest);
    }
    else if (target == "Enemy")
    {
        _enemyProfileRequest->cancel();
        AX_SAFE_RELEASE_NULL(_enemyProfileRequest);
    }
    // A profile request is tried a second time before giving up.
    if (failedOnce)
        return;
    WebRequest* retry;
    if (target == "Player")
        retry = _playerProfileRequest = MicroBoards::getProfileForPlayerWithDelegate(playerID, this);
    else if (target == "Enemy")
        retry = _enemyProfileRequest = MicroBoards::getProfileForPlayerWithDelegate(playerID, this);
    else
        return;
    retry->retain();
    retry->userData()["Target"]     = target;
    retry->userData()["PlayerID"]   = playerID;
    retry->userData()["FailedOnce"] = "YES";
}

// PORT: -[GameData requestPlayerProfileData:]  @ 0x000c15c0
void GameData::requestPlayerProfileData(const std::string& playerID)
{
    if (_playerProfileRequest)
    {
        _playerProfileRequest->cancel();
        AX_SAFE_RELEASE_NULL(_playerProfileRequest);
    }
    // The original tags the request with Target and PlayerID here, before it exists, so the tags go to nil
    // and a failed player profile request is never retried.
    _playerProfileRequest = MicroBoards::getProfileForPlayerWithDelegate(playerID, this);
    _playerProfileRequest->retain();
}

// PORT: -[GameData requestEnemyProfileData:]  @ 0x000c16a0
void GameData::requestEnemyProfileData(const std::string& playerID)
{
    if (_enemyProfileRequest)
    {
        _enemyProfileRequest->cancel();
        AX_SAFE_RELEASE_NULL(_enemyProfileRequest);
    }
    // The original writes the tags into the player profile request, not the new enemy one.
    if (_playerProfileRequest)
    {
        _playerProfileRequest->userData()["Target"]   = "Enemy";
        _playerProfileRequest->userData()["PlayerID"] = playerID;
    }
    _enemyProfileRequest = MicroBoards::getProfileForPlayerWithDelegate(playerID, this);
    _enemyProfileRequest->retain();
}

// PORT: -[GameData createPartyBackup]  @ 0x000c1788
void GameData::createPartyBackup()
{
    setPartyBackup(asList(at(_playerData, "PlayerMobimon")));  // deep copy
}

// PORT: -[GameData restorePartyBackup]  @ 0x000c1808
// A nil backup is an empty vector here (an empty party backup restores to the
// same empty party, so the two are equivalent).
void GameData::restorePartyBackup()
{
    if (partyBackup().empty())
        return;
    _playerData["PlayerMobimon"] = Value(partyBackup());
}

// PORT: -[GameData leagueWithName:andScore:andLevel:andGraphic:]  @ 0x000c189c
ax::ValueMap GameData::leagueWithNameAndScoreAndLevelAndGraphic(const std::string& name0,
                                                                int score1,
                                                                int level2,
                                                                const std::string& graphic3)
{
    ValueMap league;
    league["Name"]    = Value(name0);
    league["Score"]   = Value(score1);
    league["Level"]   = Value(level2);
    league["Graphic"] = Value(graphic3);
    return league;
}

// PORT: -[GameData leagueForScore:]  @ 0x000c1958
// Returns the last league whose Score is <= score (the first one by default).
ax::ValueMap GameData::leagueForScore(int score0)
{
    ValueMap result = asMap(at(_leaguesTable, 0));
    for (const auto& l : _leaguesTable)
    {
        if (score0 < iv(at(asMap(l), "Score")))
            break;
        result = asMap(l);
    }
    return result;
}

// PORT: -[GameData init]  @ 0x000c1a5c
bool GameData::init()
{
    auto* fu               = FileUtils::getInstance();
    _requestedSupport      = false;
    _requestingIAPProducts = false;
    setIapProducts(ValueVector());
    setWaited6SecondsInTitleScreen(false);
    setQueuedSupportData(ValueVector());
    setLastPurchasedProduct(ValueMap());
    setPartyBackup(ValueVector());
    setShouldShowNowSavingOnMapStart(false);
    setLatestPlayerProfileData("");
    setLatestEnemyProfileData("");
    setWillInvitePlayerAtOnlineArena(false);
    setLoadedOnce(false);
    setPlayerToInvite(nullptr);
    setStuckInfo(ValueMap());
    setNumberOfHitEffects(1);
    setUnseenNews(0);
    setUnseenOffers(0);
    setGuardianActivated(true);
    setWillGoToTitleScreen(false);
    setProBarDoEcho(false);
    setDirectorAnimationRunning(true);
    setTransitioningMaps(false);
    _reviewStage = 0;
    setLockedBackMonster("");
    setLockedFrontMonster("");
    setUsingCanisterSystem(false);
    setInitialLoadComplete(false);
    setUsingIPadRetina(ipadRetina());
    setCurrentLanguage(0);
    setFriendlyMatch(false);
    setMusicBeforeOnlineBattle("");
    setShowingInviteHandler(false);
    setWillFightReVaithe(false);
    setToOnlineArena(false);
    setUsingIPadRetina(false);
    setVERBOSE(true);
    setCurrentBuyer(nullptr);
    setWasInSinglePlayerBattle(false);
    setLatestSchedulerCalls(ValueVector());
    setFastTraveling(false);
    setFastTravelIndex(0);
    setGameState(0);
    setLowQualityMode(false);
    setUltraLowQualityMode(false);
    setMemoryUsageLog(ValueVector());
    setUtterCPSceneDestruction(false);
    setHatcheryRetrieveSwitchIndex(0);
    setAutoSaveInfo(ValueMap());
    setNeedAutoSave(false);

    _leaguesTable.clear();
    _leaguesTable.push_back(Value(leagueWithNameAndScoreAndLevelAndGraphic("Bronze", 0, 15, "LBronze.png")));
    _leaguesTable.push_back(Value(leagueWithNameAndScoreAndLevelAndGraphic("Silver", 1500, 30, "LSilver.png")));
    _leaguesTable.push_back(Value(leagueWithNameAndScoreAndLevelAndGraphic("Gold", 3000, 45, "LGold.png")));
    _leaguesTable.push_back(Value(leagueWithNameAndScoreAndLevelAndGraphic("Platinum", 4500, 60, "LPlatinum.png")));
    _leaguesTable.push_back(Value(leagueWithNameAndScoreAndLevelAndGraphic("Diamond", 6000, 75, "LDiamond.png")));
    _leaguesTable.push_back(Value(leagueWithNameAndScoreAndLevelAndGraphic("Master", 7500, 90, "LMaster.png")));

    _tempBattleInformation.clear();
    _tempBattleInformation["BGM"]             = Value("BattleBGM_Grass.mp3");
    _tempBattleInformation["Background"]      = Value("BattleBackground_Aera.png");
    _tempBattleInformation["TerrainElement"]  = Value("Normal");
    _tempBattleInformation["BattleType"]      = Value(0);
    _tempBattleInformation["WildBattleMobID"] = Value(0);
    _tempBattleInformation["TrainerName"]     = Value("Freddy");
    _tempBattleInformation["Shiny"]           = Value("NO");
    _tempBattleInformation["Sleeping"]        = Value("NO");
    _tempBattleInformation["Bumped"]          = Value("NO");
    _tempBattleEnemies                        = 2;
    setWeather(true);
    _tempBattleTurns = 0;
    _tempPartyLevelUpInfo.clear();
    _shoppingTutorialStage = 0;
    _capturedIsInParty     = false;
    _comingFromShop        = false;
    _comingFromBattle      = false;
    _willLoadSavedData     = false;
    _saveDataWasLoaded     = false;
    _willStartNewGame      = false;
    _minimapOpen           = false;
    setGreenTransferAnimation(false);
    setProBarPlaySound(false);
    setKnownCaptureAttempts(0);
    setLevelOfMonsterToCapture(0);
    setGrowthOfMonsterToCapture(0);
    setToBuyGold(false);
    _playerName                = "Boy";
    _currentAvatar             = "Boy";
    _currentPet                = "Girl";
    _oldAvatar                 = _currentAvatar;
    _oldPet                    = _currentPet;
    _microPartySelectionSource = "";
    _inventorySceneSource      = "";
    _eggHatched                = false;
    _micromonTemplates         = fu->getValueMapFromFile("MicromonTemplates.plist");
    _specialItemUsage.clear();
    _specialItemUsage["doubleexp"]      = Value(0);
    _specialItemUsage["luckyamulet"]    = Value(0);
    _specialItemUsage["elementnull"]    = Value(0);
    _specialItemUsage["backgroundnull"] = Value(0);
    _specialItemUsage["hastestone"]     = Value(0);
    _tempScreenshot                     = nullptr;
    _tempShopName                       = "ERROR";
    _partyMenuSource                    = "INVENTORY";
    _tempItemToUse                      = "ERROR";
    _inventoryCapacity                  = 50;
    _tempBattleBGM                      = "";
    _tempMobToFight                     = 0;
    _lookingForDeadMicromon             = false;
    _questAnnouncementQueue.clear();
    _tempCapturedMicromonData.clear();
    _tempExpMap.clear();
    _tempEvolutionData.clear();
    _evolutionSceneAssets.clear();
    _evolutionSceneAssets["Background"] = Value("");
    _evolutionSceneAssets["Island"]     = Value("");
    _cachedBackPNGMobimonFiles.clear();
    _cachedBackPLISTMobimonFiles.clear();
    _cachedFrontPNGMobimonFiles.clear();
    _cachedFrontPLISTMobimonFiles.clear();
    _testValue          = 0;
    _dayDuration        = 600.0f;
    _tempBGMBeingPlayed = "";
    _joystickSpeed      = 0.15f;
    _weatherData        = fu->getValueMapFromFile("WeatherData.plist");
    _tempQuestSource    = "MENU";
    _playerDirection    = "Down";
    setPlayerPosition(Vec2(22.0f, 4.0f));
    setExtraPostion(Vec2(-16.0f, 0.0f));
    _mapPropertyData     = unencryptFile("MapPropertyData_SYSTEM");
    _actionsData         = unencryptFile("EventActionsData_SYSTEM");
    _evolutionData       = fu->getValueMapFromFile("EvolutionData.plist");
    _shopsData           = unencryptFile("ShopsData_SYSTEM");
    _wheelData           = unencryptFile("MicroWheelSettings_SYSTEM");
    _supportData         = unencryptFile("SupportData_SYSTEM");
    _boxPuzzleData       = fu->getValueMapFromFile("BoxPuzzleData.plist");
    _needTransferRefresh = false;
    _mobimon             = unencryptFile("Mobimon_SYSTEM");
    _skillsData          = unencryptFile("SkillsData_SYSTEM");
    _elementsData        = unencryptFile("ElementsData_SYSTEM");
    _mobsData            = fu->getValueMapFromFile("MobsData.plist");
    _statusEffectsData   = fu->getValueMapFromFile("StatusEffectsData.plist");
    _allMapsGrassTimers.clear();
    _temp_lastParticipationList.clear();
    _temp_lastExperienceReward = 0;
    _temp_lastBattleTurns      = 0;
    _temp_lastBattleDeaths     = 0;
    setPremiumShopPushed(false);
    _returningFromBattle = false;
    _tempGrassStatus.clear();
    _newsData                  = fu->getValueMapFromFile("News.plist");
    _incomingMob               = 0;
    _timeLayerDay              = true;
    _timeLayerTimer            = 0.0f;
    _timeCycleRotation         = 0.0f;
    _lastConfirmationBoxAnswer = false;
    _trainerData               = fu->getValueMapFromFile("TrainerData.plist");
    _avatarsAndPetsInfo        = unencryptFile("AvatarsAndPets_SYSTEM");
    _tempShopType              = "";
    _glowingGrassTimer         = 0;
    setNewGlowingGrassTimer();
    _passiveSkillsData    = unencryptFile("PassiveSkillsData_SYSTEM");
    _movieMode            = false;
    _switches             = unencryptFile("Switches_SYSTEM");
    _variables            = fu->getValueMapFromFile("Variables.plist");
    _questData            = unencryptFile("QuestData2_SYSTEM");
    _eventQuestSignalData = fu->getValueMapFromFile("EventQuestSignalData.plist");
    _playerData           = unencryptFile("PlayerData_SYSTEM");
    untaintPlayerDataWithTaintingLevel(_playerData, iv(at(_playerData, "TaintingLevel")));
    _itemsData   = unencryptFile("Items_SYSTEM");
    _mapName     = "minisite_research";
    _weatherName = "Snow";
    setupInitialPartyStats();
    resetAllData();
    setLastMapName("");
    setHideDialogBackground(false);
    _spawnAnimationTextures.clear();
    _recallAnimationFrames.clear();
    _hitAnimationFrames.clear();
    _healAnimationFrames.clear();
    return true;
}

// PORT: -[GameData getSpawnAnimationTextures]  @ 0x000c300c
ax::Vector<ax::Texture2D*>& GameData::getSpawnAnimationTextures()
{
    return _spawnAnimationTextures;
}

// PORT: -[GameData getRecallAnimationFrames]  @ 0x000c301c
ax::Vector<ax::SpriteFrame*>& GameData::getRecallAnimationFrames()
{
    return _recallAnimationFrames;
}

// PORT: -[GameData getHitAnimationFrames]  @ 0x000c302c
ax::Vector<ax::SpriteFrame*>& GameData::getHitAnimationFrames()
{
    return _hitAnimationFrames;
}

// PORT: -[GameData getHealAnimationFrames]  @ 0x000c303c
ax::Vector<ax::SpriteFrame*>& GameData::getHealAnimationFrames()
{
    return _healAnimationFrames;
}

// PORT: -[GameData updateMicromonStats:]  @ 0x000c304c
void GameData::updateMicromonStats(ax::ValueMap& stats0)
{
    std::string name = sv(at(stats0, "Name"));
    int level        = iv(at(statsOf(stats0), "LEVEL"));
    int growth       = iv(at(statsOf(stats0), "GROWTH"));
    ValueMap data    = generateDataForMicromonWithLevelAndGrowthRate(name, level, growth);
    int maxhp        = iv(at(statsOf(data), "MAXHP"));
    int atk          = iv(at(statsOf(data), "ATK"));
    int def          = iv(at(statsOf(data), "DEF"));
    if (auto* stats = pmap(stats0, "Stats"))
    {
        (*stats)["MAXHP"] = Value(maxhp);
        (*stats)["ATK"]   = Value(atk);
        (*stats)["DEF"]   = Value(def);
    }
}

// PORT: -[GameData createPartyStats]  @ 0x000c3214
void GameData::createPartyStats()
{
    ValueVector party;
    const ValueVector current = asList(at(_playerData, "PlayerMobimon"));
    for (size_t i = 0; i < current.size(); ++i)
    {
        const ValueMap& micromon = asMap(current[i]);
        ValueMap data            = generateDataForMicromonWithLevelAndGrowthRate(
            sv(at(micromon, "Name")), iv(at(statsOf(micromon), "LEVEL")), iv(at(statsOf(micromon), "GROWTH")));
        if (!at(micromon, "Skills").isNull())
            data["Skills"] = at(micromon, "Skills");
        party.push_back(Value(std::move(data)));
    }
    _playerData["PlayerMobimon"] = Value(std::move(party));
}

// PORT: -[GameData resetAllData]  @ 0x000c33b4
void GameData::resetAllData()
{
    auto* fu = FileUtils::getInstance();
    setSwitches(unencryptFile("Switches_SYSTEM"));
    setVariables(fu->getValueMapFromFile("Variables.plist"));
    setQuestData(unencryptFile("QuestData2_SYSTEM"));
    setEventQuestSignalData(fu->getValueMapFromFile("EventQuestSignalData.plist"));
    setPlayerData(unencryptFile("PlayerData_SYSTEM"));
    untaintPlayerDataWithTaintingLevel(playerData(), iv(at(_playerData, "TaintingLevel")));
    // Quirk kept: init loads Items_SYSTEM but a reset loads the plain Items.plist.
    setItemsData(fu->getValueMapFromFile("Items.plist"));
    setMapName("minisite_research");
    setPlayerPosition(Vec2(22.0f, 4.0f));
    setExtraPostion(Vec2(-16.0f, 0.0f));
    setPlayerDirection("Up");
    setLastMapName("");
    _minimapOpen = false;
    createPartyStats();
    setTempBGMBeingPlayed("");
    int taintingLevel = iv(at(_playerData, "TaintingLevel"));
    int goldValue     = sumOfDecodedPieces(this, asList(at(_playerData, "gg")), taintingLevel);
    int diamondValue  = sumOfDecodedPieces(this, asList(at(_playerData, "dd")), taintingLevel);
    Treasure::sharedTreasure()->startWithGold(goldValue);
    Treasure::sharedTreasure()->startWithDiamonds(diamondValue);
    Guardian::sharedGuardian()->setGold(gold());
    Guardian::sharedGuardian()->setDiamonds(diamonds());
    setTransitioningMaps(false);
}

// PORT: -[GameData dummyFile]  @ 0x000c3948
void GameData::dummyFile()
{
    ValueMap m;
    m["INFO"] = Value("HELLO");
    writeMapAtomically(m, documentsPath("DUMMY"));
}

// PORT: -[GameData saveGame]  @ 0x000c39e4
// The original archived the dictionary with NSKeyedArchiver (+ base64) into
// Documents/DATA. The port writes the same dictionary (same keys and structure)
// as a plist at getWritablePath()/DATA, through a temp file + rename.
void GameData::saveGame()
{
    Guardian::sharedGuardian()->update();
    GameData::sharedData()->restorePartyBackup();
    GameData::sharedData()->setPartyBackup(ValueVector());
    uint32_t roll = randomUniform(5);
    ValueMap save;
    save["SWITCHES"]              = Value(_switches);
    save["VARIABLES"]             = Value(_variables);
    save["QUESTDATA"]             = Value(_questData);
    save["QUESTSIGNALDATA"]       = Value(_eventQuestSignalData);
    save["MAPNAME"]               = Value(_mapName);
    save["PlayerX"]               = Value(_playerPosition.x);
    save["PlayerY"]               = Value(_playerPosition.y);
    int taintingLevel             = (int)roll + 1;
    playerData()["TaintingLevel"] = Value(taintingLevel);
    ValueMap savedPlayerData      = _playerData;  // mutableDeepCopy
    taintPlayerDataWithTaintingLevel(savedPlayerData, taintingLevel);
    save["PLAYERDATA"]      = Value(std::move(savedPlayerData));
    save["ITEMSDATA"]       = Value(_itemsData);
    save["PLAYERDIRECTION"] = Value(_playerDirection);
    if (getEncryptionPassword().empty())
    {
        AXLOGE("GameData: INCONSISTENCY: INVALID PROTECTION PASSWORD.");
        std::exit(1);
    }
    writeSaveDictionary(save, dataFilePath());
}

// PORT: -[GameData performAutoSave]  @ 0x000c3e24
void GameData::performAutoSave()
{
    if (_autoSaveInfo.size() < 3)
        return;
    Guardian::sharedGuardian()->update();
    uint32_t roll = randomUniform(5);
    ValueMap save;
    save["SWITCHES"]              = Value(_switches);
    save["VARIABLES"]             = Value(_variables);
    save["QUESTDATA"]             = Value(_questData);
    save["QUESTSIGNALDATA"]       = Value(_eventQuestSignalData);
    save["MAPNAME"]               = Value(sv(at(_autoSaveInfo, "Map")));
    save["PlayerX"]               = Value(fv(at(_autoSaveInfo, "PlayerX")));
    save["PlayerY"]               = Value(fv(at(_autoSaveInfo, "PlayerY")));
    playerData()["TaintingLevel"] = Value((int)roll + 1);
    ValueMap savedPlayerData      = _playerData;
    taintPlayerDataWithTaintingLevel(savedPlayerData, (int)roll + 1);
    save["PLAYERDATA"]      = Value(std::move(savedPlayerData));
    save["ITEMSDATA"]       = Value(_itemsData);
    save["PLAYERDIRECTION"] = Value(_playerDirection);
    if (getEncryptionPassword().empty())
    {
        AXLOGE("GameData: INCONSISTENCY: INVALID PROTECTION PASSWORD.");
        std::exit(1);
    }
    writeSaveDictionary(save, dataFilePath());
    setShouldShowNowSavingOnMapStart(true);
}

// PORT: -[GameData createAutoSaveData]  @ 0x000c4284
void GameData::createAutoSaveData()
{
    _autoSaveInfo["Map"]     = Value(_mapName);
    _autoSaveInfo["PlayerX"] = Value(_playerPosition.x);
    _autoSaveInfo["PlayerY"] = Value(_playerPosition.y);
}

// PORT: -[GameData prepareSprites]  @ 0x000c4348
// Anti-piracy check: looked for the "SignerIdentity" key in the app's
// Info.plist (cracked iOS builds). There is no Info.plist on Android, so the key
// is never found.
bool GameData::prepareSprites()
{
    if (!weather())
        return false;
    return false;
}

// PORT: -[GameData deleteGame]  @ 0x000c4428
void GameData::deleteGame()
{
    FileUtils::getInstance()->removeFile(dataFilePath());
}

// PORT: -[GameData loadGame]  @ 0x000c4480
void GameData::loadGame()
{
    GameData::sharedData()->restorePartyBackup();
    GameData::sharedData()->setPartyBackup(ValueVector());
    _requestedSupport = false;
    queuedSupportData().clear();
    setLoadedOnce(true);
    _saveDataWasLoaded = true;
    ValueMap save      = FileUtils::getInstance()->getValueMapFromFile(dataFilePath());
    setSwitches(asMap(at(save, "SWITCHES")));
    setVariables(asMap(at(save, "VARIABLES")));
    setQuestData(asMap(at(save, "QUESTDATA")));
    setEventQuestSignalData(asMap(at(save, "QUESTSIGNALDATA")));
    setMapName(sv(at(save, "MAPNAME")));
    setPlayerPosition(Vec2(fv(at(save, "PlayerX")), fv(at(save, "PlayerY"))));
    setPlayerData(asMap(at(save, "PLAYERDATA")));
    untaintPlayerDataWithTaintingLevel(playerData(), iv(at(_playerData, "TaintingLevel")));
    setItemsData(asMap(at(save, "ITEMSDATA")));
    setExtraPostion(Vec2(0.0f, 0.0f));
    setLastMapName("");
    setTempBGMBeingPlayed("");
    setFriendlyLastDirection(2);
    if (!hasKey(_playerData, "GameVersion"))
        std::exit(0);  // original: exit(0) on a save without a version
    if (!hasKey(_playerData, "Vibration"))
        _playerData["Vibration"] = Value(true);
    if (!hasKey(_playerData, "CanisterValue"))
        _playerData["CanisterValue"] = Value(0);
    if (!hasKey(_playerData, "KilledEvents"))
        _playerData["KilledEvents"] = Value(ValueVector());
    if (auto* crossPromotion = pmap(_playerData, "CrossPromotion"))
    {
        if (!hasKey(*crossPromotion, "SeenPromoIdentifiers"))
            (*crossPromotion)["SeenPromoIdentifiers"] = Value(ValueVector());
    }
    if (!hasKey(_playerData, "SupportCode"))
        _playerData["SupportCode"] = Value(randomSupportCode());
    if (!hasKey(_playerData, "UsedSupportIDs"))
        _playerData["UsedSupportIDs"] = Value(ValueVector());
    if (sv(at(_playerData, "SupportCode")) == "00000000")
        _playerData["SupportCode"] = Value(randomSupportCode());
    if (iv(at(_playerData, "GameVersion")) < 3)
    {
        ValueMap original          = unencryptFile("QuestData2_SYSTEM");
        const ValueVector& oQuests = asList(at(original, "Quests"));
        if (auto* quests = pvec(_questData, "Quests"))
        {
            if (oQuests.size() == quests->size() && !oQuests.empty())
            {
                for (size_t i = 0; i < oQuests.size(); ++i)
                {
                    if (auto* q = pmap((*quests)[i]))
                    {
                        (*q)["Description"] = at(asMap(oQuests[i]), "Description");
                        (*q)["Rewards"]     = at(asMap(oQuests[i]), "Rewards");
                    }
                }
            }
        }
    }
    if (!hasKey(_playerData, "Heals"))
        _playerData["Heals"] = Value(0);
    if (iv(at(_playerData, "GameVersion")) < 3)
    {
        ValueMap originalSwitches = unencryptFile("Switches_SYSTEM");
        for (const auto& [key, value] : originalSwitches)
            if (!hasKey(_switches, key))
                _switches[key] = value;
        ValueMap originalItems = unencryptFile("Items_SYSTEM");
        for (const auto& [key, value] : originalItems)
            if (!hasKey(_itemsData, key))
                _itemsData[key] = value;
        ValueMap originalQuests    = unencryptFile("QuestData2_SYSTEM");
        const ValueVector& oQuests = asList(at(originalQuests, "Quests"));
        for (size_t i = 0; i < oQuests.size(); ++i)
        {
            auto* quests = pvec(_questData, "Quests");
            if (quests && quests->size() <= i)
                quests->push_back(oQuests[i]);
        }
    }
    // 1.3 writes 4 here, 1.5.1 writes 5. Nothing reads the difference; the port follows 1.5.1 so its saves
    // match the newer game.
    _playerData["GameVersion"] = Value(5);
    int taintingLevel          = iv(at(_playerData, "TaintingLevel"));
    int goldValue              = sumOfDecodedPieces(this, asList(at(_playerData, "gg")), taintingLevel);
    int diamondValue           = sumOfDecodedPieces(this, asList(at(_playerData, "dd")), taintingLevel);
    Treasure::sharedTreasure()->startWithGold(goldValue);
    Treasure::sharedTreasure()->startWithDiamonds(diamondValue);
    Guardian::sharedGuardian()->setGold(gold());
    Guardian::sharedGuardian()->setDiamonds(diamonds());
}

// PORT: -[GameData checkForSupport]  @ 0x000c54a4
void GameData::checkForSupport()
{
    // Asked once per launch: a support code entered for the player gives gifts sent from the server.
    if (_requestedSupport)
        return;
    if (_supportRequest)
    {
        _supportRequest->cancel();
        AX_SAFE_RELEASE_NULL(_supportRequest);
    }
    _requestedSupport = true;
    auto it           = _playerData.find("SupportCode");
    if (it == _playerData.end())
        return;
    _supportRequest = new WebRequest();
    _supportRequest->initWithURL(
        addingPercentEscapes(nsformat("http://www.micromongame.com/aqua/check.php?code=%@", it->second.asString())));
    _supportRequest->setDelegate(this);
    _supportRequest->start();
}

// PORT: -[GameData productForProductID:]  @ 0x000c55f4
ax::ValueMap GameData::productForProductID(const std::string& id0)
{
    const ValueVector& credits = asList(at(asMap(at(_supportData, "PremiumShop")), "Credits"));
    for (const auto& c : credits)
        if (sv(at(asMap(c), "ProductID")) == id0)
            return asMap(c);
    return ValueMap();
}

// PORT: -[GameData reverseString:]  @ 0x000c5708
std::string GameData::reverseString(const std::string& string0)
{
    // Reverse by characters (UTF-8 sequences kept intact), like the original's
    // one-character substrings.
    std::vector<std::string> chars;
    for (size_t i = 0; i < string0.size();)
    {
        size_t len      = 1;
        unsigned char c = (unsigned char)string0[i];
        if (c >= 0xF0)
            len = 4;
        else if (c >= 0xE0)
            len = 3;
        else if (c >= 0xC0)
            len = 2;
        chars.push_back(string0.substr(i, len));
        i += len;
    }
    std::string out;
    for (auto it = chars.rbegin(); it != chars.rend(); ++it)
        out += *it;
    return out;
}

// PORT: -[GameData showPromptWithText:andDarkScreen:]  @ 0x000c5784
void GameData::showPromptWithTextAndDarkScreen(const std::string& text0, bool screen1)
{
    _prompt = mm::create<SystemPrompt>([&](SystemPrompt* p) { return p->initWithTextAndDarkScreen(text0, screen1); });
    AX_SAFE_RETAIN(_prompt);  // alloc/init: owned until removePrompt
    if (!_prompt)
        return;
    _prompt->setPosition(Vec2::ZERO);
    if (auto* scene = Director::getInstance()->getRunningScene())
        scene->addChild(_prompt, 100000);
}

// PORT: -[GameData hasPrompt]  @ 0x000c5838
bool GameData::hasPrompt()
{
    return _prompt != nullptr;
}

// PORT: -[GameData removePrompt]  @ 0x000c5850
void GameData::removePrompt()
{
    if (!hasPrompt())
        return;
    _prompt->removeFromParentAndCleanup(true);
    AX_SAFE_RELEASE_NULL(_prompt);
}

// PORT: -[GameData isNormalText:]  @ 0x000c58a8
bool GameData::isNormalText(const std::string& text0)
{
    static const std::string allowed = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ1234567890 ";
    return text0.find_first_not_of(allowed) == std::string::npos;
}

// PORT: -[GameData log:]  @ 0x000c5914
void GameData::log(const std::string& log0)
{
    if (!_debugLog.empty() && _debugLog[0].getType() == Value::Type::VECTOR)
        _debugLog[0].asValueVector().push_back(Value(log0));
    writeVectorAtomically(_debugLog, documentsPath("DEBUGLOG"));
}

// PORT: -[GameData printLog]  @ 0x000c59a0
void GameData::printLog()
{
    AXLOGD("DEBUG LOG: {} entries", _debugLog.size());
}

// PORT: -[GameData printCurrentLog]  @ 0x000c59d0
void GameData::printCurrentLog()
{
    AXLOGD("DEBUG LOG: {} entries", asList(at(_debugLog, 0)).size());
}

// PORT: -[GameData savedGameExists]  @ 0x000c5a14
bool GameData::savedGameExists()
{
    return FileUtils::getInstance()->isFileExist(dataFilePath());
}

// PORT: -[GameData dataFilePath]  @ 0x000c5a68
std::string GameData::dataFilePath()
{
    return documentsPath("DATA");
}

// PORT: -[GameData healMicromon:]  @ 0x000c5c10
void GameData::healMicromon(ax::ValueMap& micromon0)
{
    if (auto* stats = pmap(micromon0, "Stats"))
    {
        (*stats)["HP"] = Value(iv(at(*stats, "MAXHP")));
        (*stats)["EP"] = Value(iv(at(*stats, "MAXEP")));
    }
    micromon0["Effects"] = Value(ValueVector());
}

// PORT: -[GameData setupInitialPartyStats]  @ 0x000c5d44
void GameData::setupInitialPartyStats() {}

// PORT: -[GameData setupMobsStats]  @ 0x000c5d48
void GameData::setupMobsStats()
{
    auto* list = pvec(_mobsData, "List");
    if (!list)
        return;
    for (auto& entry : *list)
    {
        auto* mob = pmap(entry);
        if (!mob)
            continue;
        std::string name     = sv(at(*mob, "Name"));
        const ValueMap& base = asMap(at(asMap(at(_mobimon, name)), "BaseStats"));
        int maxhp            = iv(at(base, "MAXHP"));
        int maxep            = iv(at(base, "MAXEP"));
        int atk              = iv(at(base, "ATK"));
        int def              = iv(at(base, "DEF"));
        float agi            = fv(at(base, "AGI"));
        if (auto* stats = pmap(*mob, "Stats"))
        {
            (*stats)["MAXHP"] = Value(maxhp);
            (*stats)["HP"]    = Value(maxhp);
            (*stats)["MAXEP"] = Value(maxep);
            (*stats)["EP"]    = Value(maxep);
            (*stats)["ATK"]   = Value(atk);
            (*stats)["DEF"]   = Value(def);
            (*stats)["AGI"]   = Value(agi);
        }
    }
}

// PORT: -[GameData useItem:onMicromon:]  @ 0x000c6128
void GameData::useItemOnMicromon(const std::string& item0, ax::ValueMap& micromon1)
{
    const ValueVector effects = asList(at(asMap(at(GameData::sharedData()->itemsData(), item0)), "Effects"));
    for (const auto& e : effects)
    {
        const ValueMap& effect = asMap(e);
        std::string type       = sv(at(effect, "Type"));
        auto* stats            = pmap(micromon1, "Stats");
        if (type == "HEALHP")
        {
            int value = iv(at(effect, "Value"));
            int hp    = iv(at(statsOf(micromon1), "HP"));
            int maxhp = iv(at(statsOf(micromon1), "MAXHP"));
            int newHP = hp + value;
            if (maxhp < hp + value)
                newHP = maxhp;
            if (stats)
                (*stats)["HP"] = Value(newHP);
        }
        else if (type == "HEALSTAMINA")
        {
            int value = iv(at(effect, "Value"));
            int ep    = iv(at(statsOf(micromon1), "EP"));
            int maxep = iv(at(statsOf(micromon1), "MAXEP"));
            int newEP = value + ep;
            if (maxep < value + ep)
                newEP = maxep;
            if (stats)
                (*stats)["EP"] = Value(newEP);
        }
        else if (type == "Revive")
        {
            float hpPercentage      = fv(at(effect, "HP_Percentage"));
            float staminaPercentage = fv(at(effect, "Stamina_Percentage"));
            if (iv(at(statsOf(micromon1), "HP")) < 1)
            {
                int maxhp = iv(at(statsOf(micromon1), "MAXHP"));
                int maxep = iv(at(statsOf(micromon1), "MAXEP"));
                int hp    = (int)((double)hpPercentage * ((double)maxhp / 100.0));
                if (hp < 1)
                    hp = 1;
                if (stats)
                    (*stats)["HP"] = Value(hp);
                int ep = (int)((double)staminaPercentage * ((double)maxep / 100.0));
                if (ep < 1)
                    ep = 1;
                if (stats)
                    (*stats)["EP"] = Value(ep);
                if (auto* fx = pvec(micromon1, "Effects"))
                    fx->clear();
            }
        }
    }
}

// PORT: -[GameData totalItems]  @ 0x000c65f8
int GameData::totalItems()
{
    int total = 0;
    for (int i = 0; i != 4; ++i)
        total += amountForCategory(i);
    return total;
}

// PORT: -[GameData amountForCategory:]  @ 0x000c662c
int GameData::amountForCategory(int category0)
{
    static const ValueVector categories = {Value("Key"), Value("Consumable"), Value("Chip"), Value("Loot")};
    std::string category                = sv(at(categories, (size_t)category0));
    int amount                          = 0;
    for (const auto& [key, value] : GameData::sharedData()->itemsData())
    {
        const ValueMap& item = asMap(value);
        if (sv(at(item, "Category")) == category)
            amount += iv(at(item, "Amount"));
    }
    return amount;
}

// PORT: -[GameData captureMicromonWithData:]  @ 0x000c67dc
// The original only logged "INCORRECT USAGE OF CAPTURED MICROMON - GAMEDATA".
void GameData::captureMicromonWithData(const ax::ValueMap& data0)
{
    AXLOGD("INCORRECT USAGE OF CAPTURED MICROMON - GAMEDATA");
}

// PORT: -[GameData deepMicromonDataCopyFromOriginal:]  @ 0x000c6800
ax::ValueMap GameData::deepMicromonDataCopyFromOriginal(const ax::ValueMap& original0)
{
    return original0;  // ValueMap copies are deep
}

// PORT: -[GameData hasItem:]  @ 0x000c682c
bool GameData::hasItem(const std::string& item0)
{
    return iv(at(asMap(at(_itemsData, item0)), "Amount")) > 0;
}

// PORT: -[GameData updateEggHatchingCounters]  @ 0x000c687c
void GameData::updateEggHatchingCounters()
{
    std::vector<std::pair<size_t, ValueMap>> hatched;
    if (auto* storage = pvec(_playerData, "Storage"))
    {
        for (size_t i = 0; i < storage->size(); ++i)
        {
            auto* slot = pmap((*storage)[i]);
            if (!slot)
                continue;
            if (!at(*slot, "EGG").isNull() && sv(at(*slot, "EGG")) == "YES")
            {
                int counter = iv(at(*slot, "HatchCounter"));
                if (counter < 1)
                {
                    ValueMap hatchedMicromon = asMap(at(_micromonTemplates, sv(at(*slot, "Name"))));
                    hatched.emplace_back(i, std::move(hatchedMicromon));
                    _eggHatched = true;
                }
                else
                {
                    (*slot)["HatchCounter"] = Value(counter - 1);
                }
            }
        }
    }
    for (auto& [index, micromon] : hatched)
    {
        if (auto* storage = pvec(_playerData, "Storage"))
            if (index < storage->size())
                (*storage)[index] = Value(std::move(micromon));
    }
}

// PORT: -[GameData setNewGlowingGrassTimer]  @ 0x000c6c04
void GameData::setNewGlowingGrassTimer()
{
    _glowingGrassTimer = 10;
}

// PORT: -[GameData getItemEffectsForItem:]  @ 0x000c6c18
ax::ValueVector GameData::getItemEffectsForItem(const std::string& item0)
{
    ValueVector result;
    const ValueVector& effects = asList(at(asMap(at(_itemsData, item0)), "Effects"));
    for (const auto& e : effects)
    {
        const ValueMap& effect = asMap(e);
        bool status            = sv(at(effect, "Type")) == "HEALSTATUS";
        result.push_back(at(effect, status ? "Value" : "Type"));
    }
    return result;
}

// PORT: -[GameData canItemBeUsedOnMicromon:itemName:]  @ 0x000c6d90
bool GameData::canItemBeUsedOnMicromonItemName(const ax::ValueMap& micromon0, const std::string& name1)
{
    const ValueMap& stats   = statsOf(micromon0);
    ValueVector itemEffects = getItemEffectsForItem(name1);
    bool result             = false;
    if (iv(at(stats, "HP")) < 1)
        result = containsString(itemEffects, "Revive");
    if (iv(at(stats, "HP")) < iv(at(stats, "MAXHP")))
    {
        if (iv(at(stats, "HP")) >= 1 && containsString(itemEffects, "HEALHP"))
            return true;
    }
    if (result)
        return result;
    if (iv(at(stats, "EP")) < iv(at(stats, "MAXEP")))
    {
        if (iv(at(stats, "HP")) > 0 && containsString(itemEffects, "HEALSTAMINA"))
            return true;
    }
    const ValueVector& effects = asList(at(micromon0, "Effects"));
    if (!effects.empty())
    {
        size_t i = 0;
        while (true)
        {
            bool found = false;
            if (!itemEffects.empty())
            {
                size_t j  = 0;
                bool same = false;
                do
                {
                    same = sv(at(asMap(effects[i]), "Name")) == sv(itemEffects[j]);
                    ++j;
                    if (j >= itemEffects.size())
                        break;
                } while (!same);
                found = same;
            }
            ++i;
            if (i >= effects.size())
                return found;
            if (found)
                return found;
        }
    }
    return false;
}

// PORT: -[GameData removeAllStatusEffectsFromParty]  @ 0x000c703c
void GameData::removeAllStatusEffectsFromParty()
{
    if (auto* party = pvec(_playerData, "PlayerMobimon"))
        for (auto& m : *party)
            if (auto* micromon = pmap(m))
                if (auto* effects = pvec(*micromon, "Effects"))
                    effects->clear();
}

// PORT: -[GameData removeParticipationListsFromParty]  @ 0x000c712c
void GameData::removeParticipationListsFromParty()
{
    if (auto* party = pvec(_playerData, "PlayerMobimon"))
        for (auto& m : *party)
            if (auto* micromon = pmap(m))
                if (auto* stats = pmap(*micromon, "Stats"))
                    if (auto* participated = pvec(*stats, "PARTICIPATED"))
                        participated->clear();
}

// PORT: -[GameData increaseStatsForMicromon:times:]  @ 0x000c722c
ax::ValueMap GameData::increaseStatsForMicromonTimes(ax::ValueMap& micromon0, int times1)
{
    static const char* const keys[] = {"MAXHP", "ATK", "DEF"};
    ValueMap increases;
    for (const char* k : keys)
        increases[k] = Value(0);
    for (int t = 0; t < times1; ++t)
    {
        for (const char* k : keys)
        {
            int current  = iv(at(increases, k));
            float growth = fv(at(statsOf(micromon0), "GROWTH"));
            float gained = increaseStatForLevelUpNamedOnMicromonWithGrowthRate(k, micromon0, growth);
            increases[k] = Value((int)((float)current + gained));
        }
    }
    return increases;
}

// PORT: -[GameData loadGraphicContext]  @ 0x000c74f4
// Jailbreak check: tested for the existence of a list of iOS jailbreak files
// (Cydia.app, /usr/sbin/sshd, MobileSubstrate, ...). Some of those paths (e.g.
// shells) exist on every Android device, so the check is not carried over and
// answers NO, like a non-jailbroken iPhone.
bool GameData::loadGraphicContext()
{
    if (!weather())
        return false;
    return false;
}

// PORT: -[GameData increaseStatForLevelUpNamed:onMicromon:withGrowthRate:]  @ 0x000c7744
float GameData::increaseStatForLevelUpNamedOnMicromonWithGrowthRate(const std::string& named0,
                                                                    ax::ValueMap& micromon1,
                                                                    float rate2)
{
    int oldValue     = iv(at(statsOf(micromon1), named0));
    int level        = iv(at(statsOf(micromon1), "LEVEL"));
    std::string name = sv(at(micromon1, "Name"));
    int nextLevel    = level + 1;
    int growth       = (int)rate2;
    if (nextLevel > 99)
        nextLevel = 99;
    ValueMap data = generateDataForMicromonWithLevelAndGrowthRate(name, nextLevel, growth);
    int newValue  = iv(at(statsOf(data), named0));
    if (auto* stats = pmap(micromon1, "Stats"))
        (*stats)[named0] = Value((float)newValue);
    int diff = newValue - oldValue;
    return diff > 0 ? (float)diff : 0.0f;
}

// PORT: -[GameData refreshMusicVolume]  @ 0x000c7880
void GameData::refreshMusicVolume()
{
    Audio::shared().setBackgroundMusicVolume((float)(fv(at(_playerData, "MusicVolume")) * 0.1));
}

// PORT: -[GameData refreshSoundVolume]  @ 0x000c7918
void GameData::refreshSoundVolume()
{
    Audio::shared().setEffectsVolume((float)(fv(at(_playerData, "SoundVolume")) * 0.1));
}

// PORT: -[GameData priceForEggOfMicromon:]  @ 0x000c79b0
int GameData::priceForEggOfMicromon(const std::string& micromon0)
{
    for (const auto& [key, value] : _itemsData)
    {
        const ValueMap& item = asMap(value);
        if (sv(at(item, "EGG")) == "YES" && lowercase(sv(at(item, "MicromonName"))) == lowercase(micromon0))
            return iv(at(item, "Price"));
    }
    return -1;
}

// PORT: -[GameData getSavedData]  @ 0x000c7b40
ax::ValueMap GameData::getSavedData()
{
    ValueMap save = FileUtils::getInstance()->getValueMapFromFile(dataFilePath());
    if (auto* pd = pmap(save, "PLAYERDATA"))
    {
        int level = iv(at(*pd, "TaintingLevel"));
        untaintPlayerDataWithTaintingLevel(*pd, level);
    }
    return save;
}

// PORT: -[GameData usageForMicromon:]  @ 0x000c7cb4
int GameData::usageForMicromon(const std::string& micromon0)
{
    std::string name = lowercase(micromon0);
    for (const auto& entry : asList(at(_playerData, "UsedMicromon")))
    {
        auto parts = split(sv(entry), ",");
        if (!parts.empty() && name == lowercase(parts[0]))
            return parts.size() > 1 ? Value(parts[1]).asInt() : 0;
    }
    return 0;
}

// PORT: -[GameData micromonUsed:]  @ 0x000c7e20
void GameData::micromonUsed(const std::string& used0)
{
    int uses   = usageForMicromon(used0);
    auto* list = pvec(_playerData, "UsedMicromon");
    if (uses < 1)
    {
        if (list)
            list->push_back(Value(nsformat("%@,1", used0)));
        return;
    }
    std::string name = lowercase(used0);
    size_t index     = 0;
    if (list)
    {
        for (; index < list->size(); ++index)
        {
            auto parts = split(sv((*list)[index]), ",");
            if (!parts.empty() && name == lowercase(parts[0]))
                break;
        }
        if (index < list->size())
            (*list)[index] = Value(nsformat("%@,%d", used0, uses + 1));
    }
}

// PORT: -[GameData updateFavoriteMicromon]  @ 0x000c8074
void GameData::updateFavoriteMicromon()
{
    const ValueVector used = asList(at(_playerData, "UsedMicromon"));
    if (used.empty())
        return;
    int best      = 0;
    int bestIndex = -1;
    for (size_t i = 0; i < used.size(); ++i)
    {
        auto parts = split(sv(used[i]), ",");
        int count  = parts.size() > 1 ? Value(parts[1]).asInt() : 0;
        if (best < count)
        {
            bestIndex = (int)i;
            best      = count;
        }
    }
    if (bestIndex >= 0)
    {
        auto parts                      = split(sv(used[bestIndex]), ",");
        _playerData["FavoriteMicromon"] = Value(parts.empty() ? std::string() : parts[0]);
    }
}

// PORT: -[GameData analyzeParty:]  @ 0x000c81f4
// Anti-cheat: quits the app when a party member has impossible stats.
void GameData::analyzeParty(const ax::ValueVector& party0)
{
    for (const auto& m : party0)
    {
        const ValueMap& stats = statsOf(asMap(m));
        int level             = iv(at(stats, "LEVEL"));
        int maxhp             = iv(at(stats, "MAXHP"));
        int hp                = iv(at(stats, "HP"));
        int maxep             = iv(at(stats, "MAXEP"));
        int ep                = iv(at(stats, "EP"));
        int growth            = iv(at(stats, "GROWTH"));
        int atk               = iv(at(stats, "ATK"));
        int def               = iv(at(stats, "DEF"));
        int agi               = iv(at(stats, "AGI"));
        if (agi > 6 || def > 160 || atk > 280 || growth > 10 || ep > 800 || maxep > 800 || hp > 350 || maxhp > 350 ||
            level >= 100)
            std::exit(0);
    }
}

// PORT: -[GameData generateDataForMicromon:withLevel:andGrowthRate:]  @ 0x000c83f4
ax::ValueMap GameData::generateDataForMicromonWithLevelAndGrowthRate(const std::string& micromon0,
                                                                     int level1,
                                                                     int rate2)
{
    return generateDataForMicromonWithLevelAndGrowthRateWithLimitedSkillset(micromon0, level1, rate2, true);
}

// PORT: -[GameData generateDataForMicromon:withLevel:andGrowthRate:withLimitedSkillset:]  @ 0x000c8418
ax::ValueMap GameData::generateDataForMicromonWithLevelAndGrowthRateWithLimitedSkillset(const std::string& micromon0,
                                                                                        int level1,
                                                                                        int rate2,
                                                                                        bool skillset3)
{
    const ValueMap& monster = asMap(at(_mobimon, micromon0));
    ValueMap data           = asMap(at(_mobimon, "CORE_DATA"));  // mutableDeepCopy
    data["Name"]            = Value(micromon0);
    data["Nickname"]        = Value(micromon0);
    ValueMap* stats         = pmap(data, "Stats");
    ValueMap scratch;
    if (!stats)
        stats = &scratch;  // [nil setObject:forKey:] does nothing
    (*stats)["LEVEL"]  = Value(level1);
    (*stats)["GROWTH"] = Value(rate2);

    const ValueMap& base = asMap(at(monster, "BaseStats"));
    int baseHP           = iv(at(base, "MAXHP"));
    double growthFactor  = (double)rate2 / 5.0 + 1.0;
    double level         = (double)level1;
    float maxhp          = (float)baseHP + floorf((float)(level * growthFactor * (((double)baseHP * 3.0) / 255.0)));
    int baseATK          = iv(at(base, "ATK"));
    int baseDEF          = iv(at(base, "DEF"));
    (*stats)["MAXHP"]    = Value(maxhp);
    (*stats)["HP"]       = Value(maxhp);
    float atk            = (float)baseATK + floorf((float)(level * growthFactor * (((double)baseATK * 3.0) / 255.0)));
    (*stats)["ATK"]      = Value(atk);
    float def            = (float)baseDEF + floorf((float)(level * growthFactor * (((double)baseDEF * 3.0) / 255.0)));
    (*stats)["DEF"]      = Value(def);
    float stamina        = fv(at(base, "STAMINA"));
    float agi            = fv(at(base, "AGI"));
    (*stats)["MAXEP"]    = Value(stamina);
    (*stats)["EP"]       = Value(stamina);
    (*stats)["AGI"]      = Value(agi);
    (*stats)["EXP"]      = Value(0.0f);
    (*stats)["NEXTEXP"]  = Value(floorf((float)(level * 9.0)));

    ValueVector learned;
    for (const auto& [lv, skills] : asMap(at(monster, "SkillTree")))
        if (Value(lv).asInt() <= level1)
            for (const auto& s : split(sv(skills), ","))
                learned.push_back(Value(s));

    std::string passive;
    if (!skillset3)
    {
        int count      = std::min((int)learned.size(), 4);
        data["Skills"] = Value(extractRandomElementsFrom(count, learned));
        ValueVector passives;
        for (const auto& [lv, skills] : asMap(at(monster, "PassiveSkillTree")))
            if (Value(lv).asInt() <= level1)
                for (const auto& s : split(sv(skills), ","))
                    passives.push_back(Value(s));
        if (!passives.empty())
            passive = sv(passives[randomUniform((uint32_t)passives.size())]);
        data["PassiveSkill"] = Value(passive);
        return data;
    }

    removeValue(learned, Value("Greed"));
    ValueVector damage  = skillsOfCategoryInArray("DAMAGE", learned);
    ValueVector heal    = skillsOfCategoryInArray("HEAL", learned);
    ValueVector status  = skillsOfCategoryInArray("STATUS", learned);
    ValueVector buff    = skillsOfCategoryInArray("BUFF", learned);
    ValueVector debuff  = skillsOfCategoryInArray("DEBUFF", learned);
    ValueVector* chosen = pvec(data, "Skills");
    ValueVector chosenScratch;
    if (!chosen)
        chosen = &chosenScratch;  // nil "Skills": additions are lost, like the original
    if (containsString(learned, "Scratch"))
        chosen->push_back(Value("Scratch"));
    else if (containsString(learned, "Bite"))
        chosen->push_back(Value("Bite"));
    removeValue(learned, Value("Scratch"));
    removeValue(learned, Value("Bite"));
    removeValue(damage, Value("Scratch"));
    removeValue(damage, Value("Bite"));
    size_t picks = damage.size() >= 2 ? 2 : damage.size();
    for (; picks != 0; --picks)
    {
        uint32_t index = randomUniform((uint32_t)damage.size());
        Value skill    = damage[index];
        damage.erase(damage.begin() + index);
        chosen->push_back(skill);
        removeValue(learned, skill);
    }
    ValueVector others;
    others.insert(others.end(), heal.begin(), heal.end());
    others.insert(others.end(), status.begin(), status.end());
    others.insert(others.end(), buff.begin(), buff.end());
    others.insert(others.end(), debuff.begin(), debuff.end());
    if (!others.empty())
    {
        Value skill = others[randomUniform((uint32_t)others.size())];
        removeValue(learned, skill);
        chosen->push_back(skill);
    }
    data["PassiveSkill"] = Value("");
    return data;
}

// PORT: -[GameData calculateMobDataWithMicromon:withLevel:andGrowthRate:]  @ 0x000c8f5c
void GameData::calculateMobDataWithMicromonWithLevelAndGrowthRate(const std::string& micromon0, int level1, float rate2)
{
    setTemp_mob_data(generateDataForMicromonWithLevelAndGrowthRate(micromon0, level1, (int)rate2));
}

// PORT: -[GameData completedQuests]  @ 0x000c8fa0
int GameData::completedQuests()
{
    const ValueVector& quests = asList(at(_questData, "Quests"));
    int count                 = 0;
    for (const auto& q : quests)
        if (iv(at(asMap(q), "Status")) > 0)
            ++count;
    if (iv(at(asMap(at(quests, 15)), "Status")) > 0)
        --count;
    return count;
}

// PORT: -[GameData totalQuests]  @ 0x000c90f4
int GameData::totalQuests()
{
    return 51;
}

// PORT: -[GameData hasVehicle]  @ 0x000c90f8
bool GameData::hasVehicle()
{
    return bv(at(_playerData, "HasVehicle"));
}

// PORT: -[GameData usingVehicle]  @ 0x000c9138
bool GameData::usingVehicle()
{
    return bv(at(_playerData, "UsingVehicle"));
}

// PORT: -[GameData development_rebuildItems]  @ 0x000c9178
void GameData::development_rebuildItems()
{
    setItemsData(FileUtils::getInstance()->getValueMapFromFile("Items.plist"));
}

// PORT: -[GameData checkVehicle]  @ 0x000c91f8
// Jailbreak check: system(NULL) reports whether a shell is available (only on
// jailbroken iPhones). Android always has a shell, so the check is not carried
// over and answers NO.
bool GameData::checkVehicle()
{
    if (!GameData::sharedData()->weather())
        return false;
    return false;
}

// PORT: -[GameData development_rebuildQuests]  @ 0x000c923c
void GameData::development_rebuildQuests()
{
    setQuestData(FileUtils::getInstance()->getValueMapFromFile("QuestData2.plist"));
}

// PORT: -[GameData development_rebuildSwitches]  @ 0x000c92bc
void GameData::development_rebuildSwitches()
{
    setSwitches(FileUtils::getInstance()->getValueMapFromFile("Switches.plist"));
}

// PORT: -[GameData development_rebuildPlayerData]  @ 0x000c933c
void GameData::development_rebuildPlayerData()
{
    setPlayerData(FileUtils::getInstance()->getValueMapFromFile("PlayerData.plist"));
    untaintPlayerDataWithTaintingLevel(playerData(), iv(at(_playerData, "TaintingLevel")));
}

// PORT: -[GameData development_rebuildQuestSignals]  @ 0x000c941c
void GameData::development_rebuildQuestSignals()
{
    setEventQuestSignalData(FileUtils::getInstance()->getValueMapFromFile("EventQuestSignalData.plist"));
}

// PORT: -[GameData iphone5]  @ 0x000c949c
bool GameData::iphone5()
{
    auto* director = Director::getInstance();
    if (!director)
        return false;
    float w = winSize().width;
    return w > 565.0f && w < 570.0f;
}

// PORT: -[GameData ipad]  @ 0x000c9538
bool GameData::ipad()
{
    auto* director = Director::getInstance();
    if (!director)
        return false;
    float w = winSize().width;
    return w > 1020.0f && w < 1030.0f;
}

// PORT: -[GameData ipadRetina]  @ 0x000c95d4
bool GameData::ipadRetina()
{
    return false;
}

// PORT: -[GameData superMemoryFlush]  @ 0x000c95d8
void GameData::superMemoryFlush() {}

// PORT: -[GameData normalChips]  @ 0x000c95dc
int GameData::normalChips()
{
    return iv(at(asMap(at(_itemsData, "Standard Chip")), "Amount"));
}

// PORT: -[GameData superChips]  @ 0x000c9630
int GameData::superChips()
{
    return iv(at(asMap(at(_itemsData, "Super Chip")), "Amount"));
}

// PORT: -[GameData masterChips]  @ 0x000c9684
int GameData::masterChips()
{
    return iv(at(asMap(at(_itemsData, "Golden Chip")), "Amount"));
}

// PORT: -[GameData consumeNormalChip]  @ 0x000c96d8
void GameData::consumeNormalChip()
{
    int amount = normalChips();
    if (auto* item = pmap(_itemsData, "Standard Chip"))
        (*item)["Amount"] = Value(amount - 1);
}

// PORT: -[GameData consumeSuperChip]  @ 0x000c975c
void GameData::consumeSuperChip()
{
    int amount = superChips();
    if (auto* item = pmap(_itemsData, "Super Chip"))
        (*item)["Amount"] = Value(amount - 1);
}

// PORT: -[GameData consumeMasterChip]  @ 0x000c97e0
void GameData::consumeMasterChip()
{
    int amount = masterChips();
    if (auto* item = pmap(_itemsData, "Golden Chip"))
        (*item)["Amount"] = Value(amount - 1);
}

// PORT: -[GameData normalChipPrice]  @ 0x000c9864
int GameData::normalChipPrice()
{
    return iv(at(asMap(at(_itemsData, "Standard Chip")), "Price"));
}

// PORT: -[GameData superChipPrice]  @ 0x000c98b8
int GameData::superChipPrice()
{
    return iv(at(asMap(at(_itemsData, "Super Chip")), "Price"));
}

// PORT: -[GameData masterChipPrice]  @ 0x000c990c
int GameData::masterChipPrice()
{
    return 100;
}

// PORT: -[GameData gold]  @ 0x000c9910
int GameData::gold()
{
    return Treasure::sharedTreasure()->getGold();
}

// PORT: -[GameData diamonds]  @ 0x000c9944
int GameData::diamonds()
{
    return Treasure::sharedTreasure()->getDiamonds();
}

// PORT: -[GameData setGold:]  @ 0x000c9978
void GameData::setGold(int gold0)
{
    Treasure::sharedTreasure()->startWithGold(gold0);
}

// PORT: -[GameData setDiamonds:]  @ 0x000c99b0
void GameData::setDiamonds(int diamonds0)
{
    Treasure::sharedTreasure()->startWithDiamonds(diamonds0);
}

// PORT: -[GameData addGold:]  @ 0x000c99e8
void GameData::addGold(int gold0)
{
    Treasure::sharedTreasure()->addGold(gold0);
}

// PORT: -[GameData addDiamonds:]  @ 0x000c9a20
void GameData::addDiamonds(int diamonds0)
{
    Treasure::sharedTreasure()->addDiamonds(diamonds0);
}

// PORT: -[GameData silverEggs]  @ 0x000c9a58
int GameData::silverEggs()
{
    return iv(at(asMap(at(_itemsData, "Silver Egg")), "Amount"));
}

// PORT: -[GameData goldenEggs]  @ 0x000c9aac
int GameData::goldenEggs()
{
    return iv(at(asMap(at(_itemsData, "Golden Egg")), "Amount"));
}

// PORT: -[GameData setSilverEggs:]  @ 0x000c9b00
void GameData::setSilverEggs(int eggs0)
{
    if (auto* item = pmap(_itemsData, "Silver Egg"))
        (*item)["Amount"] = Value(eggs0);
}

// PORT: -[GameData setGoldenEggs:]  @ 0x000c9b70
void GameData::setGoldenEggs(int eggs0)
{
    if (auto* item = pmap(_itemsData, "Golden Egg"))
        (*item)["Amount"] = Value(eggs0);
}

// PORT: -[GameData silverEggPrice]  @ 0x000c9be0
int GameData::silverEggPrice()
{
    return iv(at(asMap(at(_supportData, "SingleEggDiamondPrices")), "Silver Egg"));
}

// PORT: -[GameData goldenEggPrice]  @ 0x000c9c34
int GameData::goldenEggPrice()
{
    return iv(at(asMap(at(_supportData, "SingleEggDiamondPrices")), "Golden Egg"));
}

// PORT: -[GameData clearPartyStatusEffects]  @ 0x000c9c88
void GameData::clearPartyStatusEffects()
{
    removeAllStatusEffectsFromParty();  // same loop, with the same nil checks
}

// PORT: -[GameData allMicromonNamesExcluding:]  @ 0x000c9d80
ax::ValueVector GameData::allMicromonNamesExcluding(const ax::ValueVector& excluding0)
{
    ValueVector result;
    for (const auto& [name, value] : _mobimon)
        if (name != "MICROMON_ORDER" && name != "CORE_DATA" && !containsString(excluding0, name))
            result.push_back(Value(name));
    return result;
}

// PORT: -[GameData allMicromonNamesExcluding:ofCategory:]  @ 0x000c9ed4
ax::ValueVector GameData::allMicromonNamesExcludingOfCategory(const ax::ValueVector& excluding0,
                                                              const std::string& category1)
{
    ValueVector result;
    for (const auto& [name, value] : _mobimon)
        if (name != "MICROMON_ORDER" && name != "CORE_DATA" && !containsString(excluding0, name) &&
            lowercase(categoryForMicromon(name)) == lowercase(category1))
            result.push_back(Value(name));
    return result;
}

// PORT: -[GameData allMicromonNamesExcluding:ofQuality:]  @ 0x000ca078
ax::ValueVector GameData::allMicromonNamesExcludingOfQuality(const ax::ValueVector& excluding0, int quality1)
{
    ValueVector result;
    for (const auto& [name, value] : _mobimon)
        if (name != "MICROMON_ORDER" && name != "CORE_DATA" && !containsString(excluding0, name) &&
            qualityForMicromon(name) == quality1)
            result.push_back(Value(name));
    return result;
}

// PORT: -[GameData highestQualityIndexPossessed]  @ 0x000ca1f0
int GameData::highestQualityIndexPossessed()
{
    int best = 0;
    for (const auto& m : asList(at(_playerData, "PlayerMobimon")))
        best = std::max(best, iv(at(asMap(at(_mobimon, sv(at(asMap(m), "Name")))), "Quality")));
    for (const auto& m : asList(at(_playerData, "Storage")))
        best = std::max(best, iv(at(asMap(at(_mobimon, sv(at(asMap(m), "Name")))), "Quality")));
    return best;
}

// PORT: -[GameData monstersWithQualityFrom:to:within:]  @ 0x000ca410
ax::ValueVector GameData::monstersWithQualityFromToWithin(int from0, int to1, const ax::ValueVector& within2)
{
    ValueVector result;
    for (const auto& name : within2)
    {
        int quality = iv(at(asMap(at(_mobimon, sv(name))), "Quality"));
        if (from0 <= quality && quality <= to1)
            result.push_back(name);
    }
    return result;
}

// PORT: -[GameData extract:randomElementsFrom:]  @ 0x000ca548
ax::ValueVector GameData::extractRandomElementsFrom(int extract0, const ax::ValueVector& from1)
{
    ValueVector result;
    ValueVector pool = from1;
    int count        = std::min(extract0, (int)from1.size());
    for (int i = 0; i < count; ++i)
    {
        uint32_t index = randomUniform((uint32_t)pool.size());
        result.push_back(pool[index]);
        pool.erase(pool.begin() + index);
    }
    return result;
}

// PORT: -[GameData extractWithRepeats:randomElementsFrom:]  @ 0x000ca628
ax::ValueVector GameData::extractWithRepeatsRandomElementsFrom(int repeats0, const ax::ValueVector& from1)
{
    ValueVector result;
    if (!from1.empty() && repeats0 > 0)
        for (; repeats0 != 0; --repeats0)
            result.push_back(from1[randomUniform((uint32_t)from1.size())]);
    return result;
}

// PORT: -[GameData addCompletedQuest:]  @ 0x000ca6b4
void GameData::addCompletedQuest(int quest0)
{
    if (auto* completed = pvec(_playerData, "OrderedCompletedQuests"))
        if (!containsValue(*completed, Value(quest0)))
            completed->push_back(Value(quest0));
    if (auto* incomplete = pvec(_playerData, "OrderedIncompletedQuests"))
        if (containsValue(*incomplete, Value(quest0)))
            removeValue(*incomplete, Value(quest0));
}

// PORT: -[GameData addIncompleteQuest:]  @ 0x000ca7a8
void GameData::addIncompleteQuest(int quest0)
{
    if (auto* incomplete = pvec(_playerData, "OrderedIncompletedQuests"))
        if (!containsValue(*incomplete, Value(quest0)))
            incomplete->push_back(Value(quest0));
}

// PORT: -[GameData getOrderedCompletedQuests]  @ 0x000ca848
// Returns the live array inside playerData (like the original's mutable array).
ax::ValueVector& GameData::getOrderedCompletedQuests()
{
    return vref(_playerData, "OrderedCompletedQuests");
}

// PORT: -[GameData getOrderedIncompleteQuests]  @ 0x000ca870
ax::ValueVector& GameData::getOrderedIncompleteQuests()
{
    return vref(_playerData, "OrderedIncompletedQuests");
}

// PORT: -[GameData boolForSwitch:]  @ 0x000ca898
bool GameData::boolForSwitch(const std::string& switch0)
{
    return sv(at(_switches, switch0)) == "YES";
}

// PORT: -[GameData absoluteRelease:desired:]  @ 0x000ca8dc
void GameData::absoluteReleaseDesired(ax::Object* release0, int desired1)
{
    if (!release0)
        return;
    for (int count = (int)release0->getReferenceCount(); desired1 < count; --count)
        release0->release();
}

// PORT: -[GameData generateMicromonOrderList]  @ 0x000ca924
// Development tool: writes "MICROMON LIST.plist" to the documents folder.
void GameData::generateMicromonOrderList()
{
    ValueVector all =
        allMicromonNamesExcluding(stringsToValues({"Agita", "Anima", "Fulmina", "Gurgita", "Vaithe", "B002", "B003"}));
    ValueVector firstStages;
    for (const auto& name : all)
        if (preEvolutionForMicromonFromList(sv(name), all).empty())
            firstStages.push_back(name);
    ValueVector normal  = allMicromonWithElementFromList("Normal", firstStages);
    ValueVector water   = allMicromonWithElementFromList("Water", firstStages);
    ValueVector fire    = allMicromonWithElementFromList("Fire", firstStages);
    ValueVector wind    = allMicromonWithElementFromList("Wind", firstStages);
    ValueVector mineral = allMicromonWithElementFromList("Mineral", firstStages);
    sortCaseInsensitive(normal);
    sortCaseInsensitive(water);
    sortCaseInsensitive(fire);
    sortCaseInsensitive(wind);
    sortCaseInsensitive(mineral);
    ValueVector ordered;
    for (auto* group : {&normal, &water, &fire, &wind, &mineral})
        ordered.insert(ordered.end(), group->begin(), group->end());
    ValueVector list;
    for (const auto& name : ordered)
    {
        list.push_back(name);
        std::string evolution = evolutionForMicromonFromList(sv(name), all);
        if (!evolution.empty())
        {
            list.push_back(Value(evolution));
            std::string evolution2 = evolutionForMicromonFromList(evolution, all);
            if (!evolution2.empty())
                list.push_back(Value(evolution2));
        }
    }
    ValueVector legendary = stringsToValues({"B002", "Agita", "Anima", "Fulmina", "Gurgita", "Vaithe"});
    list.insert(list.end(), legendary.begin(), legendary.end());
    writeVectorAtomically(list, documentsPath("MICROMON LIST.plist"));
}

// PORT: -[GameData preEvolutionForMicromon:fromList:]  @ 0x000cad5c
// Quirk kept: on a match it returns the evolution field of the matching entry
// (i.e. the queried name itself), not the pre-evolution's name. Callers only
// test it against nil ("").
std::string GameData::preEvolutionForMicromonFromList(const std::string& micromon0, const ax::ValueVector& list1)
{
    for (const auto& name : list1)
    {
        std::string evolution = sv(at(asMap(at(_mobimon, sv(name))), "Evolution"));
        if (!evolution.empty())
        {
            auto parts         = split(evolution, ",");
            std::string target = parts.empty() ? std::string() : parts[0];
            if (lowercase(micromon0) == lowercase(target))
                return target;
        }
    }
    return std::string();
}

// PORT: -[GameData evolutionForMicromon:fromList:]  @ 0x000caed8
std::string GameData::evolutionForMicromonFromList(const std::string& micromon0, const ax::ValueVector& list1)
{
    std::string evolution = sv(at(asMap(at(_mobimon, micromon0)), "Evolution"));
    if (evolution.empty())
        return std::string();
    auto parts = split(evolution, ",");
    return parts.empty() ? std::string() : parts[0];
}

// PORT: -[GameData allMicromonWithElement:fromList:]  @ 0x000caf58
ax::ValueVector GameData::allMicromonWithElementFromList(const std::string& element0, const ax::ValueVector& list1)
{
    ValueVector result;
    for (const auto& name : list1)
        if (lowercase(sv(at(asMap(at(_mobimon, sv(name))), "Element"))) == lowercase(element0))
            result.push_back(name);
    return result;
}

// PORT: -[GameData randomMicromonWithQuality:]  @ 0x000cb0b0
// Unfinished in the original: returns self.
ax::Object* GameData::randomMicromonWithQuality(int quality0)
{
    return this;
}

// PORT: -[GameData chosenMobIndexFromMobsInfo:]  @ 0x000cb0b4
int GameData::chosenMobIndexFromMobsInfo(const ax::ValueVector& info0)
{
    std::vector<std::string> names;
    for (const auto& entry : info0)
    {
        auto parts = split(sv(entry), ",");
        if (!parts.empty())
            names.push_back(parts[0]);
    }
    if (names.empty())
        return -1;
    std::vector<int> rates;
    uint32_t total = 0;
    for (const auto& name : names)
    {
        int rate = apparitionRateForMicromon(name);
        rates.push_back(rate);
        total += (uint32_t)rate;
    }
    if ((int)total > 0)
    {
        uint32_t roll = randomUniform(total);
        int sum       = 0;
        for (size_t i = 0; i < rates.size(); ++i)
        {
            sum += rates[i];
            if ((int)(roll + 1) <= sum)
                return (int)i;
        }
        return 0;
    }
    return -1;
}

// PORT: -[GameData apparitionRateForMicromon:]  @ 0x000cb340
int GameData::apparitionRateForMicromon(const std::string& micromon0)
{
    std::string category = "A";
    if (!hasKey(_mobimon, micromon0))
    {
        AXLOGD("INCONSISTENCY: Micromon {} not found for apparition rate check.", micromon0);
    }
    else
    {
        const ValueMap& monster = asMap(at(_mobimon, micromon0));
        if (hasKey(monster, "Category"))
        {
            if (!at(monster, "Category").isNull())
                category = uppercase(sv(at(monster, "Category")));
            else
                AXLOGD("INCONSISTENCY: Micromon {} has no category field.", micromon0);
        }
    }
    const ValueMap& rates = asMap(at(_supportData, "ApparitionRates"));
    if (!hasKey(rates, category))
    {
        AXLOGD("INCONSISTENCY: No category value found for category {}.", category);
        category = "A";
    }
    return iv(at(rates, category));
}

// PORT: -[GameData receiveItemsFromPurchaseWithData:]  @ 0x000cb504
void GameData::receiveItemsFromPurchaseWithData(const ax::ValueMap& data0)
{
    int goldAmount              = iv(at(data0, "Gold"));
    int diamondAmount           = iv(at(data0, "Diamonds"));
    bool vehicle                = bv(at(data0, "Vehicle"));
    const ValueVector& avatars  = asList(at(data0, "Avatars"));
    const ValueVector& pets     = asList(at(data0, "Pets"));
    const ValueVector& items    = asList(at(data0, "Items"));
    const ValueVector& switches = asList(at(data0, "Switches"));
    addGold(goldAmount);
    addDiamonds(diamondAmount);
    if (vehicle)
        _playerData["HasVehicle"] = Value(true);
    for (const auto& avatar : avatars)
        if (auto* list = pvec(_playerData, "Avatars"))
            if (!containsValue(*list, avatar))
                list->push_back(avatar);
    for (const auto& pet : pets)
        if (auto* list = pvec(_playerData, "Pets"))
            if (!containsValue(*list, pet))
                list->push_back(pet);
    for (const auto& entry : items)
    {
        const ValueMap& item = asMap(entry);
        std::string name     = sv(at(item, "Name"));
        int amount           = iv(at(item, "Amount"));
        int current          = iv(at(asMap(at(_itemsData, name)), "Amount"));
        if (auto* owned = pmap(_itemsData, name))
            (*owned)["Amount"] = Value(current + amount);
    }
    for (const auto& s : switches)
        _switches[sv(s)] = Value("YES");
}

// PORT: -[GameData lootItems]  @ 0x000cb9e0
ax::ValueVector GameData::lootItems()
{
    ValueVector result;
    for (const auto& [name, value] : _itemsData)
        if (lowercase(sv(at(asMap(value), "Category"))) == "loot")
            result.push_back(Value(name));
    return result;
}

// PORT: -[GameData averageLevelOfThreeStrongestMicromon]  @ 0x000cbb40
// Despite the name, the original averages the 5 strongest levels (1 for each
// missing monster).
int GameData::averageLevelOfThreeStrongestMicromon()
{
    ValueVector all = asList(at(_playerData, "PlayerMobimon"));
    for (const auto& m : asList(at(_playerData, "Storage")))
    {
        const ValueMap& slot = asMap(m);
        bool eggOK           = at(slot, "EGG").isNull() || sv(at(slot, "EGG")) == "NO";
        bool emptyOK         = at(slot, "EMPTY").isNull() || sv(at(slot, "EMPTY")) == "NO";
        if (eggOK && emptyOK)
            all.push_back(m);
    }
    float sum = 0.0f;
    for (int i = 5; i != 0; --i)
    {
        if (all.empty())
        {
            sum += 1.0f;
            continue;
        }
        int index = indexOfHighestLevelMicromonFromArray(all);
        sum += (float)iv(at(statsOf(asMap(all[index])), "LEVEL"));
        all.erase(all.begin() + index);
    }
    float average = sum / 5.0f;
    if (average <= 1.0f)
        average = 1.0f;
    // Capped at the maximum level.
    float level = ceilf(average);
    return level <= 99.0f ? static_cast<int>(level) : 99;
}

// PORT: -[GameData indexOfHighestLevelMicromonFromArray:]  @ 0x000cbe78
int GameData::indexOfHighestLevelMicromonFromArray(const ax::ValueVector& array0)
{
    int best = 0, index = 0;
    for (size_t i = 0; i < array0.size(); ++i)
    {
        int level = iv(at(statsOf(asMap(array0[i])), "LEVEL"));
        if (best < level)
        {
            best  = level;
            index = (int)i;
        }
    }
    return index;
}

// PORT: -[GameData wheelGrowthForMicromonNamed:]  @ 0x000cbf28
// Note: the name parameter is unused in the original too.
int GameData::wheelGrowthForMicromonNamed(const std::string& named0)
{
    ValueVector all = asList(at(_playerData, "PlayerMobimon"));
    for (const auto& m : asList(at(_playerData, "Storage")))
    {
        const ValueMap& slot = asMap(m);
        bool eggOK           = at(slot, "EGG").isNull() || sv(at(slot, "EGG")) == "NO";
        bool emptyOK         = at(slot, "EMPTY").isNull() || sv(at(slot, "EMPTY")) == "NO";
        if (eggOK && emptyOK)
            all.push_back(m);
    }
    int growth = 1;
    if (!all.empty())
        growth = iv(at(statsOf(asMap(all[indexOfHighestGrowthMicromonFromArray(all)])), "GROWTH"));
    if (growth < 5)
        growth = 4;
    ValueVector pool;
    switch (growth)
    {
    case 4:
        addNumbersWithValueInto(25, 5, pool);
        addNumbersWithValueInto(25, 6, pool);
        addNumbersWithValueInto(20, 7, pool);
        addNumbersWithValueInto(15, 8, pool);
        addNumbersWithValueInto(10, 9, pool);
        addNumbersWithValueInto(5, 10, pool);
        break;
    case 5:
        addNumbersWithValueInto(50, 6, pool);
        addNumbersWithValueInto(20, 7, pool);
        addNumbersWithValueInto(15, 8, pool);
        addNumbersWithValueInto(10, 9, pool);
        addNumbersWithValueInto(5, 10, pool);
        break;
    case 6:
        addNumbersWithValueInto(70, 7, pool);
        addNumbersWithValueInto(15, 8, pool);
        addNumbersWithValueInto(10, 9, pool);
        addNumbersWithValueInto(5, 10, pool);
        break;
    case 7:
        addNumbersWithValueInto(85, 8, pool);
        addNumbersWithValueInto(10, 9, pool);
        addNumbersWithValueInto(5, 10, pool);
        break;
    case 8:
        addNumbersWithValueInto(95, 9, pool);
        addNumbersWithValueInto(5, 10, pool);
        break;
    case 9:
    case 10:
        addNumbersWithValueInto(100, 10, pool);
        break;
    default:
        break;  // original: modulo by an empty pool (undefined); returns 0 here
    }
    if (pool.empty())
        return 0;
    return iv(pool[randomUniform((uint32_t)pool.size())]);
}

// PORT: -[GameData indexOfHighestGrowthMicromonFromArray:]  @ 0x000cc298
int GameData::indexOfHighestGrowthMicromonFromArray(const ax::ValueVector& array0)
{
    int best = 0, index = 0;
    for (size_t i = 0; i < array0.size(); ++i)
    {
        int growth = iv(at(statsOf(asMap(array0[i])), "GROWTH"));
        if (best < growth)
        {
            best  = growth;
            index = (int)i;
        }
    }
    return index;
}

// PORT: -[GameData add:numbersWithValue:into:]  @ 0x000cc348
void GameData::addNumbersWithValueInto(int add0, int value1, ax::ValueVector& into2)
{
    for (; add0 > 0; --add0)
        into2.push_back(Value(value1));
}

// PORT: -[GameData removeOneString:fromArray:]  @ 0x000cc3a0
// Quirk kept: removeObject: removes every equal string, not just one.
void GameData::removeOneStringFromArray(const std::string& string0, ax::ValueVector& array1)
{
    for (const auto& s : array1)
    {
        if (sv(s) == string0)
        {
            removeValue(array1, Value(string0));
            return;
        }
    }
}

// PORT: -[GameData connectedToInternet]  @ 0x000cc478
// The original fetched example.com / google.com synchronously. Online features
// are not implemented, so the port always behaves as offline.
bool GameData::connectedToInternet()
{
    return false;
}

// PORT: -[GameData categoryForMicromon:]  @ 0x000cc500
std::string GameData::categoryForMicromon(const std::string& micromon0)
{
    return lowercase(sv(at(asMap(at(_mobimon, micromon0)), "Category")));
}

// PORT: -[GameData qualityForMicromon:]  @ 0x000cc548
int GameData::qualityForMicromon(const std::string& micromon0)
{
    std::string category = lowercase(sv(at(asMap(at(_mobimon, micromon0)), "Category")));
    int stage            = iv(at(asMap(at(_mobimon, micromon0)), "Stage"));
    if (category == "a")
        return stage < 2 ? 1 : 2;
    if (category == "b")
        return stage < 2 ? 3 : 4;
    if (category == "c")
        return stage < 2 ? 5 : 6;
    if (category == "d")
        return stage < 2 ? 7 : 8;
    if (category == "e")
        return stage < 2 ? 9 : 10;
    if (category == "f" || category == "g")
        return stage < 2 ? 11 : 12;
    return 0;
}

// PORT: -[GameData validateSkillTrees]  @ 0x000cc6bc
// Development validator: only logs.
void GameData::validateSkillTrees()
{
    bool problems = false;
    for (const auto& [name, value] : _mobimon)
    {
        if (lowercase(name) == "micromon_order" || lowercase(name) == "core_data")
            continue;
        const ValueMap& monster = asMap(value);
        for (const auto& [lv, skills] : asMap(at(monster, "SkillTree")))
            for (const auto& s : split(sv(skills), ","))
                if (!hasKey(_skillsData, s))
                {
                    AXLOGD("INVALID ACTIVE SKILL: {} for {}", s, name);
                    problems = true;
                }
        for (const auto& [lv, skills] : asMap(at(monster, "PassiveSkillTree")))
            for (const auto& s : split(sv(skills), ","))
                if (!hasKey(_passiveSkillsData, s))
                {
                    AXLOGD("INVALID PASSIVE SKILL: {} for {}", s, name);
                    problems = true;
                }
    }
    if (!problems)
        AXLOGD("NO INVALID SKILLS FOUND.");
}

// PORT: -[GameData validateSkillTreeConsistency]  @ 0x000ccadc
// Development validator: only logs.
void GameData::validateSkillTreeConsistency()
{
    bool problems = false;
    for (const auto& [name, value] : _mobimon)
    {
        if (lowercase(name) == "micromon_order" || lowercase(name) == "core_data")
            continue;
        const ValueMap& monster = asMap(value);
        if (iv(at(monster, "Stage")) != 1)
            continue;
        const ValueMap& tree        = asMap(at(monster, "SkillTree"));
        const ValueMap& passiveTree = asMap(at(monster, "PassiveSkillTree"));
        std::string evolution       = GameData::sharedData()->evolutionForMicromonFromList(
            name, GameData::sharedData()->allMicromonNamesExcluding(ValueVector()));
        const ValueMap& evolved            = asMap(at(_mobimon, evolution));
        const ValueMap& evolvedTree        = asMap(at(evolved, "SkillTree"));
        const ValueMap& evolvedPassiveTree = asMap(at(evolved, "PassiveSkillTree"));
        for (int i = 0; i != 100; ++i)
        {
            std::string key = std::to_string(i);
            if (hasKey(tree, key))
            {
                std::string skill = sv(at(tree, key));
                if (!hasKey(evolvedTree, key))
                {
                    AXLOGD("ACTIVE SKILL TREE INCONSISTENCY BETWEEN {} AND {}: {} not found on evolution", name,
                           evolution, skill);
                    problems = true;
                }
                else if (skill != sv(at(evolvedTree, key)))
                {
                    AXLOGD("ACTIVE SKILL TREE INCONSISTENCY BETWEEN {} AND {}: {} and {} mismatch", name, evolution,
                           skill, sv(at(evolvedTree, key)));
                    problems = true;
                }
            }
        }
        for (int i = 0; i != 100; ++i)
        {
            std::string key = std::to_string(i);
            if (hasKey(passiveTree, key))
            {
                std::string skill = sv(at(passiveTree, key));
                if (!hasKey(evolvedPassiveTree, key))
                {
                    AXLOGD("PASSIVE SKILL TREE INCONSISTENCY BETWEEN {} AND {}: {} not found on evolution", name,
                           evolution, skill);
                    problems = true;
                }
                else if (skill != sv(at(evolvedPassiveTree, key)))
                {
                    AXLOGD("PASSIVE SKILL TREE INCONSISTENCY BETWEEN {} AND {}: {} and {} mismatch", name, evolution,
                           skill, sv(at(evolvedPassiveTree, key)));
                    problems = true;
                }
            }
        }
    }
    if (!problems)
        AXLOGD("NO INVALID SKILL TREES FOUND.");
}

// PORT: -[GameData validateATBPortraits]  @ 0x000ccf70
// Development validator: only logs.
void GameData::validateATBPortraits()
{
    std::vector<std::string> missing;
    for (const auto& [name, value] : _mobimon)
    {
        if (lowercase(name) == "micromon_order" || lowercase(name) == "core_data")
            continue;
        if (!Sprite::create(nsformat("%@_ATB.png", name)))
            missing.push_back(name);
    }
    if (!missing.empty())
        AXLOGD("ATB PORTRAIT PROBLEMS FOUND: {}", fmt::join(missing, ", "));
    else
        AXLOGD("NO INVALID ATB PORTRAITS FOUND.");
}

// PORT: -[GameData validateMicromonStats]  @ 0x000cd15c
// Development validator: only logs.
void GameData::validateMicromonStats()
{
    bool problems = false;
    for (const auto& [name, value] : _mobimon)
    {
        if (lowercase(name) == "micromon_order" || lowercase(name) == "core_data")
            continue;
        const ValueMap& monster = asMap(value);
        if (iv(at(asMap(at(monster, "BaseStats")), "STAMINA")) < 176)
        {
            AXLOGD("Micromon {} has 100 or less stamina.", name);
            problems = true;
        }
        if (at(monster, "PlatformPosition").isNull())
        {
            AXLOGD("Micromon {} doesn't have PlatformPosition coordinates.", name);
            problems = true;
        }
        else if (split(sv(at(monster, "PlatformPosition")), ",").size() != 2)
        {
            AXLOGD("Micromon {} more or less than 2 PlatformPosition coordinates.", name);
            problems = true;
        }
    }
    if (!problems)
        AXLOGD("NO MICROMON STAT PROBLEMS FOUND");
}

// PORT: -[GameData validateTrainerData]  @ 0x000cd3d0
// Development validator: only logs.
void GameData::validateTrainerData()
{
    bool problems = false;
    for (const auto& [trainer, value] : _trainerData)
    {
        const Value& partyValue = at(asMap(value), "Party");
        if (partyValue.isNull())
        {
            AXLOGD("Trainer {} has no party entry!", trainer);
            problems = true;
            continue;
        }
        const ValueVector& party = asList(partyValue);
        if (party.empty())
        {
            AXLOGD("Trainer {} has an empty party!", trainer);
            problems = true;
            continue;
        }
        for (size_t i = 0; i < party.size(); ++i)
        {
            const ValueMap& monster = asMap(party[i]);
            const Value& nameValue  = at(monster, "Name");
            if (nameValue.isNull())
            {
                AXLOGD("Trainer {} has a monster at index {} without name!", trainer, i);
                problems = true;
                continue;
            }
            std::string name = sv(nameValue);
            if (!hasKey(_mobimon, name))
            {
                AXLOGD("Trainer {} has an unidentified monster named {} (index {})", trainer, name, i);
                problems = true;
                continue;
            }
            if (iv(at(monster, "Level")) < 1)
            {
                AXLOGD("Trainer {} has a monster {} at index {} with level <= 0", trainer, name, i);
                problems = true;
                continue;
            }
            if (iv(at(monster, "Growth")) < 1)
            {
                AXLOGD("Trainer {} has a monster {} at index {} with growth <= 0", trainer, name, i);
                problems = true;
                continue;
            }
            const Value& passive = at(monster, "Passive");
            if (passive.isNull())
            {
                AXLOGD("Trainer {} has a monster {} at index {} with no passive skill entry", trainer, name, i);
                problems = true;
                continue;
            }
            if (!sv(passive).empty() && !hasKey(_passiveSkillsData, sv(passive)))
            {
                AXLOGD("Trainer {} has a monster {} at index {} with an unidentified passive skill named {}", trainer,
                       name, i, sv(passive));
                problems = true;
                continue;
            }
            const Value& skillsValue = at(monster, "Skills");
            if (skillsValue.isNull())
            {
                AXLOGD("Trainer {} has a monster {} at index {} with no active skills entry", trainer, name, i);
                problems = true;
                continue;
            }
            const ValueVector& skills = asList(skillsValue);
            if (skills.empty())
            {
                AXLOGD("Trainer {} has a monster {} at index {} with no active skills", trainer, name, i);
                problems = true;
                continue;
            }
            for (const auto& s : skills)
                if (!hasKey(_skillsData, sv(s)))
                {
                    AXLOGD("Trainer {} has a monster {} at index {} with an unidentified active skill named {}",
                           trainer, name, i, sv(s));
                    problems = true;
                }
        }
    }
    if (!problems)
        AXLOGD("NO TRAINER DATA PROBLEMS FOUND");
}

// PORT: -[GameData validateExamineEvents]  @ 0x000cd824
// Development validator: only logs.
void GameData::validateExamineEvents()
{
    bool problems = false;
    for (const auto& [key, value] : _actionsData)
    {
        for (size_t cut = 1; cut != 4; ++cut)
        {
            if (key.size() < cut || key.substr(0, key.size() - cut) != "Examine")
                continue;
            const ValueVector& actions = asList(value);
            for (const auto& a : actions)
            {
                const ValueMap& action = asMap(a);
                if (lowercase(sv(at(action, "Type"))) != "item" || sv(at(action, "Name")).empty())
                    continue;
                bool killed = false;
                for (const auto& other : actions)
                    if (lowercase(sv(at(asMap(other), "Type"))) == "killmeforever")
                    {
                        killed = true;
                        break;
                    }
                if (!killed)
                {
                    AXLOGD("EXAMINE - {} - GIVES ITEMS BUT IS NEVER KILLED!", key);
                    problems = true;
                }
            }
        }
    }
    if (!problems)
        AXLOGD("NO EXAMINE EVENTS PROBLEMS FOUND");
}

// PORT: -[GameData partyForTrainerNamed:]  @ 0x000cdb3c
ax::ValueVector GameData::partyForTrainerNamed(const std::string& named0)
{
    ValueVector result;
    const ValueVector party = asList(at(asMap(at(_trainerData, named0)), "Party"));
    int defeated            = timesDefeatedTrainer(named0);
    for (const auto& entry : party)
    {
        const ValueMap& monster = asMap(entry);
        std::string name        = sv(at(monster, "Name"));
        int level               = iv(at(monster, "Level"));
        int growth              = defeated + 1 + iv(at(monster, "Growth"));
        if (growth > 10)
            growth = 10;
        Value skills  = at(monster, "Skills");
        Value passive = at(monster, "Passive");
        int newLevel  = defeated * 2 + 2 + level;
        if (newLevel > 99)
            newLevel = 99;
        ValueMap data        = generateDataForMicromonWithLevelAndGrowthRate(name, newLevel, growth);
        data["Skills"]       = skills;
        data["PassiveSkill"] = passive;
        result.push_back(Value(std::move(data)));
    }
    return result;
}

// PORT: -[GameData frontPositionForMonster:]  @ 0x000cdd64
ax::Vec2 GameData::frontPositionForMonster(const std::string& monster0)
{
    auto parts = split(sv(at(asMap(at(_mobimon, monster0)), "BattlePosition")), ",");
    float x    = parts.size() > 2 ? (float)Value(parts[2]).asInt() : 0.0f;
    float y    = parts.size() > 3 ? (float)Value(parts[3]).asInt() : 0.0f;
    return Vec2(x, y);
}

// PORT: -[GameData skillsOfCategory:inArray:]  @ 0x000cde20
ax::ValueVector GameData::skillsOfCategoryInArray(const std::string& category0, const ax::ValueVector& array1)
{
    std::string category = lowercase(category0);
    ValueVector result;
    for (const auto& s : array1)
        if (lowercase(sv(at(asMap(at(_skillsData, sv(s))), "Category"))) == category)
            result.push_back(s);
    return result;
}

// PORT: -[GameData skillsOfCategories:inArray:]  @ 0x000cdf70
ax::ValueVector GameData::skillsOfCategoriesInArray(const ax::ValueVector& categories0, const ax::ValueVector& array1)
{
    ValueVector result;
    for (const auto& s : array1)
    {
        const Value& category = at(asMap(at(_skillsData, sv(s))), "Category");
        if (!category.isNull() && containsValue(categories0, category))
            result.push_back(s);
    }
    return result;
}

// PORT: -[GameData isSkill:ofCategory:]  @ 0x000ce0a4
bool GameData::isSkillOfCategory(const std::string& skill0, const std::string& category1)
{
    return lowercase(sv(at(asMap(at(_skillsData, skill0)), "Category"))) == lowercase(category1);
}

// PORT: -[GameData isSkill:ofACategoryIn:]  @ 0x000ce110
bool GameData::isSkillOfACategoryIn(const std::string& skill0, const ax::ValueVector& in1)
{
    const Value& category = at(asMap(at(_skillsData, skill0)), "Category");
    return !category.isNull() && containsValue(in1, category);
}

// PORT: -[GameData monster:hasSkillInSkillTree:]  @ 0x000ce160
// Unfinished in the original: always NO.
bool GameData::monsterHasSkillInSkillTree(const ax::ValueMap& monster0, const std::string& tree1)
{
    return false;
}

// PORT: -[GameData randomGrowthRateForWildMicromon]  @ 0x000ce164
int GameData::randomGrowthRateForWildMicromon()
{
    ValueVector pool;
    addNumbersWithValueInto(2, 1, pool);
    addNumbersWithValueInto(6, 2, pool);
    addNumbersWithValueInto(12, 3, pool);
    addNumbersWithValueInto(15, 4, pool);
    addNumbersWithValueInto(25, 5, pool);
    addNumbersWithValueInto(22, 6, pool);
    addNumbersWithValueInto(8, 7, pool);
    addNumbersWithValueInto(5, 8, pool);
    addNumbersWithValueInto(3, 9, pool);
    addNumbersWithValueInto(2, 10, pool);
    return iv(pool[randomUniform((uint32_t)pool.size())]);
}

// PORT: -[GameData showNowSaving]  @ 0x000ce264
void GameData::showNowSaving()
{
    if (GameData::sharedData()->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA4);
    auto* sprite = Sprite::create("NowSaving.png");
    if (GameData::sharedData()->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);
    if (!sprite)
        return;
    sprite->setAnchorPoint(Vec2(1.0f, 1.0f));
    Size ws = winSize();
    Size cs = sprite->getContentSize();
    sprite->setPosition(Vec2(ws.width + cs.width, ws.height - 40.0f));
    auto* move  = MoveBy::create(0.2f, Vec2(-cs.width, 0.0f));
    auto* delay = DelayTime::create(1.8f);
    auto* fade  = FadeOut::create(0.9f);
    auto* kill  = CallFuncN::create([this](Node* n) { killNode(n); });
    sprite->runAction(Sequence::create(move, delay, fade, kill, nullptr));
    if (auto* scene = Director::getInstance()->getRunningScene())
        scene->addChild(sprite, 100000);
}

// PORT: -[GameData killNode:]  @ 0x000ce55c
void GameData::killNode(ax::Node* node0)
{
    if (node0)
        node0->removeFromParentAndCleanup(true);
}

// PORT: -[GameData setPaddingForLabel:to:]  @ 0x000ce570
// Places each child of the label `to` points to the right of the previous one
// (keeping its y).
void GameData::setPaddingForLabelTo(ax::Node* label0, float to1)
{
    if (!label0)
        return;
    auto& children = label0->getChildren();
    if (children.size() < 2)
        return;
    Node* previous = children.at(0);
    for (size_t i = 1; i < children.size(); ++i)
    {
        Node* child = children.at(i);
        float x     = (previous ? previous->getPositionX() : 0.0f) + to1;
        child->setPosition(Vec2(x, child->getPositionY()));
        previous = child;
    }
}

// PORT: -[GameData checkLanguage]  @ 0x000ce690
void GameData::checkLanguage()
{
    _currentLanguage = Application::getInstance()->getCurrentLanguage() == LanguageType::JAPANESE ? 1 : 0;
}

// PORT: -[GameData createEncryptionPassword]  @ 0x000ce708
void GameData::createEncryptionPassword()
{
    std::string path = documentsPath("config");
    if (FileUtils::getInstance()->isFileExist(path))
        return;
    ValueMap config;
    for (int i = 0; i != 200; ++i)
        config[std::to_string(i)] = Value((int)randomUniform(200));
    writeMapAtomically(config, path);
}

// PORT: -[GameData getEncryptionPassword]  @ 0x000ce83c
// Returns "" where the original returned nil (never: it exits instead).
std::string GameData::getEncryptionPassword()
{
    std::string path = documentsPath("config");
    if (!FileUtils::getInstance()->isFileExist(path))
    {
        AXLOGE("GameData: INCONSISTENCY: CONFIG FILE NOT FOUND.");
        std::exit(1);
    }
    ValueMap config = FileUtils::getInstance()->getValueMapFromFile(path);
    int sum         = 0;
    for (int i = 0; i != 25; ++i)
    {
        int first = iv(at(config, std::to_string(i)));
        sum += iv(at(config, std::to_string(first)));
    }
    return nsformat("x%dx%dx%dx", sum, sum, sum);
}

namespace
{
// Resident memory in bytes (task_info resident_size in the original).
bool residentMemory(uint64_t& bytes)
{
    std::ifstream statm("/proc/self/statm");
    uint64_t size = 0, resident = 0;
    if (!(statm >> size >> resident))
        return false;
    bytes = resident * (uint64_t)sysconf(_SC_PAGESIZE);
    return true;
}
uint32_t s_lastMemory    = 0;
uint32_t s_highestMemory = 0;
uint32_t s_lastHighest   = 0;
}  // namespace

// PORT: -[GameData reportMemoryUsage]  @ 0x000ceb20
void GameData::reportMemoryUsage()
{
    uint64_t bytes = 0;
    if (residentMemory(bytes))
    {
        uint32_t resident = (uint32_t)bytes;
        if (s_highestMemory < resident)
            s_highestMemory = resident;
        AXLOGD("Memory usage: {}MB (Diff: {}MB)  :   Highest: {}MB ({}MB)", resident >> 20,
               ((int)resident - (int)s_lastMemory) >> 20, s_highestMemory >> 20,
               ((int)s_highestMemory - (int)s_lastHighest) >> 20);
        s_lastMemory = resident;
    }
    else
    {
        AXLOGD("Error reading memory usage");
    }
    s_lastHighest = s_highestMemory;
}

// PORT: -[GameData getMemoryUsage]  @ 0x000cebdc
int GameData::getMemoryUsage()
{
    uint64_t bytes = 0;
    if (!residentMemory(bytes))
        return 0;
    return (int)((uint32_t)bytes >> 20);
}

// PORT: -[GameData shouldUseAnotherFormatForLowQualityMapFile:]  @ 0x000cec0c
bool GameData::shouldUseAnotherFormatForLowQualityMapFile(const std::string& file0)
{
    static const ValueVector maps = stringsToValues({
        "interior_navia_6.tmx",     "interior_navia_5.tmx",     "interior_navia_4.tmx",     "interior_navia_3.tmx",
        "interior_navia_2.tmx",     "interior_navia_1.tmx",     "shop_navia_1.tmx",         "interior_navia_1.tmx",
        "interior_magma_2.tmx",     "interior_magma_4.tmx",     "town_mineralia_2.tmx",     "interior_aera_2.tmx",
        "interior_aera_1.tmx",      "shop_aera_1.tmx",          "interior_mineralia_4.tmx", "interior_mineralia_3.tmx",
        "interior_mineralia_2.tmx", "interior_mineralia_1.tmx", "town_mineralia_1.tmx",     "town_mineralia_2.tmx",
        "town_mineralia_3.tmx",     "minisite_growtown.tmx",    "world_mineralia_4.tmx",    "safari_mineralia.tmx",
        "town_navia_2.tmx",         "shop_magma_1.tmx",         "shop_mineralia_1.tmx",     "route_6_3.tmx",
    });
    return containsString(maps, lowercase(file0));
}

// PORT: -[GameData setMenu:toEnabledValue:]  @ 0x000ceda0
void GameData::setMenuToEnabledValue(ax::Menu* menu0, bool value1)
{
    if (!menu0)
        return;
    for (auto* child : menu0->getChildren())
        if (auto* item = dynamic_cast<MenuItem*>(child))
            item->setEnabled(value1);
}

// PORT: -[GameData canVibrate]  @ 0x000cee6c
bool GameData::canVibrate()
{
    return bv(at(_playerData, "Vibration"));
}

// PORT: -[GameData averagePartyLevel]  @ 0x000ceeac
// Quirk kept: the level sum starts at 1, not 0.
int GameData::averagePartyLevel()
{
    const ValueVector& party = asList(at(_playerData, "PlayerMobimon"));
    if (party.empty())
        return 1;
    int sum = 1;
    for (const auto& m : party)
        sum += iv(at(statsOf(asMap(m)), "LEVEL"));
    int average = (int)((float)sum / (float)party.size());
    if (average < 1)
        average = 1;
    if (average > 99)
        average = 99;
    return average;
}

// PORT: -[GameData defeatedTrainer:]  @ 0x000ceffc
void GameData::defeatedTrainer(const std::string& trainer0)
{
    auto* profiles = pmap(_playerData, "TrainerProfiles");
    if (!profiles || !hasKey(*profiles, trainer0))
        return;
    int defeated = timesDefeatedTrainer(trainer0);
    if (auto* profile = pmap(*profiles, trainer0))
    {
        (*profile)["Defeated"] = Value(defeated + 1);
        (*profile)["Timer"]    = Value(300);
    }
}

// PORT: -[GameData updateTrainerTimers]  @ 0x000cf134
void GameData::updateTrainerTimers()
{
    auto* profiles = pmap(_playerData, "TrainerProfiles");
    if (!profiles || profiles->empty())
        return;
    bool changed = false;
    for (auto& [trainer, value] : *profiles)
    {
        auto* profile = pmap(value);
        if (!profile)
            continue;
        int defeated = iv(at(*profile, "Defeated"));
        int timer    = iv(at(*profile, "Timer"));
        if (defeated < 5 && timer > 0)
        {
            (*profile)["Timer"] = Value(timer - 1);
            if (timer < 2)
            {
                _switches[trainer] = Value("NO");
                changed            = true;
            }
        }
    }
    if (changed)
    {
        auto* scene = Director::getInstance()->getRunningScene();
        if (scene && !scene->getChildren().empty())
            if (auto* game = dynamic_cast<Game*>(scene->getChildren().at(0)))
                game->createIcons();
    }
}

// PORT: -[GameData timesDefeatedTrainer:]  @ 0x000cf384
int GameData::timesDefeatedTrainer(const std::string& trainer0)
{
    const ValueMap& profiles = asMap(at(_playerData, "TrainerProfiles"));
    if (!hasKey(profiles, trainer0))
        return 0;
    return iv(at(asMap(at(profiles, trainer0)), "Defeated"));
}

// PORT: -[GameData encodeString:times:]  @ 0x000cf42c
// Each round: base64, wrapped in two random 2-digit numbers (10..99).
std::string GameData::encodeStringTimes(const std::string& string0, int times1)
{
    std::string s = string0;
    for (; times1 > 0; --times1)
    {
        uint32_t a = randomUniform(90);
        uint32_t b = randomUniform(90);
        s          = nsformat("%d%@%d", (int)a + 10, utils::base64Encode(s.data(), s.size()), (int)b + 10);
    }
    return s;
}

// PORT: -[GameData decodeString:times:]  @ 0x000cf4c0
std::string GameData::decodeStringTimes(const std::string& string0, int times1)
{
    std::string s = string0;
    for (; times1 > 0; --times1)
    {
        s         = s.size() >= 4 ? s.substr(2, s.size() - 4) : std::string();
        auto data = utils::base64Decode(s);
        s.assign(reinterpret_cast<const char*>(data.data()), data.size());
    }
    return s;
}

// PORT: -[GameData untaintPlayerData:withTaintingLevel:]  @ 0x000cf53c
void GameData::untaintPlayerDataWithTaintingLevel(ax::ValueMap& data0, int level1)
{
    std::string goldString    = sv(at(data0, "Gold"));
    std::string specialString = sv(at(data0, "SpecialGold"));
    int goldValue             = Value(decodeStringTimes(goldString, level1)).asInt();
    int specialValue          = Value(decodeStringTimes(specialString, level1)).asInt();
    data0["Gold"]             = Value(goldValue);
    data0["SpecialGold"]      = Value(specialValue);
}

// PORT: -[GameData taintPlayerData:withTaintingLevel:]  @ 0x000cf630
void GameData::taintPlayerDataWithTaintingLevel(ax::ValueMap& data0, int level1)
{
    std::string goldString    = encodeStringTimes(nsformat("%d", gold()), level1);
    std::string diamondString = encodeStringTimes(nsformat("%d", diamonds()), level1);
    data0["Gold"]             = Value(goldString);
    data0["SpecialGold"]      = Value(diamondString);
    ValueVector goldPieces    = piecesToValues(Treasure::sharedTreasure()->getGoldPieces());
    ValueVector diamondPieces = piecesToValues(Treasure::sharedTreasure()->getDiamondPieces());
    // [array setObject:atIndex:]: replaces the piece (appends at the end).
    auto setPiece = [](ValueVector* pieces, size_t i, const std::string& s) {
        if (!pieces)
            return;
        if (i < pieces->size())
            (*pieces)[i] = Value(s);
        else if (i == pieces->size())
            pieces->push_back(Value(s));
    };
    for (size_t i = 0; i < goldPieces.size(); ++i)
        setPiece(pvec(data0, "gg"), i, encodeStringTimes(nsformat("%f", fv(goldPieces[i])), level1));
    for (size_t i = 0; i < diamondPieces.size(); ++i)
        setPiece(pvec(data0, "dd"), i, encodeStringTimes(nsformat("%f", fv(diamondPieces[i])), level1));
}

// PORT: -[GameData diamondPriceForMicromon:]  @ 0x000cf8e0
int GameData::diamondPriceForMicromon(const std::string& micromon0)
{
    std::string category = lowercase(categoryForMicromon(micromon0));
    if (category == "a")
        return 100;
    if (category == "b")
        return 200;
    if (category == "c")
        return 300;
    if (category == "d")
        return 400;
    if (category == "e")
        return 500;
    if (category == "f")
        return 600;
    return category == "g" ? 700 : 100;
}

// PORT: -[GameData corrections]  @ 0x000cf9e4
int GameData::corrections()
{
    return iv(at(_playerData, "Corrections"));
}

// PORT: -[GameData addCorrection]  @ 0x000cfa24
void GameData::addCorrection()
{
    _playerData["Corrections"] = Value(corrections() + 1);
}

// PORT: -[GameData requestReview]  @ 0x000cfa88
// The original showed a UIAlertView ("Are you enjoying the game?") leading to
// the App Store rating page. Store rating prompts are dropped in the port (no
// App Store); only the dialog state is reset.
void GameData::requestReview()
{
    _reviewStage = 0;
}

// PORT: -[GameData alertView:clickedButtonAtIndex:]  @ 0x000cfb28
// Button handler of the App Store rating alerts (dropped, see requestReview).
// The stage logic is kept; the follow-up alerts and the iTunes link are not.
void GameData::alertViewClickedButtonAtIndex(ax::Object* view0, int index1)
{
    if (_reviewStage == 1)
        return;  // index != 0 opened the iTunes page; then "Thanks!" alert
    if (_reviewStage != 0)
        return;
    if (index1 != 0)
        _reviewStage = 1;  // then "Review Micromon!" alert
}

// PORT: -[GameData alertViewCancel:]  @ 0x000cfca8
void GameData::alertViewCancel(ax::Object* cancel0) {}

// PORT: -[GameData healAnimation]  @ 0x000cfcac
ax::Sprite* GameData::healAnimation()
{
    auto* sprite = spriteWithFrameName("HealAnimation_1.png");
    if (!sprite)
        return nullptr;
    auto* animation = Animation::createWithSpriteFrames(GameData::sharedData()->getHealAnimationFrames(), 0.03f);
    animation->setRestoreOriginalFrame(false);
    sprite->runAction(Animate::create(animation));
    auto* delay = DelayTime::create(0.9f);
    auto* fade  = FadeTo::create(0.03f, 0);
    auto* kill  = CallFuncN::create([this](Node* n) { killNode(n); });
    sprite->runAction(Sequence::create(delay, fade, kill, nullptr));
    return sprite;
}

// PORT: -[GameData useColorForItem:]  @ 0x000cfe1c
ax::Color3B GameData::useColorForItem(const std::string& item0)
{
    const ValueMap& item = asMap(at(_itemsData, item0));
    if (!hasKey(item, "UseColor"))
        return Color3B(255, 255, 255);
    auto parts = split(sv(at(item, "UseColor")), ",");
    auto part  = [&](size_t i) { return i < parts.size() ? (uint8_t)Value(parts[i]).asInt() : (uint8_t)0; };
    return Color3B(part(0), part(1), part(2));
}

// PORT: -[GameData loadGameSounds]  @ 0x000cff14
// Anti-piracy/jailbreak check (Info.plist "SignerIdentity" key, /bin/bash
// presence). Neither exists on Android, so it answers NO.
bool GameData::loadGameSounds()
{
    if (!weather())
        return false;
    return false;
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
// Like the original, the instance is published by +alloc before -init runs, so
// code called from init that asks for sharedData gets the same object.
GameData* GameData::sharedData()
{
    if (!s_sharedData)
    {
        GameData* g = alloc();
        g->init();
    }
    return s_sharedData;  // lives for the whole run, like the ObjC singleton
}

// PORT: +[GameData base64forData:]  @ 0x000ce9d8
std::string GameData::base64forData(const std::string& data0)
{
    static const char table[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/=";
    const int length          = (int)data0.size();
    std::string out(((length + 2) / 3) * 4, '\0');
    for (int i = 0; i < length; i += 3)
    {
        uint32_t value = 0;
        for (int j = i; j < i + 3; ++j)
        {
            value <<= 8;
            if (j < length)
                value |= (uint8_t)data0[j];
        }
        int index      = (i / 3) * 4;
        out[index + 0] = table[(value >> 18) & 0x3F];
        out[index + 1] = table[(value >> 12) & 0x3F];
        out[index + 2] = (i + 1 < length) ? table[(value >> 6) & 0x3F] : '=';
        out[index + 3] = (i + 2 < length) ? table[value & 0x3F] : '=';
    }
    return out;
}

// PORT: +[GameData alloc]  @ 0x000d00fc
GameData* GameData::alloc()
{
    s_sharedData = new GameData();
    return s_sharedData;
}

}  // namespace mm
