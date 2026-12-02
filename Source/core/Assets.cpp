#include "core/Assets.h"

#include "axmol.h"

#include <cstdlib>

using namespace ax;

namespace mm::assets
{
namespace
{
constexpr const char* kManifest = "micromon_assets.json";
}

bool init()
{
    auto* fu = FileUtils::getInstance();
#if AX_TARGET_PLATFORM == AX_PLATFORM_ANDROID
    fu->addSearchPath("game", true);  // assets/game/ inside the APK
#else
    if (const char* dir = std::getenv("MICROMON_ASSETS"); dir && *dir)
    {
        fu->addSearchPath(dir, true);
    }
    else
    {
        // Fallback: a "game" folder next to the executable's working directory.
        fu->addSearchPath("game", true);
    }
#endif
    if (!fu->isFileExist(kManifest))
    {
        AXLOGE("Micromon assets not found. Convert your IPA with tools/ipa2apk.py{}",
#if AX_TARGET_PLATFORM == AX_PLATFORM_ANDROID
               " build"
#else
               " extract, then set MICROMON_ASSETS to the output folder"
#endif
        );
        return false;
    }
    return true;
}

std::string audioPath(const std::string& originalName)
{
    auto* fu = FileUtils::getInstance();
    if (originalName.size() > 4)
    {
        std::string ext = originalName.substr(originalName.size() - 4);
        for (auto& c : ext)
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        if (ext == ".wav")
        {
            std::string ogg = originalName.substr(0, originalName.size() - 4) + ".ogg";
            if (fu->isFileExist(ogg))
                return ogg;
        }
    }
    return originalName;
}

bool exists(const std::string& name)
{
    return FileUtils::getInstance()->isFileExist(name);
}
}  // namespace mm::assets
