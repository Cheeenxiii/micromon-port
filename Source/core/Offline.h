#pragma once

#include <functional>
#include <string>

#include "axmol.h"

// The port has no network access: the game behaves as on an iPhone with no connection. Every request
// the original sends (its web servers, Game Center, the App Store) fails the way iOS reports it then.
namespace mm::offline
{
// What the original's callbacks receive as an NSError.
class Error : public ax::Object
{
public:
    Error(std::string domain, int code, std::string description)
        : _domain(std::move(domain)), _code(code), _description(std::move(description))
    {}

    const std::string& domain() const { return _domain; }
    int code() const { return _code; }
    const std::string& localizedDescription() const { return _description; }

private:
    std::string _domain;
    int _code;
    std::string _description;
};

// NSURLErrorNotConnectedToInternet, what NSURLConnection reports with no connection.
Error* urlError();
// GKErrorCommunicationsFailure, what GameKit reports when it cannot reach the Game Center servers.
Error* gameKitError();
// SKErrorUnknown with the App Store's "cannot connect" text, what StoreKit reports offline.
Error* storeKitError();

// Runs fn on the next frame. The original's network callbacks always arrive asynchronously, never
// inside the call that started the request.
void later(std::function<void()> fn);
}  // namespace mm::offline
