#include "core/Offline.h"

namespace mm::offline
{
namespace
{
Error* make(const char* domain, int code, const char* description)
{
    auto* e = new Error(domain, code, description);
    e->autorelease();
    return e;
}
}  // namespace

Error* urlError()
{
    return make("NSURLErrorDomain", -1009, "The Internet connection appears to be offline.");
}

Error* gameKitError()
{
    return make("GKErrorDomain", 3,
                "The requested operation could not be completed due to an error communicating with the server.");
}

Error* storeKitError()
{
    return make("SKErrorDomain", 0, "Cannot connect to iTunes Store");
}

void later(std::function<void()> fn)
{
    auto* scheduler = ax::Director::getInstance()->getScheduler();
    scheduler->runOnAxmolThread(std::move(fn));
}
}  // namespace mm::offline
