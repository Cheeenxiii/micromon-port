#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class MicroBoards : public ax::Object
{
public:
    MicroBoards()           = default;
    ~MicroBoards() override = default;

    static ax::Object* getProfileForPlayerWithDelegate(
        ax::Object* player0,
        ax::Object* delegate1);  // +[MicroBoards getProfileForPlayer:withDelegate:]
    static ax::Object* getPositionForPlayerWithDelegate(
        ax::Object* player0,
        ax::Object* delegate1);  // +[MicroBoards getPositionForPlayer:withDelegate:]
    static ax::Object* getTopPlayersWithLimitAndDelegate(
        int limit0,
        ax::Object* delegate1);  // +[MicroBoards getTopPlayersWithLimit:andDelegate:]
    static ax::Object* reportPlayerVictoryAndKeyWithDelegate(
        ax::Object* victory0,
        const std::string& key1,
        ax::Object* delegate2);  // +[MicroBoards reportPlayerVictory:andKey:withDelegate:]
    static ax::Object* reportPlayerDefeatAndKeyWithDelegate(
        ax::Object* defeat0,
        const std::string& key1,
        ax::Object* delegate2);  // +[MicroBoards reportPlayerDefeat:andKey:withDelegate:]
    static ax::Object* reportPlayerAliasForPlayerAndKeyWithDelegate(
        ax::Object* alias0,
        ax::Object* player1,
        const std::string& key2,
        ax::Object* delegate3);  // +[MicroBoards reportPlayerAlias:forPlayer:andKey:withDelegate:]
    static std::string parseForPlayerID(const std::string& id0);          // +[MicroBoards parseForPlayerID:]
    static ax::Object* parseForAlias(ax::Object* alias0);                 // +[MicroBoards parseForAlias:]
    static int parseProfileForScore(ax::Object* score0);                  // +[MicroBoards parseProfileForScore:]
    static int parseProfileForVictories(ax::Object* victories0);          // +[MicroBoards parseProfileForVictories:]
    static int parseProfileForDefeats(ax::Object* defeats0);              // +[MicroBoards parseProfileForDefeats:]
    static std::string parseProfileForKeyBase(const std::string& base0);  // +[MicroBoards parseProfileForKeyBase:]
    static ax::Object* parseProfileForTime(ax::Object* time0);            // +[MicroBoards parseProfileForTime:]
    static ax::Object* componentsForProfile(ax::Object* profile0);        // +[MicroBoards componentsForProfile:]
    static std::string keyForKeyBaseAndPlayerIDAndTime(
        const std::string& base0,
        const std::string& id1,
        ax::Object* time2);  // +[MicroBoards keyForKeyBase:andPlayerID:andTime:]

protected:
    // (no ivars)
};
}  // namespace mm
