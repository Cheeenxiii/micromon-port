#include "game/OnlineBattleManager.h"

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <mutex>

#include "core/ObjC.h"
#include "game/All.h"
#include "game/GKNexus.h"

using namespace ax;

namespace mm
{
namespace
{
OnlineBattleManager* sharedSingleton = nullptr;  // __sharedOnlineBattleManagerSingleton

// The original sends its data through GKMatch as NSKeyedArchiver archives that hold one object under a key
// ("Message" for the battle messages, "EnemyPlayerData" for the player's data). The port archives a dictionary
// with that one key in a simple text format instead:
//   n                        nil
//   b0 | b1                  boolean
//   i<number>;               integer
//   d<number>;               floating point number
//   s<length>:<bytes>        string
//   v<count>;<value>...      array
//   m<count>;(s...<value>)...  dictionary, keys are strings
void encodeValue(std::string& out, const Value& v)
{
    char buffer[40];
    switch (v.getType())
    {
    case Value::Type::BOOLEAN:
        out += v.asBool() ? "b1" : "b0";
        break;
    case Value::Type::INTEGER:
        out += 'i' + std::to_string(v.asInt64()) + ';';
        break;
    case Value::Type::FLOAT:
    case Value::Type::DOUBLE:
        std::snprintf(buffer, sizeof(buffer), "%.17g", v.asDouble());
        out += 'd';
        out += buffer;
        out += ';';
        break;
    case Value::Type::STRING:
    {
        const std::string& s = v.asString();
        out += 's' + std::to_string(s.size()) + ':' + s;
        break;
    }
    case Value::Type::VECTOR:
    {
        const ValueVector& list = v.asValueVector();
        out += 'v' + std::to_string(list.size()) + ';';
        for (const Value& item : list)
            encodeValue(out, item);
        break;
    }
    case Value::Type::MAP:
    {
        const ValueMap& map = v.asValueMap();
        out += 'm' + std::to_string(map.size()) + ';';
        for (const auto& [key, item] : map)
        {
            out += 's' + std::to_string(key.size()) + ':' + key;
            encodeValue(out, item);
        }
        break;
    }
    default:
        out += 'n';
        break;
    }
}

bool readNumber(const std::string& in, size_t& pos, std::string& number)
{
    const size_t end = in.find(';', pos);
    if (end == std::string::npos)
        return false;
    number = in.substr(pos, end - pos);
    pos    = end + 1;
    return true;
}

bool readString(const std::string& in, size_t& pos, std::string& s)
{
    const size_t colon = in.find(':', pos);
    if (colon == std::string::npos)
        return false;
    const size_t length = std::strtoull(in.c_str() + pos, nullptr, 10);
    if (colon + 1 + length > in.size())
        return false;
    s   = in.substr(colon + 1, length);
    pos = colon + 1 + length;
    return true;
}

bool decodeValue(const std::string& in, size_t& pos, Value& out, int depth = 0)
{
    if (pos >= in.size() || depth > 64)
        return false;
    const char tag = in[pos++];
    std::string text;
    switch (tag)
    {
    case 'n':
        out = Value();
        return true;
    case 'b':
        if (pos >= in.size())
            return false;
        out = Value(in[pos++] == '1');
        return true;
    case 'i':
    {
        if (!readNumber(in, pos, text))
            return false;
        const int64_t number = std::strtoll(text.c_str(), nullptr, 10);
        out                  = number == static_cast<int>(number) ? Value(static_cast<int>(number)) : Value(number);
        return true;
    }
    case 'd':
        if (!readNumber(in, pos, text))
            return false;
        out = Value(std::strtod(text.c_str(), nullptr));
        return true;
    case 's':
        if (!readString(in, pos, text))
            return false;
        out = Value(text);
        return true;
    case 'v':
    {
        if (!readNumber(in, pos, text))
            return false;
        const size_t count = std::strtoull(text.c_str(), nullptr, 10);
        ValueVector list;
        for (size_t i = 0; i < count; ++i)
        {
            Value item;
            if (!decodeValue(in, pos, item, depth + 1))
                return false;
            list.push_back(std::move(item));
        }
        out = Value(std::move(list));
        return true;
    }
    case 'm':
    {
        if (!readNumber(in, pos, text))
            return false;
        const size_t count = std::strtoull(text.c_str(), nullptr, 10);
        ValueMap map;
        for (size_t i = 0; i < count; ++i)
        {
            std::string key;
            Value item;
            if (pos >= in.size() || in[pos++] != 's' || !readString(in, pos, key) ||
                !decodeValue(in, pos, item, depth + 1))
                return false;
            map[key] = std::move(item);
        }
        out = Value(std::move(map));
        return true;
    }
    default:
        return false;
    }
}
}  // namespace

// PORT: -[OnlineBattleManager init]  @ 0x00177ec8
bool OnlineBattleManager::init()
{
    reset();
    _processedTimestamps.clear();
    _processedRandomIdentities.clear();
    return true;
}

// PORT: -[OnlineBattleManager reset]  @ 0x00177f68
void OnlineBattleManager::reset()
{
    setAmIReadyForBattle(false);
    setIsEnemyReadyForBattle(false);
    setLocalPlayerData({});
    setEnemyPlayerData({});
    setEnemyGotFirstTurn(false);
    setIsMultiplayerBattle(false);
    setMyAlias("");
    setEnemyAlias("");
    setEnemyPlayerID("");
    setEnemyAvatarFile("");
    setMyBattlePoints(0);
    setEnemyBattlePoints(0);
    setMyBattles(0);
    setEnemyBattles(0);
    setMyVictories(0);
    setEnemyVictories(0);
    setIsEnemyAFriend(false);
    setIsLocalPlayerDisconnected(false);
    setIsEnemyPlayerDisconnected(false);
    setIsMatchHost(false);
    setCameFromBackground(false);
    clearProcessedMessageHistory();
}

// PORT: -[OnlineBattleManager clearProcessedMessageHistory]  @ 0x00178128
void OnlineBattleManager::clearProcessedMessageHistory()
{
    _processedTimestamps.clear();
    _processedRandomIdentities.clear();
}

// PORT: -[OnlineBattleManager isMessageProcessed:]  @ 0x00178168
// A message counts as already processed when its timestamp was seen before and the random identity
// stored for the first such timestamp matches.
bool OnlineBattleManager::isMessageProcessed(const ax::ValueMap& processed0)
{
    const Value& timestamp = at(processed0, "TimeStamp");
    const Value& identity  = at(processed0, "RandomIdentity");
    for (size_t i = 0; i < _processedTimestamps.size(); ++i)
    {
        if (_processedTimestamps[i] != timestamp)
            continue;
        return i < _processedRandomIdentities.size() && identity.getType() != Value::Type::NONE &&
               _processedRandomIdentities[i] == identity;
    }
    return false;
}

// PORT: -[OnlineBattleManager addProcessedMessage:]  @ 0x00178248
// Only the last 100 messages are remembered: the history is cleared when it is full.
void OnlineBattleManager::addProcessedMessage(const ax::ValueMap& message0)
{
    const size_t timestamps = _processedTimestamps.size();
    const size_t identities = _processedRandomIdentities.size();
    if (timestamps != identities || timestamps >= 101)
    {
        // (TFLog "ERROR: processedTimestamps has %d elements whereas processedRandomIdentities has %d" dropped)
        clearProcessedMessageHistory();
    }
    _processedTimestamps.push_back(at(message0, "TimeStamp"));
    _processedRandomIdentities.push_back(at(message0, "RandomIdentity"));
}

namespace
{
// Refills HP and EP of every Micromon of the party in a player's data.
void refillParty(ValueMap& playerData)
{
    auto party = playerData.find("PlayerMobimon");
    if (party == playerData.end() || party->second.getType() != Value::Type::VECTOR)
        return;
    for (Value& micromon : party->second.asValueVector())
    {
        if (micromon.getType() != Value::Type::MAP)
            continue;
        auto stats = micromon.asValueMap().find("Stats");
        if (stats == micromon.asValueMap().end() || stats->second.getType() != Value::Type::MAP)
            continue;
        ValueMap& values = stats->second.asValueMap();
        values["HP"]     = Value(objc::intValue(at(values, "MAXHP")));
        values["EP"]     = Value(objc::intValue(at(values, "MAXEP")));
    }
}
}  // namespace

// PORT: -[OnlineBattleManager recoverPartyFor:]  @ 0x00178350
// Refills HP and EP of every Micromon of the player's party before the battle. The local player's data is the
// player's own data object in the original, so this refills the party the battle then fights with too.
void OnlineBattleManager::recoverPartyFor(int for0)
{
    refillParty(playerDataFor(for0));
    if (for0 == 0)
        refillParty(GameData::sharedData()->playerData());
}

// PORT: -[OnlineBattleManager playerDataFor:]  @ 0x00178508
ax::ValueMap& OnlineBattleManager::playerDataFor(int for0)
{
    return for0 == 0 ? _localPlayerData : _enemyPlayerData;
}

// PORT: -[OnlineBattleManager match:shouldReinvitePlayer:]  @ 0x0017852c
// A player who left the match is never invited back.
bool OnlineBattleManager::matchShouldReinvitePlayer(gamekit::Match* match0, const std::string& player1)
{
    // (TFLog "SHOULD REINVITE PLAYER id (%@) - my ID is (%@)" dropped)
    return false;
}

// PORT: -[OnlineBattleManager sendMessage:]  @ 0x00178598
// Stamps the message with the time and a random number, so the other side can drop duplicates, and sends it
// to the other player. Returns whether the data was sent.
bool OnlineBattleManager::sendMessage(const ax::ValueMap& message0)
{
    ValueMap message = message0;
    const auto now =
        std::chrono::duration_cast<std::chrono::duration<double>>(std::chrono::system_clock::now().time_since_epoch())
            .count();
    message["TimeStamp"]      = Value(static_cast<int>(now));
    message["RandomIdentity"] = Value(static_cast<int>(randomUniform(1000)));

    const std::string data = archiveObject(Value(message), "Message");

    // Without a match (no connection) sending fails without an error object.
    gamekit::Match* match = GKNexus::sharedNexus()->currentMatch();
    bool sent             = false;
    if (match)
    {
        sent = match->sendDataToAllPlayers(data, 0) == nullptr;
        match->setDelegate(this);
    }
    // (TFLog "Sending %@" and "Sending data error: %@" dropped)
    return sent;
}

// PORT: -[OnlineBattleManager interpretMessage:]  @ 0x001787d0
// Acts on a message from the other player. The host answers BattleReady with HostTurnManagerLoaded
// (who goes first) and the other side answers that with NonHostBegunBattle.
void OnlineBattleManager::interpretMessage(const ax::ValueMap& message0)
{
    const ValueMap message = message0;
    if (isMessageProcessed(message))
    {
        // (TFLog "DUPLICATED MESSAGE: %@" dropped)
        return;
    }
    addProcessedMessage(message);

    PROBattleScene* scene = _scene;
    if (scene)
        scene->unschedule("enemyTakingTooLong");

    const std::string type = objc::str(at(message, "Type"));

    if (type == "BattleReady")
    {
        if (!scene || scene->leavingBattle())
            return;
        // (TFLog "XX Got BattleReady" dropped)
        if (isEnemyReadyForBattle())
            return;
        setIsEnemyReadyForBattle(true);
        if (!isMatchHost())
        {
            // (TFLog "XX I am NOT the match host" dropped)
            return;
        }
        // (TFLog "XX I am the match host" dropped)
        scene->beginBattle();
        const bool goesFirst = scene->getTurnManager()->gotFirstTurnFromMultiplayer();
        sendMessage({{"Type", Value("HostTurnManagerLoaded")}, {"HostGoesFirst", Value(goesFirst)}});
    }
    else if (type == "HostTurnManagerLoaded")
    {
        if (!scene || scene->leavingBattle())
            return;
        const bool hostGoesFirst = objc::boolValue(at(message, "HostGoesFirst"));
        setEnemyGotFirstTurn(hostGoesFirst);
        scene->beginBattle();
        scene->loadBattleMenu();
        scene->loadStaminaBar();
        if (hostGoesFirst)
        {
            scene->getBattleMenu()->setVisible(false);
            scene->hideStamina();
        }
        sendMessage({{"Type", Value("NonHostBegunBattle")}});
    }
    else if (type == "NonHostBegunBattle")
    {
        if (!scene || scene->leavingBattle())
            return;
        scene->loadBattleMenu();
        scene->loadStaminaBar();
        scene->schedule([scene](float) { scene->executeTurn(); }, 1.5f, "executeTurn");
    }
    else if (type == "ExecuteSkill")
    {
        if (!scene || scene->leavingBattle())
            return;
        scene->executeSkillNamedFromWithPrecalculatedData(
            objc::str(at(message, "Skill")), objc::str(at(message, "Whom")), asMap(at(message, "PrecalculatedData")));
    }
    else if (type == "ExecuteSkillWithoutPrecalculatedData")
    {
        if (!scene || scene->leavingBattle())
            return;
        // The original passes a nil dictionary.
        scene->executeSkillNamedFromWithPrecalculatedData(objc::str(at(message, "Skill")),
                                                          objc::str(at(message, "Whom")), ValueMap());
    }
    else if (type == "InterpretSkill")
    {
        if (!scene || scene->leavingBattle())
            return;
        scene->interpretSkillFromToCalledWithPrecalculatedData(
            objc::str(at(message, "User")), objc::str(at(message, "Target")), objc::str(at(message, "Skill")),
            asMap(at(message, "PrecalculatedData")));
    }
    else if (type == "InflictStatusEffect")
    {
        if (!scene || scene->leavingBattle())
            return;
        if (PROBattleMonster* target = scene->monsterForDirection(objc::str(at(message, "Target"))))
        {
            target->receiveStatusEffectWithDurationAndIgnoreIfMultiplayer(
                objc::str(at(message, "Effect")), objc::intValue(at(message, "Duration")), false);
        }
    }
    else if (type == "SetBuffer")
    {
        if (!scene || scene->leavingBattle())
            return;
        scene->setBufferFromMultiplayerHostForMonsterWithValue(
            objc::str(at(message, "Buffer")), objc::str(at(message, "Target")), objc::intValue(at(message, "Value")));
    }
    else if (type == "ForceChangeMicromon")
    {
        if (!scene || scene->leavingBattle())
            return;
        scene->forceMicromonChange();
    }
    else if (type == "ReplaceFrontMonsterWithIndex")
    {
        if (!scene || scene->leavingBattle())
            return;
        scene->removeOnlineTimer();
        scene->replaceFrontMonsterWithFrontPartyIndex(objc::intValue(at(message, "Index")));
    }
    else if (type == "InterpretStatusEffectsForMonster")
    {
        if (!scene || scene->leavingBattle())
            return;
        scene->interpretStatusEffectsForMonsterWithPrecalculatedData(objc::str(at(message, "Which")),
                                                                     asMap(at(message, "PrecalculatedData")));
    }
    else if (type == "SpendTurn")
    {
        if (!scene || scene->leavingBattle())
            return;
        PROBattleTurnManager* turnManager = scene->getTurnManager();
        turnManager->schedule([turnManager](float) { turnManager->spendTurn(); }, 0.6f, "spendTurn");
        scene->schedule([scene](float) { scene->executeTurn(); }, 1.1f, "executeTurn");
        scene->getBattleMenu()->runFailed();
    }
    else if (type == "UpdateChanceToReboot")
    {
        if (!scene || scene->leavingBattle())
            return;
        scene->updateChanceToReboot(objc::intValue(at(message, "Value")));
    }
    else if (type == "TimeOut")
    {
        if (!scene || scene->leavingBattle())
            return;
        scene->removeOnlineTimer();
        scene->onlineTimeOut();
    }
}

// PORT: -[OnlineBattleManager localPlayerDisconnected]  @ 0x00179338
void OnlineBattleManager::localPlayerDisconnected()
{
    if (!_scene || _scene->leavingBattle())
        return;
    _scene->multiplayerLocalPlayerDisconnected();
    setIsLocalPlayerDisconnected(true);
}

// PORT: -[OnlineBattleManager enemyPlayerDisconnected]  @ 0x001793a8
void OnlineBattleManager::enemyPlayerDisconnected()
{
    if (!_scene || _scene->leavingBattle())
        return;
    _scene->multiplayerEnemyPlayerDisconnected();
    setIsEnemyPlayerDisconnected(true);
}

// PORT: -[OnlineBattleManager returnedFromBackground]  @ 0x00179418
// Coming back to the game during an online battle drops the match: the other player has long moved on.
void OnlineBattleManager::returnedFromBackground()
{
    // (TFLog "PPPP1" dropped)
    if (GameData::sharedData()->gameState() == 2 && !cameFromBackground())
    {
        // (TFLog "PPPP2" dropped)
        setCameFromBackground(true);
        if (gamekit::Match* match = GKNexus::sharedNexus()->currentMatch())
        {
            match->setDelegate(nullptr);
            match->disconnect();
        }
        localPlayerDisconnected();
    }
}

// PORT: -[OnlineBattleManager match:didReceiveData:fromPlayer:]  @ 0x0017953c
void OnlineBattleManager::matchDidReceiveDataFromPlayer(gamekit::Match* match0,
                                                        const std::string& data1,
                                                        const std::string& player2)
{
    Value message;
    // The original would pass nil on to interpretMessage: and fail adding it to the history.
    if (!unarchiveObject(data1, "Message", message) || message.getType() != Value::Type::MAP)
        return;
    // (TFLog "RECEIVED MESSAGE: %@" dropped)
    interpretMessage(message.asValueMap());
}

// PORT: -[OnlineBattleManager match:player:didChangeState:]  @ 0x00179610
// A player who disconnects ends the battle for the other side. Without an internet connection the
// local player is the one who lost it.
void OnlineBattleManager::matchPlayerDidChangeState(gamekit::Match* match0, const std::string& player1, int state2)
{
    if (state2 == 0)
    {
        // (TFLog "Player ID (%@) changed state to: %d (Unknown)" dropped)
        return;
    }
    if (state2 != 2)
    {
        if (state2 == 1)
        {
            // (TFLog "Player ID (%@) changed state to: %d (Connected)" dropped)
        }
        return;
    }
    if (GameData::sharedData()->gameState() != 2)
        return;
    if (isLocalPlayerDisconnected() || isEnemyPlayerDisconnected())
        return;
    if (GameData::sharedData()->connectedToInternet() &&
        GKNexus::sharedNexus()->getLocalPlayer()->playerID() != player1)
    {
        enemyPlayerDisconnected();
        return;
    }
    localPlayerDisconnected();
}

// PORT: -[OnlineBattleManager match:didFailWithError:]  @ 0x00179778
void OnlineBattleManager::matchDidFailWithError(gamekit::Match* match0, offline::Error* error1)
{
    // (TFLog "Match failure with error:\n%@" dropped)
}

// PORT: -[OnlineBattleManager currentMatch]  @ 0x0017979c
gamekit::Match* OnlineBattleManager::currentMatch()
{
    return GKNexus::sharedNexus()->currentMatch();
}

std::string OnlineBattleManager::archiveObject(const ax::Value& object0, const std::string& key1)
{
    std::string data;
    encodeValue(data, Value(ValueMap{{key1, object0}}));
    return data;
}

bool OnlineBattleManager::unarchiveObject(const std::string& data0, const std::string& key1, ax::Value& object2)
{
    size_t pos = 0;
    Value archive;
    if (!decodeValue(data0, pos, archive) || archive.getType() != Value::Type::MAP)
        return false;
    const ValueMap& map = archive.asValueMap();
    auto it             = map.find(key1);
    if (it == map.end())
        return false;
    object2 = it->second;
    return true;
}

// PORT: +[OnlineBattleManager sharedManager]  @ 0x00179834
OnlineBattleManager* OnlineBattleManager::sharedManager()
{
    static std::recursive_mutex lock;
    std::lock_guard<std::recursive_mutex> guard(lock);
    if (!sharedSingleton)
    {
        alloc()->init();
    }
    return sharedSingleton;
}

// PORT: +[OnlineBattleManager alloc]  @ 0x00179934
// Every allocation becomes the shared instance.
OnlineBattleManager* OnlineBattleManager::alloc()
{
    sharedSingleton = new OnlineBattleManager();
    return sharedSingleton;
}

}  // namespace mm
