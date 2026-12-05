#include "game/MicromonIAPHelper.h"

using namespace ax;

namespace mm
{
// PORT: +[MicromonIAPHelper sharedInstance]  @ 0x001d85f4
MicromonIAPHelper* MicromonIAPHelper::sharedInstance()
{
    // dispatch_once
    static MicromonIAPHelper* instance = [] {
        auto* helper = new MicromonIAPHelper();
        helper->initWithProductIdentifiers({
            "com.mogainteractive.micromon.100diamonds",
            "com.mogainteractive.micromon.200diamonds",
            "com.mogainteractive.micromon.550diamonds",
            "com.mogainteractive.micromon.1150diamonds",
            "com.mogainteractive.micromon.3000diamonds",
            "com.mogainteractive.micromon.6250diamonds",
            "com.mogainteractive.micromon.13000diamonds",
        });
        return helper;
    }();
    return instance;
}

}  // namespace mm
