#include "stubs/OnlineBattleManager.h"

using namespace ax;

namespace mm
{
// STUB (online feature): -[OnlineBattleManager init]
bool OnlineBattleManager::init()
{
    return {};
}

// STUB (online feature): -[OnlineBattleManager reset]
void OnlineBattleManager::reset() {}

// STUB (online feature): -[OnlineBattleManager clearProcessedMessageHistory]
void OnlineBattleManager::clearProcessedMessageHistory() {}

// STUB (online feature): -[OnlineBattleManager isMessageProcessed:]
bool OnlineBattleManager::isMessageProcessed(const std::string& processed0)
{
    return {};
}

// STUB (online feature): -[OnlineBattleManager addProcessedMessage:]
void OnlineBattleManager::addProcessedMessage(const std::string& message0) {}

// STUB (online feature): -[OnlineBattleManager recoverPartyFor:]
void OnlineBattleManager::recoverPartyFor(int for0) {}

// STUB (online feature): -[OnlineBattleManager playerDataFor:]
ax::ValueMap OnlineBattleManager::playerDataFor(int for0)
{
    return {};
}

// STUB (online feature): -[OnlineBattleManager match:shouldReinvitePlayer:]
bool OnlineBattleManager::matchShouldReinvitePlayer(ax::Object* match0, ax::Object* player1)
{
    return {};
}

// STUB (online feature): -[OnlineBattleManager sendMessage:]
bool OnlineBattleManager::sendMessage(const ax::ValueMap& message0)
{
    return {};
}

// STUB (online feature): -[OnlineBattleManager interpretMessage:]
void OnlineBattleManager::interpretMessage(const std::string& message0) {}

// STUB (online feature): -[OnlineBattleManager localPlayerDisconnected]
void OnlineBattleManager::localPlayerDisconnected() {}

// STUB (online feature): -[OnlineBattleManager enemyPlayerDisconnected]
void OnlineBattleManager::enemyPlayerDisconnected() {}

// STUB (online feature): -[OnlineBattleManager returnedFromBackground]
void OnlineBattleManager::returnedFromBackground() {}

// STUB (online feature): -[OnlineBattleManager match:didReceiveData:fromPlayer:]
void OnlineBattleManager::matchDidReceiveDataFromPlayer(ax::Object* match0,
                                                        const ax::ValueMap& data1,
                                                        ax::Object* player2)
{}

// STUB (online feature): -[OnlineBattleManager match:player:didChangeState:]
void OnlineBattleManager::matchPlayerDidChangeState(ax::Object* match0, ax::Object* player1, int state2) {}

// STUB (online feature): -[OnlineBattleManager match:didFailWithError:]
void OnlineBattleManager::matchDidFailWithError(ax::Object* match0, ax::Object* error1) {}

// STUB (online feature): -[OnlineBattleManager currentMatch]
ax::Object* OnlineBattleManager::currentMatch()
{
    return nullptr;
}

// STUB (online feature): +[OnlineBattleManager sharedManager]
// The original's manager always exists and every battle reports to it (setAmIReadyForBattle:), single
// player included, so this returns an idle manager instead of nullptr. Its network calls do nothing.
OnlineBattleManager* OnlineBattleManager::sharedManager()
{
    static OnlineBattleManager manager;
    return &manager;
}

// STUB (online feature): +[OnlineBattleManager alloc]
ax::Object* OnlineBattleManager::alloc()
{
    return nullptr;
}

}  // namespace mm
