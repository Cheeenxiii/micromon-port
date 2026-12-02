#!/usr/bin/env python3
"""Generate the C++ skeleton of the whole game from classes.json.

  python3 tools/codegen/headers.py <classes.json> [--source Source] [--force]

For every class in the "game"/"review" groups (Source/game/) and "online"
group (Source/stubs/), writes <Class>.h and <Class>.cpp:
  - base class: the Axmol equivalent of the ObjC superclass
  - members for every ivar (private; free to change when a class is translated)
  - one method per selector with C++ types taken from the type encoding
    (object types guessed from the selector words; see obj_type())
  - property accessors fully generated (they count as ported)
  - other methods as stubs: "// PORT: -[Class sel]" + TODO_PORT()
Also writes Source/game/Forward.h (forward declarations of all classes).

Existing files are never overwritten unless --force is given, so translated
code is safe. Classes ported by hand elsewhere (HAND_PORTED) are skipped.
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "re"))
from class_groups import group_of  # noqa: E402

# Classes already ported by hand (their files live in core/ and world/).
HAND_PORTED: dict[str, str] = {}  # every class is generated; hand work goes into the generated files

ENGINE = {
    "NSObject": "ax::Object", "CCNode": "ax::Node", "CCLayer": "ax::Layer", "CCScene": "ax::Scene",
    "CCSprite": "ax::Sprite", "CCLayerColor": "ax::LayerColor", "CCLayerGradient": "ax::LayerGradient",
    "CCMenu": "ax::Menu", "CCMenuItem": "ax::MenuItem", "CCMenuItemImage": "ax::MenuItemImage",
    "CCMenuItemSprite": "ax::MenuItemSprite", "CCMenuItemLabel": "ax::MenuItemLabel",
    "CCMenuItemToggle": "ax::MenuItemToggle", "CCLabelBMFont": "ax::Label", "CCLabelTTF": "ax::Label",
    "CCParticleSystem": "ax::ParticleSystem", "CCParticleSystemQuad": "ax::ParticleSystemQuad",
    "CCSpriteBatchNode": "ax::SpriteBatchNode", "CCSpriteFrame": "ax::SpriteFrame", "CCTexture2D": "ax::Texture2D",
    "CCAnimation": "ax::Animation", "CCAction": "ax::Action", "CCActionInterval": "ax::ActionInterval",
    "CCActionInstant": "ax::ActionInstant", "CCFiniteTimeAction": "ax::FiniteTimeAction",
    "CCTMXTiledMap": "ax::TMXTiledMap", "CCTMXLayer": "ax::TMXLayer", "CCTMXObjectGroup": "ax::TMXObjectGroup",
    "CCRenderTexture": "ax::RenderTexture", "CCProgressTimer": "ax::ProgressTimer",
    "CCTransitionScene": "ax::TransitionScene", "CCMotionStreak": "ax::MotionStreak",
    "CCParallaxNode": "ax::ParallaxNode", "CCRepeatForever": "ax::RepeatForever", "CCSequence": "ax::Sequence",
    "CCAnimate": "ax::Animate",
}
REPLACED = {"SneakyJoystick": "ax::Node*", "SneakyJoystickSkinnedBase": "ax::Node*", "SneakyButton": "ax::Node*",
            "SneakyButtonSkinnedBase": "ax::Node*", "FontLabel": "ax::Label*", "ZFont": "void*",
            "AWTextureFilter": "ax::Node*", "AWTextureEffect": "ax::Node*", "AWScreenshot": "ax::Node*"}
DATA = {"NSString": "std::string", "NSMutableString": "std::string", "NSDictionary": "ax::ValueMap",
        "NSMutableDictionary": "ax::ValueMap", "NSArray": "ax::ValueVector", "NSMutableArray": "ax::ValueVector",
        "NSNumber": "ax::Value", "NSValue": "ax::Value", "NSDate": "double", "NSData": "std::string",
        "NSSet": "ax::ValueVector", "NSMutableSet": "ax::ValueVector"}
SCALARS = {"c": "bool", "C": "unsigned char", "B": "bool", "i": "int", "I": "unsigned int", "s": "short",
           "S": "unsigned short", "l": "int", "L": "unsigned int", "q": "int64_t", "Q": "uint64_t", "f": "float",
           "d": "double", "*": "const char*", "#": "void*", ":": "SEL_NAME", "v": "void"}
STRUCTS = {"CGPoint": "ax::Vec2", "CGSize": "ax::Size", "CGRect": "ax::Rect", "_ccColor3B": "ax::Color3B",
           "_ccColor4B": "ax::Color4B", "_ccColor4F": "ax::Color4F", "_ccTime": "float"}
CPP_KEYWORDS = {"delete", "new", "default", "register", "operator", "template", "class", "union", "this", "throw",
                "namespace", "friend", "private", "public", "protected", "virtual", "explicit", "export", "auto",
                "and", "or", "not", "xor", "bool", "int", "float", "char", "double", "short", "long", "signed",
                "unsigned", "void", "volatile", "const", "static", "inline", "typename", "using", "goto", "switch"}
# ObjC overrides that map onto Axmol virtuals: selector -> declaration.
VIRTUALS = {
    "init": "bool init() override", "onEnter": "void onEnter() override", "onExit": "void onExit() override",
    "onEnterTransitionDidFinish": "void onEnterTransitionDidFinish() override",
    "onExitTransitionDidStart": "void onExitTransitionDidStart() override", "cleanup": "void cleanup() override",
    "update:": "void update(float dt) override", "setPosition:": "void setPosition(const ax::Vec2& position) override",
    "setVisible:": "void setVisible(bool visible) override", "setOpacity:": "void setOpacity(uint8_t opacity) override",
    "setColor:": "void setColor(const ax::Color3B& color) override",
}
SKIP = {".cxx_destruct", "dealloc", "description", "draw", "visit"}

STR_WORDS = ("string", "name", "text", "direction", "file", "type", "animation", "key", "suffix", "format", "title",
             "message", "path", "trigger", "sound", "music", "effect", "bgm", "portrait", "mode", "map", "label",
             "category", "element", "operation", "condition", "target", "which", "id", "word", "switch")
DICT_WORDS = ("data", "info", "dict", "stats", "properties", "options", "settings", "attributes", "details")
LIST_WORDS = ("array", "list", "items", "events", "frames", "lines", "values", "monsters", "party", "skills",
              "rewards", "quests", "slots", "objects", "entries")


def words(part: str) -> list[str]:
    return [w.lower() for w in re.findall(r"[A-Z]?[a-z]+|[A-Z]+(?![a-z])", part)]


def obj_type_from_words(ws: list[str]) -> str:
    """Guess the C++ type of an untyped ObjC object from the words naming it."""
    last = ws[-1] if ws else ""
    for group, t in ((LIST_WORDS, "ax::ValueVector"), (DICT_WORDS, "ax::ValueMap"), (STR_WORDS, "std::string")):
        if last in group or (last.rstrip("s") + "s") in group:
            return t
    if any(w in DICT_WORDS for w in ws):
        return "ax::ValueMap"
    if any(w in STR_WORDS for w in ws):
        return "std::string"
    if last in ("number", "value", "amount", "count", "level"):
        return "ax::Value"
    return "ax::Object*"


def map_class(name: str, classes: set[str]) -> str:
    if name in DATA:
        return DATA[name]
    if name in ENGINE:
        return ENGINE[name] + "*"
    if name in REPLACED:
        return REPLACED[name]
    if name in classes:
        g = group_of(name)
        if g in ("game", "review", "online") or name in HAND_PORTED:
            return f"{name}*"
        if g == "engine" and name.startswith("CC"):
            return f"ax::Node* /*{name}*/"
        return f"void* /*{name}*/"
    return f"void* /*{name}*/"


def parse_types(enc: str) -> list[str]:
    """Split a method type encoding into its type strings (return, self, _cmd, args...)."""
    out, i = [], 0
    while i < len(enc):
        while i < len(enc) and enc[i] in "rnNoORV":
            i += 1
        j = i
        if j >= len(enc):
            break
        if enc[j] == "@" and j + 1 < len(enc) and enc[j + 1] == '"':
            j = enc.index('"', j + 2) + 1
        elif enc[j] in "{([":
            close = {"{": "}", "(": ")", "[": "]"}[enc[j]]
            depth = 0
            while True:
                if enc[j] == enc[i]:
                    depth += 1
                elif enc[j] == close:
                    depth -= 1
                    if depth == 0:
                        j += 1
                        break
                j += 1
        elif enc[j] == "^":
            j += 1
            if enc[j] in "{(":
                close = "}" if enc[j] == "{" else ")"
                j = enc.index(close, j) + 1
            else:
                j += 1
        elif enc[j] == "b":
            j += 1
            while j < len(enc) and enc[j].isdigit():
                j += 1
        else:
            j += 1
        out.append(enc[i:j])
        while j < len(enc) and enc[j].isdigit():
            j += 1
        i = j
    return out


def cpp_type(enc: str, classes: set[str], hint_words: list[str]) -> str:
    m = re.fullmatch(r'@"([A-Za-z_]\w*)(?:<[^>]*>)?"', enc)
    if m:
        return map_class(m.group(1), classes)
    if enc == "@":
        return obj_type_from_words(hint_words)
    if enc in SCALARS:
        return SCALARS[enc]
    m = re.match(r"\{([^=}]*)", enc)
    if m:
        return STRUCTS.get(m.group(1), "ax::Value /*struct*/")
    if enc.startswith("^"):
        return "void*"
    return "int"


def method_name(sel: str) -> str:
    parts = [p for p in sel.split(":") if p]
    name = parts[0] + "".join(p[:1].upper() + p[1:] for p in parts[1:]) if parts else sel
    return name + "_" if name in CPP_KEYWORDS else name


def pass_type(t: str) -> str:
    return f"const {t}&" if t in ("std::string", "ax::ValueMap", "ax::ValueVector", "ax::Value", "ax::Vec2",
                                  "ax::Size", "ax::Rect", "ax::Color3B", "ax::Color4B", "ax::Color4F") else t


def default_return(t: str) -> str:
    return "" if t == "void" else (" return nullptr;" if t.endswith("*") else " return {};")


def gen_class(cls: dict, classes: set[str], stub: bool) -> tuple[str, str, int, int]:
    name = cls["name"]
    sup = cls["superclass"]
    if sup in ENGINE:
        base = ENGINE[sup]
    elif sup in classes and (group_of(sup) in ("game", "review", "online") or sup in HAND_PORTED):
        base = sup
    else:
        base = "ax::Object"
    include_base = base if base in classes else None

    props = {}
    for p in cls["properties"]:
        attrs = p["attributes"].split(",")
        ptype = attrs[0][1:]
        ivar = next((a[1:] for a in attrs if a.startswith("V")), None)
        getter = next((a[1:] for a in attrs if a.startswith("G")), p["name"])
        setter = next((a[1:] for a in attrs if a.startswith("S")),
                      "set" + p["name"][:1].upper() + p["name"][1:] + ":")
        readonly = "R" in attrs
        props[p["name"]] = (ptype, ivar, getter, None if readonly else setter)
    accessor_sels = {}
    for pname, (ptype, ivar, getter, setter) in props.items():
        accessor_sels[getter] = ("get", pname)
        if setter:
            accessor_sels[setter] = ("set", pname)

    decls, defs = [], []
    n_methods = n_accessors = 0
    used_names: dict[str, str] = {}
    for kind, key in (("-", "instance_methods"), ("+", "class_methods")):
        for m in cls[key]:
            sel = m["selector"]
            if sel in SKIP:
                continue
            tag = f"{kind}[{name} {sel}]"
            types = parse_types(m["types"] or "v")
            parts = [p for p in sel.split(":") if p] or [sel]
            ret_hint = words(parts[0])
            ret = cpp_type(types[0], classes, ret_hint) if types else "void"
            args = []
            for i, enc in enumerate(types[3:]):
                kw = parts[i] if i < len(parts) else f"arg{i}"
                aw = words(kw)
                an = (aw[-1] if aw else f"arg{i}") + str(i)
                args.append((pass_type(cpp_type(enc, classes, aw)), an))
            # Property accessors: generated, typed from the property declaration.
            if kind == "-" and sel in accessor_sels and props[accessor_sels[sel][1]][1]:
                what, pname = accessor_sels[sel]
                ptype, ivar, _, _ = props[pname]
                t = cpp_type(ptype, classes, words(pname))
                mname = method_name(sel)
                if what == "get" and t in ("std::string", "ax::ValueMap", "ax::ValueVector", "ax::Value"):
                    # By reference: the original mutates these (NSMutable*) in place.
                    decls.append(f"    {t}& {mname}() {{ return _{ivar}; }}  // PORT: {tag} (generated)")
                    decls.append(f"    const {t}& {mname}() const {{ return _{ivar}; }}")
                elif what == "get":
                    decls.append(f"    {t} {mname}() const {{ return _{ivar}; }}  // PORT: {tag} (generated)")
                else:
                    decls.append(f"    void {mname}({pass_type(t)} v) {{ _{ivar} = v; }}  // PORT: {tag} (generated)")
                n_accessors += 1
                continue
            if kind == "-" and sel in VIRTUALS and not (sel == "init" and base == "ax::Object"):
                decl = VIRTUALS[sel]
                sig = decl.replace(" override", "")
                mname = re.search(r"(\w+)\(", sig).group(1)
                rtype = sig.split(" ")[0]
                params = sig[sig.index("(") + 1:sig.rindex(")")]
                decls.append(f"    {decl};  // {tag}")
                argnames = ", ".join(p.split(" ")[-1] for p in params.split(", ") if p)
                call = f"{base}::{mname}({argnames});"
                # Always chain to the engine: skipping e.g. Node::onEnter leaves the node paused.
                body = f"    TODO_PORT();\n    {'return ' if rtype == 'bool' else ''}{call}"
                defs.append((tag, m, f"{rtype} {name}::{mname}({params})", body))
                n_methods += 1
                continue
            mname = method_name(sel)
            if mname in used_names and used_names[mname] != kind:
                mname += "Static" if kind == "+" else "Instance"
            used_names[mname] = kind
            if sel.startswith("init"):
                ret = "bool"
            if kind == "+" and sel.startswith("shared") and ":" not in sel:
                ret = f"{name}*"  # singleton accessor (+sharedData, +sharedManager...)
            if kind == "+" and sel == "scene":
                ret = "ax::Scene*"  # cocos2d convention: +scene builds a scene holding the layer
            if kind == "+" and sel == "node":
                ret = f"{name}*"
            static = "static " if kind == "+" else ""
            params = ", ".join(f"{t} {n}" for t, n in args)
            decls.append(f"    {static}{ret} {mname}({params});  // {tag}")
            body = "    TODO_PORT();" + default_return(ret) if not stub else ("   " + default_return(ret)).rstrip() or "    "
            defs.append((tag, m, f"{ret} {name}::{mname}({params})", body))
            n_methods += 1

    ivars = []
    for iv in cls["ivars"]:
        t = cpp_type(iv["type"] or "@", classes, words(iv["name"]))
        init = "{}" if not t.endswith("*") else "{nullptr}"
        ivars.append(f"    {t} _{iv['name']}{init};  // {iv['type']} @+{iv['offset']}")

    folder = "stubs" if stub else "game"
    h = ["#pragma once",
         f"// Port of {name} (ObjC superclass {cls['superclass']}, group {group_of(name)}).",
         "// Skeleton generated by tools/codegen/headers.py; translated by hand from",
         f"// the lifted code (work/re/lifted/{name}.m). See docs/PORTING.md.",
         "", '#include "core/Compat.h"', '#include "game/Forward.h"']
    if include_base:
        h.append(f'#include "{HAND_PORTED.get(include_base) or (folder_of(include_base) + "/" + include_base + ".h")}"')
    h += ["", "namespace mm", "{", f"class {name} : public {base}", "{", "public:",
          f"    {name}() = default;", f"    ~{name}() override = default;", ""]
    h += decls
    h += ["", "protected:"] + (ivars or ["    // (no ivars)"]) + ["};", "}  // namespace mm", ""]

    c = [f'#include "{folder}/{name}.h"', "", "using namespace ax;", "", "namespace mm", "{"]
    for tag, m, sig, body in defs:
        marker = f"// PORT: {tag}  @ {m['imp']}" if not stub else f"// STUB (online feature): {tag}"
        c += [marker, sig, "{", body, "}", ""]
    c += ["}  // namespace mm", ""]
    return "\n".join(h), "\n".join(c), n_methods, n_accessors


_FOLDERS: dict[str, str] = {}


def folder_of(name: str) -> str:
    return _FOLDERS.get(name, "game")


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("classes", type=Path)
    ap.add_argument("--source", type=Path, default=Path(__file__).resolve().parent.parent.parent / "Source")
    ap.add_argument("--force", action="store_true", help="overwrite existing files")
    a = ap.parse_args()
    data = json.loads(a.classes.read_text())
    classes = {c["name"] for c in data["classes"]}
    todo = [c for c in data["classes"] if group_of(c["name"]) in ("game", "review", "online")
            and c["name"] not in HAND_PORTED]
    for c in todo:
        _FOLDERS[c["name"]] = "stubs" if group_of(c["name"]) == "online" else "game"

    fwd = ["#pragma once", "// Forward declarations of every ported class (generated by tools/codegen/headers.py).",
           "", "namespace mm", "{"]
    fwd += [f"class {n};" for n in sorted({c["name"] for c in todo} | set(HAND_PORTED))]
    fwd += ["}  // namespace mm", ""]
    (a.source / "game").mkdir(parents=True, exist_ok=True)
    (a.source / "stubs").mkdir(parents=True, exist_ok=True)
    (a.source / "game" / "Forward.h").write_text("\n".join(fwd))

    written = skipped = methods = accessors = 0
    for c in todo:
        stub = group_of(c["name"]) == "online"
        h, cpp, nm, na = gen_class(c, classes, stub)
        methods += nm
        accessors += na
        d = a.source / ("stubs" if stub else "game")
        for path, text in ((d / f"{c['name']}.h", h), (d / f"{c['name']}.cpp", cpp)):
            if path.exists() and not a.force:
                skipped += 1
                continue
            path.write_text(text)
            written += 1
    print(f"{len(todo)} classes: {methods} method stubs, {accessors} generated accessors; "
          f"{written} files written, {skipped} kept")


if __name__ == "__main__":
    main()
