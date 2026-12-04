#include "core/Compat.h"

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

namespace
{
float g_stageWidth = 0.0f;
}
void setStageWidth(float width)
{
    g_stageWidth = width;
}
Size winSize()
{
    const Size visible = Director::getInstance()->getVisibleSize();
    if (g_stageWidth > 0.0f && g_stageWidth < visible.width)
        return Size(g_stageWidth, visible.height);
    return visible;
}
Vec2 screenCenter()
{
    const Size win = winSize();
    return Vec2(win.width * 0.5f, win.height * 0.5f);
}
namespace
{
// One black rectangle with its bottom-left corner at (x, y).
LayerColor* blackRect(float x, float y, float width, float height)
{
    auto* fill = LayerColor::create(Color4B::BLACK, width, height);
    fill->setPosition(Vec2(x, y));
    return fill;
}
}  // namespace

ax::Sprite* fullScreenSprite(const std::string& file, const ax::Vec2& anchor)
{
    auto* sprite = ax::Sprite::create(file);
    if (!sprite)
        return nullptr;
    sprite->setAnchorPoint(anchor);
    const ax::Size cs  = sprite->getContentSize();
    const ax::Size win = winSize();
    // Generous on every side, so any position or scale the caller picks stays covered.
    const float marginX = win.width * 2.0f;
    const float marginY = win.height * 2.0f;
    // Edges of the picture in the sprite's own space.
    const float left = -anchor.x * cs.width, bottom = -anchor.y * cs.height;
    const float right = left + cs.width, top = bottom + cs.height;
    const float fullHeight = cs.height + marginY * 2.0f;
    sprite->addChild(blackRect(left - marginX, bottom - marginY, marginX, fullHeight), -1);  // left
    sprite->addChild(blackRect(right, bottom - marginY, marginX, fullHeight), -1);           // right
    sprite->addChild(blackRect(left, bottom - marginY, cs.width, marginY), -1);              // below
    sprite->addChild(blackRect(left, top, cs.width, marginY), -1);                           // above
    sprite->setCascadeOpacityEnabled(true);
    return sprite;
}
}  // namespace mm
