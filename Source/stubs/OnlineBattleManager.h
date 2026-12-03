#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class OnlineBattleManager : public ax::Object
{
public:
    OnlineBattleManager()           = default;
    ~OnlineBattleManager() override = default;

    bool init();                                             // -[OnlineBattleManager init]
    void reset();                                            // -[OnlineBattleManager reset]
    void clearProcessedMessageHistory();                     // -[OnlineBattleManager clearProcessedMessageHistory]
    bool isMessageProcessed(const std::string& processed0);  // -[OnlineBattleManager isMessageProcessed:]
    void addProcessedMessage(const std::string& message0);   // -[OnlineBattleManager addProcessedMessage:]
    void recoverPartyFor(int for0);                          // -[OnlineBattleManager recoverPartyFor:]
    ax::ValueMap playerDataFor(int for0);                    // -[OnlineBattleManager playerDataFor:]
    bool matchShouldReinvitePlayer(ax::Object* match0,
                                   ax::Object* player1);  // -[OnlineBattleManager match:shouldReinvitePlayer:]
    bool sendMessage(const std::string& message0);        // -[OnlineBattleManager sendMessage:]
    void interpretMessage(const std::string& message0);   // -[OnlineBattleManager interpretMessage:]
    void localPlayerDisconnected();                       // -[OnlineBattleManager localPlayerDisconnected]
    void enemyPlayerDisconnected();                       // -[OnlineBattleManager enemyPlayerDisconnected]
    void returnedFromBackground();                        // -[OnlineBattleManager returnedFromBackground]
    void matchDidReceiveDataFromPlayer(ax::Object* match0,
                                       const ax::ValueMap& data1,
                                       ax::Object* player2);  // -[OnlineBattleManager match:didReceiveData:fromPlayer:]
    void matchPlayerDidChangeState(ax::Object* match0,
                                   ax::Object* player1,
                                   int state2);  // -[OnlineBattleManager match:player:didChangeState:]
    void matchDidFailWithError(ax::Object* match0,
                               ax::Object* error1);   // -[OnlineBattleManager match:didFailWithError:]
    ax::Object* currentMatch();                       // -[OnlineBattleManager currentMatch]
    PROBattleScene* scene() const { return _scene; }  // PORT: -[OnlineBattleManager scene] (generated)
    void setScene(PROBattleScene* v) { _scene = v; }  // PORT: -[OnlineBattleManager setScene:] (generated)
    ax::ValueMap& localPlayerData()
    {
        return _localPlayerData;
    }  // PORT: -[OnlineBattleManager localPlayerData] (generated)
    const ax::ValueMap& localPlayerData() const { return _localPlayerData; }
    void setLocalPlayerData(const ax::ValueMap& v)
    {
        _localPlayerData = v;
    }  // PORT: -[OnlineBattleManager setLocalPlayerData:] (generated)
    ax::ValueMap& enemyPlayerData()
    {
        return _enemyPlayerData;
    }  // PORT: -[OnlineBattleManager enemyPlayerData] (generated)
    const ax::ValueMap& enemyPlayerData() const { return _enemyPlayerData; }
    void setEnemyPlayerData(const ax::ValueMap& v)
    {
        _enemyPlayerData = v;
    }  // PORT: -[OnlineBattleManager setEnemyPlayerData:] (generated)
    bool amIReadyForBattle() const
    {
        return _amIReadyForBattle;
    }  // PORT: -[OnlineBattleManager amIReadyForBattle] (generated)
    void setAmIReadyForBattle(bool v)
    {
        _amIReadyForBattle = v;
    }  // PORT: -[OnlineBattleManager setAmIReadyForBattle:] (generated)
    bool isEnemyReadyForBattle() const
    {
        return _isEnemyReadyForBattle;
    }  // PORT: -[OnlineBattleManager isEnemyReadyForBattle] (generated)
    void setIsEnemyReadyForBattle(bool v)
    {
        _isEnemyReadyForBattle = v;
    }  // PORT: -[OnlineBattleManager setIsEnemyReadyForBattle:] (generated)
    bool enemyGotFirstTurn() const
    {
        return _enemyGotFirstTurn;
    }  // PORT: -[OnlineBattleManager enemyGotFirstTurn] (generated)
    void setEnemyGotFirstTurn(bool v)
    {
        _enemyGotFirstTurn = v;
    }  // PORT: -[OnlineBattleManager setEnemyGotFirstTurn:] (generated)
    bool isMultiplayerBattle() const
    {
        return _isMultiplayerBattle;
    }  // PORT: -[OnlineBattleManager isMultiplayerBattle] (generated)
    void setIsMultiplayerBattle(bool v)
    {
        _isMultiplayerBattle = v;
    }                                            // PORT: -[OnlineBattleManager setIsMultiplayerBattle:] (generated)
    std::string& myAlias() { return _myAlias; }  // PORT: -[OnlineBattleManager myAlias] (generated)
    const std::string& myAlias() const { return _myAlias; }
    void setMyAlias(const std::string& v) { _myAlias = v; }  // PORT: -[OnlineBattleManager setMyAlias:] (generated)
    std::string& enemyAlias() { return _enemyAlias; }        // PORT: -[OnlineBattleManager enemyAlias] (generated)
    const std::string& enemyAlias() const { return _enemyAlias; }
    void setEnemyAlias(const std::string& v)
    {
        _enemyAlias = v;
    }                                                        // PORT: -[OnlineBattleManager setEnemyAlias:] (generated)
    std::string& enemyPlayerID() { return _enemyPlayerID; }  // PORT: -[OnlineBattleManager enemyPlayerID] (generated)
    const std::string& enemyPlayerID() const { return _enemyPlayerID; }
    void setEnemyPlayerID(const std::string& v)
    {
        _enemyPlayerID = v;
    }  // PORT: -[OnlineBattleManager setEnemyPlayerID:] (generated)
    std::string& enemyAvatarFile()
    {
        return _enemyAvatarFile;
    }  // PORT: -[OnlineBattleManager enemyAvatarFile] (generated)
    const std::string& enemyAvatarFile() const { return _enemyAvatarFile; }
    void setEnemyAvatarFile(const std::string& v)
    {
        _enemyAvatarFile = v;
    }  // PORT: -[OnlineBattleManager setEnemyAvatarFile:] (generated)
    int myBattlePoints() const { return _myBattlePoints; }  // PORT: -[OnlineBattleManager myBattlePoints] (generated)
    void setMyBattlePoints(int v)
    {
        _myBattlePoints = v;
    }  // PORT: -[OnlineBattleManager setMyBattlePoints:] (generated)
    int enemyBattlePoints() const
    {
        return _enemyBattlePoints;
    }  // PORT: -[OnlineBattleManager enemyBattlePoints] (generated)
    void setEnemyBattlePoints(int v)
    {
        _enemyBattlePoints = v;
    }                                             // PORT: -[OnlineBattleManager setEnemyBattlePoints:] (generated)
    int myBattles() const { return _myBattles; }  // PORT: -[OnlineBattleManager myBattles] (generated)
    void setMyBattles(int v) { _myBattles = v; }  // PORT: -[OnlineBattleManager setMyBattles:] (generated)
    int enemyBattles() const { return _enemyBattles; }      // PORT: -[OnlineBattleManager enemyBattles] (generated)
    void setEnemyBattles(int v) { _enemyBattles = v; }      // PORT: -[OnlineBattleManager setEnemyBattles:] (generated)
    int myVictories() const { return _myVictories; }        // PORT: -[OnlineBattleManager myVictories] (generated)
    void setMyVictories(int v) { _myVictories = v; }        // PORT: -[OnlineBattleManager setMyVictories:] (generated)
    int enemyVictories() const { return _enemyVictories; }  // PORT: -[OnlineBattleManager enemyVictories] (generated)
    void setEnemyVictories(int v)
    {
        _enemyVictories = v;
    }  // PORT: -[OnlineBattleManager setEnemyVictories:] (generated)
    bool isEnemyAFriend() const { return _isEnemyAFriend; }  // PORT: -[OnlineBattleManager isEnemyAFriend] (generated)
    void setIsEnemyAFriend(bool v)
    {
        _isEnemyAFriend = v;
    }  // PORT: -[OnlineBattleManager setIsEnemyAFriend:] (generated)
    bool isLocalPlayerDisconnected() const
    {
        return _isLocalPlayerDisconnected;
    }  // PORT: -[OnlineBattleManager isLocalPlayerDisconnected] (generated)
    void setIsLocalPlayerDisconnected(bool v)
    {
        _isLocalPlayerDisconnected = v;
    }  // PORT: -[OnlineBattleManager setIsLocalPlayerDisconnected:] (generated)
    bool isEnemyPlayerDisconnected() const
    {
        return _isEnemyPlayerDisconnected;
    }  // PORT: -[OnlineBattleManager isEnemyPlayerDisconnected] (generated)
    void setIsEnemyPlayerDisconnected(bool v)
    {
        _isEnemyPlayerDisconnected = v;
    }  // PORT: -[OnlineBattleManager setIsEnemyPlayerDisconnected:] (generated)
    bool isMatchHost() const { return _isMatchHost; }  // PORT: -[OnlineBattleManager isMatchHost] (generated)
    void setIsMatchHost(bool v) { _isMatchHost = v; }  // PORT: -[OnlineBattleManager setIsMatchHost:] (generated)
    bool cameFromBackground() const
    {
        return _cameFromBackground;
    }  // PORT: -[OnlineBattleManager cameFromBackground] (generated)
    void setCameFromBackground(bool v)
    {
        _cameFromBackground = v;
    }                                             // PORT: -[OnlineBattleManager setCameFromBackground:] (generated)
    static OnlineBattleManager* sharedManager();  // +[OnlineBattleManager sharedManager]
    static ax::Object* alloc();                   // +[OnlineBattleManager alloc]

protected:
    ax::ValueMap _localPlayerData{};               // 0x4
    ax::ValueMap _enemyPlayerData{};               // 0x8
    bool _isMatchHost{};                           // 0xc
    bool _amIReadyForBattle{};                     // 0xd
    bool _isEnemyReadyForBattle{};                 // 0xe
    bool _enemyGotFirstTurn{};                     // 0xf
    bool _isMultiplayerBattle{};                   // 0x10
    std::string _myAlias{};                        // 0x14
    std::string _enemyAlias{};                     // 0x18
    std::string _enemyPlayerID{};                  // 0x1c
    std::string _enemyAvatarFile{};                // 0x20
    int _myBattlePoints{};                         // 0x24
    int _enemyBattlePoints{};                      // 0x28
    int _myBattles{};                              // 0x2c
    int _enemyBattles{};                           // 0x30
    int _myVictories{};                            // 0x34
    int _enemyVictories{};                         // 0x38
    bool _isEnemyAFriend{};                        // 0x3c
    bool _isLocalPlayerDisconnected{};             // 0x3d
    bool _isEnemyPlayerDisconnected{};             // 0x3e
    bool _cameFromBackground{};                    // 0x3f
    ax::ValueVector _processedTimestamps{};        // 0x40
    ax::ValueVector _processedRandomIdentities{};  // 0x44
    PROBattleScene* _scene{nullptr};               // 0x48
};
}  // namespace mm
