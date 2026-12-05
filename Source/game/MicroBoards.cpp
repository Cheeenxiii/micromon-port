#include "game/MicroBoards.h"

#include <cstdlib>

#include "core/Md5.h"
#include "game/WebRequest.h"

using namespace ax;

namespace mm
{
namespace
{
const char* const kServer = "http://www.micromongame.com/Zeus/";

// stringByAddingPercentEscapesUsingEncoding:NSASCIIStringEncoding. Escapes the characters that are not
// legal in a URL and keeps the reserved ones; a string that is not ASCII gives nil.
std::string percentEscaped(const std::string& s)
{
    static const char hex[] = "0123456789ABCDEF";
    std::string out;
    for (unsigned char c : s)
    {
        if (c >= 0x80)
            return {};
        if (c <= 0x20 || c == 0x7f || std::string_view("\"%<>[\\]^`{|}").find(char(c)) != std::string_view::npos)
        {
            out += '%';
            out += hex[c >> 4];
            out += hex[c & 0xf];
        }
        else
            out += char(c);
    }
    return out;
}

WebRequest* startRequest(const std::string& url, WebRequestDelegate* delegate)
{
    auto* request = WebRequest::create(percentEscaped(url));
    request->setDelegate(delegate);
    request->start();
    return request;
}

// NSString intValue: leading spaces, an optional sign, digits; 0 when there are none.
int intValue(const std::string& s)
{
    return std::atoi(s.c_str());
}
}  // namespace

// PORT: +[MicroBoards getProfileForPlayer:withDelegate:]  @ 0x000b207c
WebRequest* MicroBoards::getProfileForPlayerWithDelegate(const std::string& playerID, WebRequestDelegate* delegate)
{
    return startRequest(nsformat("%@Zeus.php?action=get&id=%@", kServer, playerID), delegate);
}

// PORT: +[MicroBoards getPositionForPlayer:withDelegate:]  @ 0x000b2164
WebRequest* MicroBoards::getPositionForPlayerWithDelegate(const std::string& playerID, WebRequestDelegate* delegate)
{
    return startRequest(nsformat("%@Zeus.php?action=position&id=%@", kServer, playerID), delegate);
}

// PORT: +[MicroBoards getTopPlayersWithLimit:andDelegate:]  @ 0x000b224c
WebRequest* MicroBoards::getTopPlayersWithLimitAndDelegate(int limit, WebRequestDelegate* delegate)
{
    return startRequest(nsformat("%@Zeus.php?action=topprofiles&limit=%d", kServer, limit), delegate);
}

// PORT: +[MicroBoards reportPlayerVictory:andKey:withDelegate:]  @ 0x000b2334
WebRequest* MicroBoards::reportPlayerVictoryAndKeyWithDelegate(const std::string& playerID,
                                                               const std::string& key,
                                                               WebRequestDelegate* delegate)
{
    return startRequest(nsformat("%@Zeus.php?action=victory&id=%@&key=%@", kServer, playerID, key), delegate);
}

// PORT: +[MicroBoards reportPlayerDefeat:andKey:withDelegate:]  @ 0x000b2420
WebRequest* MicroBoards::reportPlayerDefeatAndKeyWithDelegate(const std::string& playerID,
                                                              const std::string& key,
                                                              WebRequestDelegate* delegate)
{
    return startRequest(nsformat("%@Zeus.php?action=defeat&id=%@&key=%@", kServer, playerID, key), delegate);
}

// PORT: +[MicroBoards reportPlayerAlias:forPlayer:andKey:withDelegate:]  @ 0x000b250c
WebRequest* MicroBoards::reportPlayerAliasForPlayerAndKeyWithDelegate(const std::string& alias,
                                                                      const std::string& playerID,
                                                                      const std::string& key,
                                                                      WebRequestDelegate* delegate)
{
    return startRequest(nsformat("%@Zeus.php?action=alias&id=%@&alias=%@&key=%@", kServer, playerID, alias, key),
                        delegate);
}

// PORT: +[MicroBoards parseForPlayerID:]  @ 0x000b25fc
std::string MicroBoards::parseForPlayerID(const std::string& profile)
{
    auto parts = componentsForProfile(profile);
    if (parts.size() < 7)
        return "";
    return parts[0];
}

// PORT: +[MicroBoards parseForAlias:]  @ 0x000b264c
std::string MicroBoards::parseForAlias(const std::string& profile)
{
    auto parts = componentsForProfile(profile);
    if (parts.size() < 7)
        return "";
    return parts[1];
}

// PORT: +[MicroBoards parseProfileForScore:]  @ 0x000b269c
int MicroBoards::parseProfileForScore(const std::string& profile)
{
    auto parts = componentsForProfile(profile);
    if (parts.size() < 7)
        return 0;
    return intValue(parts[2]);
}

// PORT: +[MicroBoards parseProfileForVictories:]  @ 0x000b26f4
int MicroBoards::parseProfileForVictories(const std::string& profile)
{
    auto parts = componentsForProfile(profile);
    if (parts.size() < 7)
        return 0;
    return intValue(parts[3]);
}

// PORT: +[MicroBoards parseProfileForDefeats:]  @ 0x000b274c
int MicroBoards::parseProfileForDefeats(const std::string& profile)
{
    auto parts = componentsForProfile(profile);
    if (parts.size() < 7)
        return 0;
    return intValue(parts[4]);
}

// PORT: +[MicroBoards parseProfileForKeyBase:]  @ 0x000b27a4
std::string MicroBoards::parseProfileForKeyBase(const std::string& profile)
{
    auto parts = componentsForProfile(profile);
    if (parts.size() < 7)
        return "";
    return parts[5];
}

// PORT: +[MicroBoards parseProfileForTime:]  @ 0x000b27f4
std::string MicroBoards::parseProfileForTime(const std::string& profile)
{
    auto parts = componentsForProfile(profile);
    if (parts.size() < 7)
        return "";
    return parts[6];
}

// PORT: +[MicroBoards componentsForProfile:]  @ 0x000b2844
std::vector<std::string> MicroBoards::componentsForProfile(const std::string& profile)
{
    // initWithData:encoding:NSASCIIStringEncoding gives nil for bytes outside ASCII, and nil has no components.
    for (unsigned char c : profile)
        if (c >= 0x80)
            return {};
    return split(profile, "\n");
}

// PORT: +[MicroBoards keyForKeyBase:andPlayerID:andTime:]  @ 0x000b28b0
std::string MicroBoards::keyForKeyBaseAndPlayerIDAndTime(const std::string& keyBase,
                                                         const std::string& playerID,
                                                         const std::string& time)
{
    // The key base is split after its 5th character (substringWithRange: {0, 5} and {5, length - 5}).
    // substringWithRange: raises for a key base shorter than 5; the server always sends a longer one.
    const size_t cut   = std::min<size_t>(5, keyBase.size());
    std::string head   = keyBase.substr(0, cut);
    std::string middle = keyBase.substr(cut);
    return md5(nsformat("%@%@%@%@%@", md5(playerID), md5(head), md5(middle), md5("jvwong"), md5(time)));
}

}  // namespace mm
