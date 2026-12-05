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
// [[CCDirector sharedDirector] winSize]: the original's 4-inch iPhone screen, 568x320 points.
ax::Size winSize();
// Middle of the screen.
ax::Vec2 screenCenter();

// [CCSprite spriteWithSpriteFrameName:]. In cocos2d 1.x release builds a missing frame gives an empty
// sprite, not nil; the game relies on it after purging the frame cache (an animation run on the sprite
// still shows the frames it holds). Axmol returns null instead.
ax::Sprite* spriteWithFrameName(std::string_view name);

// [CCMenuItemSprite setOpacity:]. In cocos2d 1.x it changes only the item's own images; Axmol cascades the
// opacity to every child, so an icon added on top of an item hidden this way would vanish with it.
void setItemImagesOpacity(ax::MenuItemSprite* item, uint8_t opacity);

// [[CCDirector sharedDirector] popSceneWithTransition:[CCTransitionFade class] duration:t]: pops the running
// scene and shows the one below through a fade to black, like the game's cocos2d 1.x director did.
void popSceneWithFade(float duration);

// Folder for the save and other files the game writes (iOS: the app's Documents folder). On Android it is
// the app's external files folder, Android/data/<package>/files, so the save can be copied over USB; a save
// left in the private folder by an older build is moved there once. Ends with '/'.
std::string writablePath();
}  // namespace mm
