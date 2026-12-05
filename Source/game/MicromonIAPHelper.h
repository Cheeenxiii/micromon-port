#pragma once

#include "core/Compat.h"
#include "game/Forward.h"
#include "game/IAPHelper.h"

namespace mm
{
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
