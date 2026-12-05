#include "core/Compat.h"

#if AX_TARGET_PLATFORM == AX_PLATFORM_ANDROID
#    include "platform/android/jni/JniHelper.h"
#endif

#include <algorithm>
#include <cctype>

using namespace ax;

namespace mm
{
namespace
{
std::string valueToString(const Value& v)
{
    switch (v.getType())
    {
    case Value::Type::NONE:
        return "(null)";
    case Value::Type::BOOLEAN:
        return v.asBool() ? "1" : "0";
    case Value::Type::FLOAT:
    case Value::Type::DOUBLE:
        return fmt::format("{}", v.asDouble());
    default:
        return v.asString();
    }
}
}  // namespace

std::string nsformatv(std::string_view fmt, const std::vector<Value>& args)
{
    std::string out;
    size_t argi = 0;
    for (size_t i = 0; i < fmt.size(); ++i)
    {
        char c = fmt[i];
        if (c != '%' || i + 1 >= fmt.size())
        {
            out += c;
            continue;
        }
        // Parse flags/width/precision/length, then the conversion.
        size_t j         = i + 1;
        std::string spec = "%";
        while (j < fmt.size() && std::strchr("-+ #0123456789.", fmt[j]))
            spec += fmt[j++];
        while (j < fmt.size() && std::strchr("hlqLzjt", fmt[j]))
            ++j;  // length modifiers don't matter here
        if (j >= fmt.size())
            break;
        char conv = fmt[j];
        i         = j;
        if (conv == '%')
        {
            out += '%';
            continue;
        }
        const Value& a = argi < args.size() ? args[argi++] : Value::Null;
        char buf[128];
        switch (conv)
        {
        case '@':
        case 's':
            out += valueToString(a);
            break;
        case 'd':
        case 'i':
            std::snprintf(buf, sizeof(buf), (spec + "lld").c_str(), static_cast<long long>(a.asInt64()));
            out += buf;
            break;
        case 'u':
        case 'x':
        case 'X':
            std::snprintf(buf, sizeof(buf), (spec + "ll" + conv).c_str(),
                          static_cast<unsigned long long>(a.asUint64()));
            out += buf;
            break;
        case 'f':
        case 'g':
        case 'e':
            std::snprintf(buf, sizeof(buf), (spec + conv).c_str(), a.asDouble());
            out += buf;
            break;
        case 'c':
            out += static_cast<char>(a.asInt());
            break;
        default:
            out += spec + conv;
            break;
        }
    }
    return out;
}

std::string lowercase(std::string_view s)
{
    std::string r(s);
    std::transform(r.begin(), r.end(), r.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return r;
}

std::string uppercase(std::string_view s)
{
    std::string r(s);
    std::transform(r.begin(), r.end(), r.begin(), [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
    return r;
}

std::vector<std::string> split(std::string_view s, std::string_view sep)
{
    std::vector<std::string> out;
    if (sep.empty())
    {
        out.emplace_back(s);
        return out;
    }
    size_t start = 0;
    while (true)
    {
        size_t p = s.find(sep, start);
        out.emplace_back(s.substr(start, p == std::string_view::npos ? std::string_view::npos : p - start));
        if (p == std::string_view::npos)
            break;
        start = p + sep.size();
    }
    return out;
}

std::string replaceAll(std::string s, std::string_view from, std::string_view to)
{
    if (from.empty())
        return s;
    size_t p = 0;
    while ((p = s.find(from, p)) != std::string::npos)
    {
        s.replace(p, from.size(), to);
        p += to.size();
    }
    return s;
}

const Value& at(const ValueMap& m, const std::string& key)
{
    auto it = m.find(key);
    return it == m.end() ? Value::Null : it->second;
}

const Value& at(const ValueVector& v, size_t index)
{
    return index < v.size() ? v[index] : Value::Null;
}

const ValueMap& asMap(const Value& v)
{
    static const ValueMap empty;
    return v.getType() == Value::Type::MAP ? v.asValueMap() : empty;
}

const ValueVector& asList(const Value& v)
{
    static const ValueVector empty;
    return v.getType() == Value::Type::VECTOR ? v.asValueVector() : empty;
}

bool isYes(const Value& v)
{
    return v.getType() == Value::Type::BOOLEAN ? v.asBool() : v.asString() == "YES";
}

namespace
{
std::mt19937& rng()
{
    static std::mt19937 g{std::random_device{}()};
    return g;
}
}  // namespace

uint32_t randomUniform(uint32_t n)
{
    if (n == 0)
        return 0;
    return std::uniform_int_distribution<uint32_t>(0, n - 1)(rng());
}

float random01()
{
    return std::uniform_real_distribution<float>(0.0f, 1.0f)(rng());
}

float randomMinus1To1()
{
    return random01() * 2.0f - 1.0f;
}

Size winSize()
{
    return Director::getInstance()->getWinSize();
}
Vec2 screenCenter()
{
    const Size win = winSize();
    return Vec2(win.width * 0.5f, win.height * 0.5f);
}
Sprite* spriteWithFrameName(std::string_view name)
{
    if (auto* frame = SpriteFrameCache::getInstance()->findFrame(name))
        return Sprite::createWithSpriteFrame(frame);
    return Sprite::create();
}
void setItemImagesOpacity(MenuItemSprite* item, uint8_t opacity)
{
    for (Node* image : {item->getNormalImage(), item->getSelectedImage(), item->getDisabledImage()})
        if (image)
            image->setOpacity(opacity);
}
namespace
{
// Axmol keeps the scene stack and the next scene protected; a pointer to member reaches them without
// changing the engine.
struct DirectorAccess : ax::Director
{
    static ax::Vector<ax::Scene*>& stack(ax::Director* d) { return d->*(&DirectorAccess::_scenesStack); }
    static ax::Scene*& next(ax::Director* d) { return d->*(&DirectorAccess::_nextScene); }
};
}  // namespace

void popSceneWithFade(float duration)
{
    auto* director = Director::getInstance();
    director->popScene();
    Scene* below = director->getNextScene();
    if (!below)
        return;
    // As cocos2d 1.x: the scene below is replaced on the stack by a transition that holds it.
    auto* fade   = TransitionFade::create(duration, below);
    auto& scenes = DirectorAccess::stack(director);
    scenes.replace(scenes.size() - 1, fade);
    DirectorAccess::next(director) = fade;
}

std::string writablePath()
{
    static const std::string path = [] {
        auto* fu                = FileUtils::getInstance();
        const std::string inner = fu->getWritablePath();
#if AX_TARGET_PLATFORM == AX_PLATFORM_ANDROID
        std::string outer = JniHelper::callStaticStringMethod("dev.axmol.lib.AxmolEngine", "getExternalFilesDir");
        if (outer.empty())
            return inner;  // no shared storage mounted: keep the private folder
        outer += '/';
        for (const char* name : {"DATA", "DUMMY", "DEBUGLOG", "CachedAchievements.archive"})
        {
            const std::string from = inner + name;
            const std::string to   = outer + name;
            if (!fu->isFileExist(from) || fu->isFileExist(to))
                continue;
            // The two folders are on different file systems, so the file is copied, then removed.
            const Data data = fu->getDataFromFile(from);
            if (!data.isNull() && fu->writeDataToFile(data, to))
                fu->removeFile(from);
        }
        return outer;
#else
        return inner;
#endif
    }();
    return path;
}

}  // namespace mm
