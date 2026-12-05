#pragma once

#include "core/Compat.h"
#include "game/Forward.h"
#include "game/IAPHelper.h"

namespace mm
{
// The game's IAPHelper, set up with its seven diamond packs.
class MicromonIAPHelper : public IAPHelper
{
public:
    MicromonIAPHelper()           = default;
    ~MicromonIAPHelper() override = default;

    static MicromonIAPHelper* sharedInstance();  // +[MicromonIAPHelper sharedInstance]

protected:
    // (no ivars)
};
}  // namespace mm
