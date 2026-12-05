#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class OnlinePreBattle : public ax::Layer
{
public:
    OnlinePreBattle()           = default;
    ~OnlinePreBattle() override = default;

    bool initWithType(int type0);       // -[OnlinePreBattle initWithType:]
    void spawnDot();                    // -[OnlinePreBattle spawnDot]
    void killNode(ax::Object* node0);   // -[OnlinePreBattle killNode:]
    void onEnter() override;            // -[OnlinePreBattle onEnter]
    void loadBackgroundIcons();         // -[OnlinePreBattle loadBackgroundIcons]
    void repositionScrollingTexture();  // -[OnlinePreBattle repositionScrollingTexture]
    void loadBackground();              // -[OnlinePreBattle loadBackground]
    void loadStatus();                  // -[OnlinePreBattle loadStatus]
    void loadAliases();                 // -[OnlinePreBattle loadAliases]
    void loadPoints();                  // -[OnlinePreBattle loadPoints]
    void loadTimerBox();                // -[OnlinePreBattle loadTimerBox]
    void loadLocalParty();              // -[OnlinePreBattle loadLocalParty]
    void loadBars();                    // -[OnlinePreBattle loadBars]
    void loadVersus();                  // -[OnlinePreBattle loadVersus]
    void loadCharacters();              // -[OnlinePreBattle loadCharacters]
    void loadEnemyParty();              // -[OnlinePreBattle loadEnemyParty]
    void timerTick();                   // -[OnlinePreBattle timerTick]
    void enterBattle();                 // -[OnlinePreBattle enterBattle]
    void waitForPlayers();              // -[OnlinePreBattle waitForPlayers]
    void waitForData();                 // -[OnlinePreBattle waitForData]
    void matchDidReceiveDataFromPlayer(ax::Object* match0,
                                       const ax::ValueMap& data1,
                                       ax::Object* player2);  // -[OnlinePreBattle match:didReceiveData:fromPlayer:]
    void matchDidFailWithError(ax::Object* match0, ax::Object* error1);  // -[OnlinePreBattle match:didFailWithError:]
    void matchPlayerDidChangeState(ax::Object* match0,
                                   ax::Object* player1,
                                   int state2);               // -[OnlinePreBattle match:player:didChangeState:]
    void waitingTimeOut();                                    // -[OnlinePreBattle waitingTimeOut]
    void abort();                                             // -[OnlinePreBattle abort]
    void spawnWaitingCircle();                                // -[OnlinePreBattle spawnWaitingCircle]
    void tryToLoadPhotosWithEnemyID(const std::string& id0);  // -[OnlinePreBattle tryToLoadPhotosWithEnemyID:]
    void checkForBattlePoints();                              // -[OnlinePreBattle checkForBattlePoints]
    static std::string sceneWithType(int type0);              // +[OnlinePreBattle sceneWithType:]

protected:
    ax::Label* _statusLabel{nullptr};          // 0xec
    float _playerWaitingTimer{};               // 0xf0
    float _dataWaitingTimer{};                 // 0xf4
    ax::Label* _playerAlias{nullptr};          // 0xf8
    ax::Label* _enemyAlias{nullptr};           // 0xfc
    ax::Label* _playerAliasJapanese{nullptr};  // 0x100
    ax::Label* _enemyAliasJapanese{nullptr};   // 0x104
    ax::Label* _playerPoints{nullptr};         // 0x108
    ax::Label* _enemyPoints{nullptr};          // 0x10c
    ax::Label* _timerBox{nullptr};             // 0x110
    ax::Sprite* _statusBox{nullptr};           // 0x114
    ax::Label* _timerLabel{nullptr};           // 0x118
    int _timer{};                              // 0x11c
    bool _receivedEnemyData{};                 // 0x120
    bool _usingIPad{};                         // 0x121
    ShoppingBars* _bars{nullptr};              // 0x124
    ax::Sprite* _versus{nullptr};              // 0x128
    ax::Label* _localBPLabel{nullptr};         // 0x12c
    ax::Label* _enemyBPLabel{nullptr};         // 0x130
    ax::Sprite* _preRotator{nullptr};          // 0x134
    ax::Sprite* _scrollingTexture{nullptr};    // 0x138
};
}  // namespace mm
