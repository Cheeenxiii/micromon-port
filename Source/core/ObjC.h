#pragma once
// Foundation-style helpers used by mechanically translated code
// (tools/codegen/transpile.py). Each NSString/NSDictionary/NSArray/NSNumber
// message the original sends to plist-shaped data becomes an overloaded free
// function, so the C++ overload picks the right behaviour for std::string,
// ax::Value, ax::ValueMap and ax::ValueVector — like ObjC's dynamic dispatch.
// Missing values behave like nil (empty / zero), as messaging nil did.

#include "core/Compat.h"

namespace mm::objc
{
using ax::Value;
using ax::ValueMap;
using ax::ValueVector;

inline const std::string& str(const std::string& s)
{
    return s;
}
inline std::string str(const Value& v)
{
    return v.getType() == Value::Type::NONE ? std::string() : v.asString();
}
inline std::string str(const char* s)
{
    return s ? s : "";
}

// -objectForKey:
inline const Value& objectForKey(const ValueMap& m, const std::string& k)
{
    return mm::at(m, k);
}
inline const Value& objectForKey(const Value& m, const std::string& k)
{
    return mm::at(mm::asMap(m), k);
}
// -objectAtIndex:
inline const Value& objectAtIndex(const ValueVector& v, int i)
{
    return mm::at(v, static_cast<size_t>(i));
}
inline const Value& objectAtIndex(const Value& v, int i)
{
    return mm::at(mm::asList(v), static_cast<size_t>(i));
}
// -count
inline int count(const ValueVector& v)
{
    return static_cast<int>(v.size());
}
inline int count(const ValueMap& m)
{
    return static_cast<int>(m.size());
}
inline int count(const Value& v)
{
    if (v.getType() == Value::Type::VECTOR)
        return static_cast<int>(v.asValueVector().size());
    if (v.getType() == Value::Type::MAP)
        return static_cast<int>(v.asValueMap().size());
    return 0;
}
// -intValue / -floatValue / -boolValue (NSString or NSNumber)
inline int intValue(const Value& v)
{
    return v.getType() == Value::Type::NONE ? 0 : v.asInt();
}
inline int intValue(const std::string& s)
{
    return Value(s).asInt();
}
inline float floatValue(const Value& v)
{
    return v.getType() == Value::Type::NONE ? 0.0f : v.asFloat();
}
inline float floatValue(const std::string& s)
{
    return Value(s).asFloat();
}
inline bool boolValue(const Value& v)
{
    return v.getType() == Value::Type::NONE ? false : v.asBool();
}
inline bool boolValue(const std::string& s)
{
    return Value(s).asBool();
}
// -isEqualToString:
template <class A, class B>
bool isEqualToString(const A& a, const B& b)
{
    return str(a) == str(b);
}
// -lowercaseString / -uppercaseString / -length
template <class A>
std::string lowercaseString(const A& a)
{
    return mm::lowercase(str(a));
}
template <class A>
std::string uppercaseString(const A& a)
{
    return mm::uppercase(str(a));
}
template <class A>
int length(const A& a)
{
    return static_cast<int>(str(a).size());
}
// -containsObject:
inline bool containsObject(const ValueVector& v, const Value& x)
{
    for (const auto& e : v)
        if (e == x)
            return true;
    return false;
}
inline bool containsObject(const Value& v, const Value& x)
{
    return containsObject(mm::asList(v), x);
}
// -componentsSeparatedByString:
template <class A>
ValueVector componentsSeparatedByString(const A& a, const std::string& sep)
{
    ValueVector out;
    for (auto& s : mm::split(str(a), sep))
        out.emplace_back(s);
    return out;
}
// -setObject:forKey: / -removeObjectForKey: / -addObject: / -removeObject: / -removeAllObjects
inline void setObjectForKey(ValueMap& m, const Value& v, const std::string& k)
{
    m[k] = v;
}
inline void removeObjectForKey(ValueMap& m, const std::string& k)
{
    m.erase(k);
}
inline void addObject(ValueVector& v, const Value& x)
{
    v.push_back(x);
}
inline void removeObject(ValueVector& v, const Value& x)
{
    for (auto it = v.begin(); it != v.end();)
        it = (*it == x) ? v.erase(it) : it + 1;
}
inline void removeAllObjects(ValueVector& v)
{
    v.clear();
}
inline void removeAllObjects(ValueMap& m)
{
    m.clear();
}
// -stringByAppendingString:
template <class A, class B>
std::string stringByAppendingString(const A& a, const B& b)
{
    return str(a) + str(b);
}
}  // namespace mm::objc
