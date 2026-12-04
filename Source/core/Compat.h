#pragma once
// Helpers for translating the original Objective-C / cocos2d-iphone code.
// See docs/porting.md for the conventions they support.

#include "axmol.h"

#include <cstdint>
#include <functional>
#include <random>
#include <string>
#include <string_view>

namespace mm
{
// A selector passed around as data (e.g. a callback name). Translated code
// should prefer std::function; this keeps generated signatures compiling.
using SEL_NAME = std::string;

// Marks a method body that hasn't been translated yet. Logs once per call site.
#define TODO_PORT()                                                        \
    do                                                                     \
    {                                                                      \
        static bool _mm_logged = false;                                    \
        if (!_mm_logged)                                                   \
        {                                                                  \
            _mm_logged = true;                                             \
            AXLOGW("TODO_PORT: {} ({}:{})", __func__, __FILE__, __LINE__); \
        }                                                                  \
    } while (0)

// ---- Object creation -------------------------------------------------------
// ObjC:  [[[Foo alloc] initWithX:x] autorelease]
// C++:   mm::create<Foo>([&](Foo* o) { return o->initWithX(x); })
template <class T, class Init>
T* create(Init&& init)
{
    auto* o = new T();
    if (init(o))
    {
        o->autorelease();
        return o;
    }
    delete o;
    return nullptr;
}
template <class T>
T* create()
{
    return create<T>([](T* o) { return o->init(); });
}

// ---- Strings ---------------------------------------------------------------
// [NSString stringWithFormat:@"%@_%d", a, b]  ->  nsformat("%@_%d", a, b)
// Supports the printf specifiers the game uses (%@ %d %i %u %f %.Nf %s %x %%).
std::string nsformatv(std::string_view fmt, const std::vector<ax::Value>& args);
template <class... A>
std::string nsformat(std::string_view fmt, A&&... args)
{
    return nsformatv(fmt, std::vector<ax::Value>{ax::Value(std::forward<A>(args))...});
}

inline bool hasPrefix(std::string_view s, std::string_view p)
{
    return s.substr(0, p.size()) == p;
}
inline bool hasSuffix(std::string_view s, std::string_view p)
{
    return s.size() >= p.size() && s.substr(s.size() - p.size()) == p;
}
std::string lowercase(std::string_view s);
std::string uppercase(std::string_view s);
// [s componentsSeparatedByString:sep]
std::vector<std::string> split(std::string_view s, std::string_view sep);
// [s stringByReplacingOccurrencesOfString:a withString:b]
std::string replaceAll(std::string s, std::string_view from, std::string_view to);

// ---- Plist-shaped data (NSDictionary / NSArray from the game's plists) ------
// Missing keys return an empty Value, like messaging nil in ObjC.
const ax::Value& at(const ax::ValueMap& m, const std::string& key);
const ax::Value& at(const ax::ValueVector& v, size_t index);
const ax::ValueMap& asMap(const ax::Value& v);
const ax::ValueVector& asList(const ax::Value& v);
// [str isEqualToString:@"YES"] on a value that may be missing.
bool isYes(const ax::Value& v);

// ---- Randomness --------------------------------------------------------------
// arc4random_uniform(n): uniform in [0, n). arc4random() % n has the same use.
uint32_t randomUniform(uint32_t n);
// CCRANDOM_0_1()
float random01();
// CCRANDOM_MINUS1_1()
float randomMinus1To1();

// ---- Screen ------------------------------------------------------------------
// [[CCDirector sharedDirector] winSize]. The original was 480x320; wider
// screens report a larger width (see AppDelegate).
ax::Size winSize();
// Width of the stage the running scene lays itself out on, in points; 0 means the whole window. The
// battle uses the 4-inch iPhone layout (568 pt), centred in wider windows, and sets this so that
// winSize(), screenCenter() and the iPhone 5 check describe that stage.
void setStageWidth(float width);
// The battle stage width: the original's widest iPhone screen.
constexpr float kStageWidth = 568.0f;
// Middle of the visible area. Full-screen pictures that the original pinned to a screen edge are
// centred with it, so they sit evenly between the side fills on wide screens.
ax::Vec2 screenCenter();

// Sprite::create(file) for a full-screen loading or black image, with the given anchor point (set
// here, so don't change it afterwards). The game's images are sized for 4-inch iPhones (568 pt) or
// a bit wider (681 pt); black rectangles beside the picture, as children that follow its opacity,
// cover the rest of wider screens like a letterbox would. They never sit under the picture, so a
// fade darkens the whole screen at one rate.
ax::Sprite* fullScreenSprite(const std::string& file, const ax::Vec2& anchor = ax::Vec2(0.5f, 0.5f));
}  // namespace mm
