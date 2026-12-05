#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class WebRequestDelegate;

// Client of the game's own online leaderboard server (Zeus). A profile is plain text, one field per
// line: player ID, alias, score (battle points), victories, defeats, key base, time.
class MicroBoards : public ax::Object
{
public:
    MicroBoards()           = default;
    ~MicroBoards() override = default;

    static WebRequest* getProfileForPlayerWithDelegate(
        const std::string& playerID,
        WebRequestDelegate* delegate);  // +[MicroBoards getProfileForPlayer:withDelegate:]
    static WebRequest* getPositionForPlayerWithDelegate(
        const std::string& playerID,
        WebRequestDelegate* delegate);  // +[MicroBoards getPositionForPlayer:withDelegate:]
    static WebRequest* getTopPlayersWithLimitAndDelegate(
        int limit,
        WebRequestDelegate* delegate);  // +[MicroBoards getTopPlayersWithLimit:andDelegate:]
    static WebRequest* reportPlayerVictoryAndKeyWithDelegate(
        const std::string& playerID,
        const std::string& key,
        WebRequestDelegate* delegate);  // +[MicroBoards reportPlayerVictory:andKey:withDelegate:]
    static WebRequest* reportPlayerDefeatAndKeyWithDelegate(
        const std::string& playerID,
        const std::string& key,
        WebRequestDelegate* delegate);  // +[MicroBoards reportPlayerDefeat:andKey:withDelegate:]
    static WebRequest* reportPlayerAliasForPlayerAndKeyWithDelegate(
        const std::string& alias,
        const std::string& playerID,
        const std::string& key,
        WebRequestDelegate* delegate);  // +[MicroBoards reportPlayerAlias:forPlayer:andKey:withDelegate:]
    static std::string parseForPlayerID(const std::string& profile);        // +[MicroBoards parseForPlayerID:]
    static std::string parseForAlias(const std::string& profile);           // +[MicroBoards parseForAlias:]
    static int parseProfileForScore(const std::string& profile);            // +[MicroBoards parseProfileForScore:]
    static int parseProfileForVictories(const std::string& profile);        // +[MicroBoards parseProfileForVictories:]
    static int parseProfileForDefeats(const std::string& profile);          // +[MicroBoards parseProfileForDefeats:]
    static std::string parseProfileForKeyBase(const std::string& profile);  // +[MicroBoards parseProfileForKeyBase:]
    static std::string parseProfileForTime(const std::string& profile);     // +[MicroBoards parseProfileForTime:]
    static std::vector<std::string> componentsForProfile(
        const std::string& profile);  // +[MicroBoards componentsForProfile:]
    static std::string keyForKeyBaseAndPlayerIDAndTime(
        const std::string& keyBase,
        const std::string& playerID,
        const std::string& time);  // +[MicroBoards keyForKeyBase:andPlayerID:andTime:]

protected:
    // (no ivars)
};
}  // namespace mm
