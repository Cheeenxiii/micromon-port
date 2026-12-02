#!/usr/bin/env python3
"""Generate a C++ scaffold for one original Objective-C class.

  python3 skeleton.py <classes.json> <ClassName> [--lifted <dir>] [-o <dir>]

Writes <ClassName>.h / <ClassName>.cpp with:
  - the class deriving from the Axmol equivalent of its superclass
  - every ivar as a member with a mapped C++ type
  - every method as a declaration plus a stub whose comment names the original
    selector, its address and the lifted source file to translate from
Each stub carries a "// PORT: -[Class sel]" marker; progress.py counts the
markers whose body no longer contains TODO_PORT.
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "re"))
from class_groups import group_of  # noqa: E402

# cocos2d-iphone 1.x -> Axmol base classes.
BASES = {
    "NSObject": "ax::Object", "CCNode": "ax::Node", "CCLayer": "ax::Layer", "CCScene": "ax::Scene",
    "CCSprite": "ax::Sprite", "CCLayerColor": "ax::LayerColor", "CCMenu": "ax::Menu",
    "CCMenuItem": "ax::MenuItem", "CCMenuItemImage": "ax::MenuItemImage", "CCMenuItemSprite": "ax::MenuItemSprite",
    "CCLabelBMFont": "ax::Label", "CCLabelTTF": "ax::Label", "CCParticleSystemQuad": "ax::ParticleSystemQuad",
    "CCSpriteBatchNode": "ax::SpriteBatchNode", "CCActionInterval": "ax::ActionInterval",
    "CCActionInstant": "ax::ActionInstant", "CCTransitionScene": "ax::TransitionScene",
}

# ObjC ivar type encoding -> C++ member type.
OBJC_TYPES = {
    "NSString": "std::string", "NSMutableString": "std::string",
    "NSArray": "ax::ValueVector", "NSMutableArray": "ax::ValueVector",
    "NSDictionary": "ax::ValueMap", "NSMutableDictionary": "ax::ValueMap",
    "NSNumber": "ax::Value", "NSValue": "ax::Value", "NSDate": "double",
}
SCALARS = {"c": "char", "C": "unsigned char", "B": "bool", "i": "int", "I": "unsigned int", "s": "short",
           "S": "unsigned short", "l": "int", "L": "unsigned int", "q": "int64_t", "Q": "uint64_t",
           "f": "float", "d": "double", "*": "const char*", "#": "void* /*Class*/", ":": "void* /*SEL*/"}
STRUCTS = {"CGPoint": "ax::Vec2", "CGSize": "ax::Size", "CGRect": "ax::Rect", "_ccColor3B": "ax::Color3B",
           "_ccColor4B": "ax::Color4B", "_ccColor4F": "ax::Color4F", "_NSRange": "std::pair<size_t, size_t>"}


def cpp_type(enc: str | None, classes: set[str]) -> str:
    if not enc:
        return "/*unknown*/ void*"
    m = re.fullmatch(r'@"([A-Za-z_]\w*)(?:<[^>]*>)?"', enc)
    if m:
        name = m.group(1)
        if name in OBJC_TYPES:
            return OBJC_TYPES[name]
        if name in BASES:
            return BASES[name] + "*"
        if name.startswith("CC"):
            return f"ax::{name[2:]}*"
        return f"{name}*" if name in classes else f"/*{name}*/ ax::Object*"
    if enc == "@":
        return "ax::Object* /*id*/"
    if enc in SCALARS:
        return SCALARS[enc]
    m = re.match(r"\{([^=}]*)", enc)
    if m:
        return STRUCTS.get(m.group(1), f"/*struct {m.group(1)}*/ char[16]")
    if enc.startswith("^"):
        return "void* /*" + enc + "*/"
    return f"/*{enc}*/ int"


def return_type(types: str | None, classes: set[str]) -> str:
    """C++ return type from a method type encoding such as 'f8@0:4' or '@"NSString"8@0:4'."""
    if not types:
        return "void"
    t = types.lstrip("rnNoORV")
    if t.startswith("v"):
        return "void"
    if t.startswith("{"):
        depth = 0
        for i, ch in enumerate(t):
            depth += ch == "{"
            depth -= ch == "}"
            if depth == 0:
                return cpp_type(t[:i + 1], classes)
    m = re.match(r'(@"[^"]*"|@|\^?[a-zA-Z*#:?])', t)
    return cpp_type(m.group(1), classes) if m else "void"


def method_name(sel: str) -> str:
    parts = [p for p in sel.split(":") if p]
    if not parts:
        return sel
    return parts[0] + "".join(p[:1].upper() + p[1:] for p in parts[1:])


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("classes", type=Path)
    ap.add_argument("name")
    ap.add_argument("--lifted", default="work/re/lifted", help="lifted .m folder to reference in comments")
    ap.add_argument("-o", "--out", type=Path, default=Path("."))
    a = ap.parse_args()

    data = json.loads(a.classes.read_text())
    all_names = {c["name"] for c in data["classes"]}
    cls = next((c for c in data["classes"] if c["name"] == a.name), None)
    if not cls:
        sys.exit(f"no class {a.name}")
    base = BASES.get(cls["superclass"]) or (cls["superclass"] if cls["superclass"] in all_names else "ax::Object")
    grp = group_of(a.name)

    h = [f"#pragma once", f"// Port of {a.name} (superclass {cls['superclass']}, group: {grp}).",
         f"// Generated scaffold: tools/codegen/skeleton.py. Translate each stub from",
         f"// {a.lifted}/{a.name}.m, then delete its TODO_PORT line.", "", '#include "axmol.h"', "",
         "#include <string>", "", "namespace mm", "{", f"class {a.name} : public {base}", "{", "public:"]
    cpp = [f'#include "{a.name}.h"', "", "using namespace ax;", "", "namespace mm", "{"]
    seen = set()
    for kind, key in (("+", "class_methods"), ("-", "instance_methods")):
        for m in cls[key]:
            sel = m["selector"]
            if sel in (".cxx_destruct", "dealloc") or (kind, sel) in seen:
                continue
            seen.add((kind, sel))
            nargs = sel.count(":")
            name = method_name(sel)
            args = ", ".join(f"ax::Value arg{i}" for i in range(nargs))
            static = "static " if kind == "+" else ""
            ret = return_type(m["types"], all_names)
            if name in ("init", "initWithFile") or name.startswith("init"):
                ret = "bool"  # Axmol convention: init* returns success
            h.append(f"    {static}{ret} {name}({args});  // {kind}[{a.name} {sel}]")
            cpp += [f"// PORT: {kind}[{a.name} {sel}]  @ {m['imp']}  types {m['types']}",
                    f"{ret} {a.name}::{name}({args})", "{", f"    TODO_PORT();  // see {a.name}.m", "}", ""]
    h += ["", "private:"]
    for iv in cls["ivars"]:
        h.append(f"    {cpp_type(iv['type'], all_names)} _{iv['name']}{{}};  // {iv['type']} @ +{iv['offset']}")
    h += ["};", "}  // namespace mm", ""]
    cpp += ["}  // namespace mm", ""]
    a.out.mkdir(parents=True, exist_ok=True)
    (a.out / f"{a.name}.h").write_text("\n".join(h))
    (a.out / f"{a.name}.cpp").write_text("\n".join(cpp))
    print(f"{a.name}: {len(seen)} methods, {len(cls['ivars'])} ivars -> {a.out}")


if __name__ == "__main__":
    main()
