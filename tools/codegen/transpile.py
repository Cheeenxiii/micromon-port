#!/usr/bin/env python3
"""Mechanically translate simple lifted methods into the C++ skeleton.

  python3 tools/codegen/transpile.py <Class> [<Class> ...] [--dry-run] [--max-lines 40]

For each untranslated stub (TODO_PORT) of the given classes, takes the lifted
pseudo-ObjC (work/re/lifted/<Class>.m) and, if it only uses constructs this
tool understands, rewrites it to C++:
  [recv a:x b:y]       -> recv->aB(x, y)   (generator naming rule)
  [Cls sel]            -> Cls::sel()       (game classes)
  Foundation messages  -> mm::objc::<sel>(recv, ...)   (core/ObjC.h)
  cocos2d messages     -> Axmol calls (table below)
  self->ivar -> _ivar, @"s" -> std::string("s"), float literals, [super init]
Locals get `auto` at their first assignment. Anything unknown rejects the
method. Accepted methods replace their stub, the file is compiled, and
methods that break compilation are reverted. Each accepted method carries
"// PORT-AUTO:" so it can be reviewed later.
"""
from __future__ import annotations

import argparse
import json
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent.parent
WORK = ROOT.parent / "work" / "re"
sys.path.insert(0, str(ROOT / "tools" / "re"))
sys.path.insert(0, str(ROOT / "tools" / "codegen"))
from class_groups import group_of  # noqa: E402
from method import extract  # noqa: E402
from headers import method_name  # noqa: E402

REJECT_RE = re.compile(r"FloatVector|CONCAT\d|SUB\d|ZEXT|goto |in_[qds]\d|/\*\?\*/|_objc_msgSend|extraout|FixedToFP|"
                       r"FPToFixed|\._\d_\d_|\[16\]|NAN\(|\(undefined\d* \*\)|countByEnumerating|"
                       r"__return_storage|\*\(\w+ \*\)\(self \+|one of:|&cf_|_TFLog|NSLog|\bPTR_|field\d_0x|"
                       r"\bunaff_|\bLAB_|\bDAT_|\bUNK_|::retain|::release|::alloc|::init\(|stack")
LOCAL_RE = re.compile(r"\b(?:IVar\d+|[cibfu]Var\d+|pc?Var\d+|pIVar\d+|local_[0-9a-f]+|self_\d+|uVar\d+|lVar\d+|dVar\d+)\b")

# Foundation selectors -> mm::objc helper names.
FOUNDATION = {
    "objectForKey:": "objectForKey", "objectAtIndex:": "objectAtIndex", "count": "count", "intValue": "intValue",
    "floatValue": "floatValue", "boolValue": "boolValue", "isEqualToString:": "isEqualToString",
    "lowercaseString": "lowercaseString", "uppercaseString": "uppercaseString", "length": "length",
    "containsObject:": "containsObject", "componentsSeparatedByString:": "componentsSeparatedByString",
    "setObject:forKey:": "setObjectForKey", "removeObjectForKey:": "removeObjectForKey", "addObject:": "addObject",
    "removeObject:": "removeObject", "removeAllObjects": "removeAllObjects",
    "stringByAppendingString:": "stringByAppendingString",
}
# cocos2d instance selectors -> (Axmol method, how many args).
COCOS = {
    "setPosition:": "setPosition", "position": "getPosition", "setVisible:": "setVisible", "visible": "isVisible",
    "setOpacity:": "setOpacity", "opacity": "getOpacity", "setScale:": "setScale", "scale": "getScale",
    "setScaleX:": "setScaleX", "setScaleY:": "setScaleY", "setRotation:": "setRotation", "rotation": "getRotation",
    "setAnchorPoint:": "setAnchorPoint", "anchorPoint": "getAnchorPoint", "setColor:": "setColor", "color": "getColor",
    "setTag:": "setTag", "tag": "getTag", "getChildByTag:": "getChildByTag", "parent": "getParent",
    "contentSize": "getContentSize", "boundingBox": "getBoundingBox", "zOrder": "getLocalZOrder",
    "addChild:": "addChild", "addChild:z:": "addChild", "addChild:z:tag:": "addChild", "removeChild:cleanup:": "removeChild",
    "removeFromParentAndCleanup:": "removeFromParentAndCleanup", "removeAllChildrenWithCleanup:": "removeAllChildrenWithCleanup",
    "runAction:": "runAction", "stopAllActions": "stopAllActions", "stopAction:": "stopAction",
    "stopActionByTag:": "stopActionByTag", "setFlipX:": "setFlippedX", "setFlipY:": "setFlippedY",
    "setString:": "setString", "reorderChild:z:": "reorderChild", "setIsEnabled:": "setEnabled",
    "setIsTouchEnabled:": None, "unscheduleAllSelectors": "unscheduleAllCallbacks", "scheduleUpdate": "scheduleUpdate",
    "setContentSize:": "setContentSize", "setDisplayFrame:": "setSpriteFrame", "setTexture:": "setTexture",
    "textureRect": "getTextureRect", "setTextureRect:": "setTextureRect", "numberOfRunningActions": "getNumberOfRunningActions",
}
# cocos2d class selectors -> C++ expression template ({0}, {1}... are the args).
COCOS_CLASS = {
    ("CCSprite", "spriteWithFile:"): "ax::Sprite::create({0})",
    ("CCSprite", "spriteWithSpriteFrameName:"): "ax::Sprite::createWithSpriteFrameName({0})",
    ("CCNode", "node"): "ax::Node::create()",
    ("CCLayer", "node"): "ax::Layer::create()",
    ("CCScene", "node"): "ax::Scene::create()",
    ("NSString", "stringWithString:"): "std::string({0})",
    ("CCSkewBy", "actionWithDuration:skewX:skewY:"): "ax::SkewBy::create({0}, {1}, {2})",
    ("CCSkewTo", "actionWithDuration:skewX:skewY:"): "ax::SkewTo::create({0}, {1}, {2})",
    ("CCTintTo", "actionWithDuration:red:green:blue:"): "ax::TintTo::create({0}, {1}, {2}, {3})",
    ("CCBlink", "actionWithDuration:blinks:"): "ax::Blink::create({0}, {1})",
    ("CCJumpBy", "actionWithDuration:position:height:jumps:"): "ax::JumpBy::create({0}, {1}, {2}, {3})",
    ("CCTextureCache", "sharedTextureCache"): "ax::Director::getInstance()->getTextureCache()",
    ("CCLabelBMFont", "labelWithString:fntFile:"): "ax::Label::createWithBMFont({1}, {0})",
    ("CCMoveTo", "actionWithDuration:position:"): "ax::MoveTo::create({0}, {1})",
    ("CCMoveBy", "actionWithDuration:position:"): "ax::MoveBy::create({0}, {1})",
    ("CCScaleTo", "actionWithDuration:scale:"): "ax::ScaleTo::create({0}, {1})",
    ("CCScaleBy", "actionWithDuration:scale:"): "ax::ScaleBy::create({0}, {1})",
    ("CCFadeIn", "actionWithDuration:"): "ax::FadeIn::create({0})",
    ("CCFadeOut", "actionWithDuration:"): "ax::FadeOut::create({0})",
    ("CCFadeTo", "actionWithDuration:opacity:"): "ax::FadeTo::create({0}, {1})",
    ("CCDelayTime", "actionWithDuration:"): "ax::DelayTime::create({0})",
    ("CCRotateBy", "actionWithDuration:angle:"): "ax::RotateBy::create({0}, {1})",
    ("CCRotateTo", "actionWithDuration:angle:"): "ax::RotateTo::create({0}, {1})",
    ("CCRepeatForever", "actionWithAction:"): "ax::RepeatForever::create({0})",
    ("CCEaseIn", "actionWithAction:rate:"): "ax::EaseIn::create({0}, {1})",
    ("CCEaseOut", "actionWithAction:rate:"): "ax::EaseOut::create({0}, {1})",
    ("CCDirector", "sharedDirector"): "ax::Director::getInstance()",
    ("CCSpriteFrameCache", "sharedSpriteFrameCache"): "ax::SpriteFrameCache::getInstance()",
    ("SimpleAudioEngine", "sharedEngine"): "(&mm::Audio::shared())",
}
AUDIO = {"playEffect:": "playEffect", "playBackgroundMusic:": "playBackgroundMusic",
         "stopBackgroundMusic": "stopBackgroundMusic", "preloadEffect:": "preloadEffect"}


class Reject(Exception):
    pass


def parse_message(s: str, i: int) -> tuple[str, list[tuple[str, str]], int]:
    """Parse '[recv sel:arg sel:arg]' starting at s[i] == '['. Returns (recv, [(part, arg)], end)."""
    assert s[i] == "["
    j = i + 1
    depth = 0
    # receiver: up to the first space at depth 0
    start = j
    while j < len(s):
        c = s[j]
        if c in "([":
            depth += 1
        elif c in ")]":
            if depth == 0:
                break
            depth -= 1
        elif c == " " and depth == 0:
            break
        j += 1
    recv = s[start:j].strip()
    parts: list[tuple[str, str]] = []
    while j < len(s) and s[j] == " ":
        j += 1
    m = re.match(r"([A-Za-z_]\w*)(:?)", s[j:])
    if not m:
        raise Reject("bad message")
    if not m.group(2):
        parts.append((m.group(1), ""))
        j += m.end()
        while j < len(s) and s[j] == " ":
            j += 1
        if s[j] != "]":
            raise Reject("bad unary message")
        return recv, parts, j + 1
    while True:
        m = re.match(r"\s*([A-Za-z_]\w*):", s[j:])
        if not m:
            break
        name = m.group(1)
        j += m.end()
        depth, start, quote = 0, j, None
        while j < len(s):
            c = s[j]
            if quote:
                if c == "\\":
                    j += 2
                    continue
                if c == quote:
                    quote = None
            elif c in "\"'":
                quote = c
            elif c in "([{":
                depth += 1
            elif c in ")]}":
                if depth == 0:
                    break
                depth -= 1
            elif depth == 0 and re.match(r"\s+[A-Za-z_]\w*:", s[j:]):
                break
            j += 1
        parts.append((name, s[start:j].strip()))
    if j >= len(s) or s[j] != "]":
        raise Reject("unterminated message")
    return recv, parts, j + 1


class Ctx:
    def __init__(self, cls: str, base: str, classes: set[str], params: dict[str, str]):
        self.cls, self.base, self.classes, self.params = cls, base, classes, params


def tr_expr(s: str, ctx: Ctx) -> str:
    out, i = [], 0
    while i < len(s):
        if s[i] == "[" and (i == 0 or not (s[i - 1].isalnum() or s[i - 1] in "_)]")):
            recv, parts, end = parse_message(s, i)
            out.append(tr_message(recv, parts, ctx))
            i = end
        else:
            out.append(s[i])
            i += 1
    return "".join(out)


def tr_message(recv: str, parts: list[tuple[str, str]], ctx: Ctx) -> str:
    sel = "".join(p + (":" if a or len(parts) > 1 or (len(parts) == 1 and a != "") else "") for p, a in parts)
    if len(parts) == 1 and parts[0][1] == "":
        sel = parts[0][0]
    args = [tr_expr(a, ctx) for _, a in parts if a != ""]
    recv_t = tr_expr(recv, ctx)
    if "@selector" in " ".join(args):
        if sel in ("schedule:interval:", "schedule:") and recv == "self":
            m = re.fullmatch(r"@selector\((\w+)(:?)\)", args[0])
            if not m:
                raise Reject("selector arg")
            call = f"{method_name(m.group(1) + m.group(2))}({'dt' if m.group(2) else ''})"
            interval = f", {args[1]}" if len(args) > 1 else ""
            return f'this->schedule([this](float dt) {{ (void)dt; {call}; }}{interval}, "{m.group(1)}")'
        if sel == "unschedule:" and recv == "self":
            m = re.fullmatch(r"@selector\((\w+):?\)", args[0])
            if not m:
                raise Reject("selector arg")
            return f'this->unschedule("{m.group(1)}")'
        raise Reject("selector argument")
    # class receivers
    if sel == "stringWithFormat:" and recv == "NSString":
        return f"mm::nsformat({', '.join(args)})"
    if re.fullmatch(r"[A-Z]\w*", recv) and not LOCAL_RE.fullmatch(recv) and recv not in ctx.params.values():
        key = (recv, sel)
        if key in COCOS_CLASS:
            return COCOS_CLASS[key].format(*args)
        if recv in ctx.classes and group_of(recv) in ("game", "review", "online"):
            return f"{recv}::{method_name(sel)}({', '.join(args)})"
        raise Reject(f"class message {recv} {sel}")
    if recv == "super":
        return f"{ctx.base}::{method_name(sel)}({', '.join(args)})"
    if sel in FOUNDATION:
        return f"mm::objc::{FOUNDATION[sel]}({', '.join([recv_t] + args)})"
    target = "this" if recv == "self" else f"({recv_t})"
    if sel in COCOS:
        if COCOS[sel] is None:
            return "(void)0"
        return f"{target}->{COCOS[sel]}({', '.join(args)})"
    if sel in AUDIO and "Audio::shared" in recv_t:
        return f"mm::Audio::shared().{AUDIO[sel]}({', '.join(args)})"
    return f"{target}->{method_name(sel)}({', '.join(args)})"


def float_literals(s: str) -> str:
    return re.sub(r"\b0x[0-9a-f]{1,8} /\*(-?[\d.]+(?:e-?\d+)?)f\*/", lambda m: (m.group(1) if "." in m.group(1) or "e" in m.group(1) else m.group(1) + ".0") + "f", s)


def transpile_body(lifted: str, sig: str, ctx: Ctx, is_init: bool) -> str:
    lines = lifted.splitlines()
    body_start = next(i for i, l in enumerate(lines) if l.strip() == "{")
    body = lines[body_start + 1:]
    while body and body[-1].strip() != "}":
        body.pop()
    body = body[:-1]
    text = "\n".join(body)
    if REJECT_RE.search(text):
        raise Reject("artifact")
    text = re.sub(r"^\s*local_\w+\.(super_class|receiver) = .*;\n", "", text, flags=re.M)
    for p, n in ctx.params.items():
        text = re.sub(rf"\b{p}\b", n, text)
    if is_init:
        m = re.search(r"self = \[super (init\w*[^\]]*)\];", text)
        if not m:
            raise Reject("init without super")
        sup = tr_message("super", parse_message("[super " + m.group(1) + "]", 0)[1], ctx)
        text = text.replace(m.group(0), f"if (!{sup})\n    return false;")
        text = re.sub(r"if \(self (?:!= 0|!= \(ID\)0x0)\) \{", "{", text)
        text = re.sub(r"\breturn self;", "return true;", text)
    else:
        text = re.sub(r"\breturn self;", "return this;", text)
    if re.search(r"\bself\s*=", text):
        raise Reject("self reassigned")
    text = re.sub(r"\bself->(\w+)", r"_\1", text)
    text = re.sub(r"\(ID\)", "", text)
    if re.search(r"\([A-Za-z_]\w*\s*\*\)", text):
        raise Reject("cast")
    text = re.sub(r'@"((?:[^"\\]|\\.)*)"', r'std::string("\1")', text)
    text = float_literals(text)
    text = tr_expr(text, ctx)
    if re.search(r"\b0x[0-9a-f]{6,}\b", text):
        raise Reject("raw constant")
    # locals: `auto` on the first assignment, which must be at statement level.
    seen: set[str] = set()
    out = []
    for line in text.splitlines():
        m = re.match(r"(\s*)(" + LOCAL_RE.pattern + r") = (.*)$", line)
        if m and m.group(2) not in seen:
            seen.add(m.group(2))
            line = f"{m.group(1)}auto {m.group(2)} = {m.group(3)}"
        else:
            for v in LOCAL_RE.findall(line):
                if v not in seen:
                    raise Reject(f"local used before assignment: {v}")
        out.append(line)
    text = "\n".join(out)
    if re.search(r"\bself\b", text):
        text = re.sub(r"\bself\b", "this", text)
    return f"{sig}\n{{\n{text}\n}}"


def stub_blocks(text: str):
    for m in re.finditer(r"// PORT: ([-+]\[(\S+) ([^\]]+)\])[^\n]*\n", text):
        start = m.start()
        brace = text.index("{", m.end())
        depth, i = 0, brace
        while True:
            if text[i] == "{":
                depth += 1
            elif text[i] == "}":
                depth -= 1
                if depth == 0:
                    break
            i += 1
        yield start, m.end(), brace, i + 1, m.group(1), m.group(3)


def compile_file(cpp: Path) -> tuple[bool, str]:
    p = subprocess.run([sys.executable, "-I", str(ROOT / "tools" / "check_compile.py"), str(cpp)],
                       capture_output=True, text=True, cwd=ROOT)
    return p.returncode == 0, p.stdout + p.stderr


def process_class(cls: str, data: dict, max_lines: int, dry: bool) -> tuple[int, int, dict]:
    classes = {c["name"] for c in data["classes"]}
    cinfo = next(c for c in data["classes"] if c["name"] == cls)
    folder = "stubs" if group_of(cls) == "online" else "game"
    cpps = [ROOT / "Source" / folder / f"{cls}.cpp"] + sorted((ROOT / "Source" / folder).glob(f"{cls}[A-Z]*.cpp"))
    header = (ROOT / "Source" / folder / f"{cls}.h").read_text()
    base = re.search(rf"class {cls} : public ([\w:]+)", header).group(1)
    reasons: dict[str, int] = {}
    accepted = tried = 0
    for cpp in cpps:
        if not cpp.exists():
            continue
        text = cpp.read_text()
        cands = []
        for start, after_marker, brace, end, tag, sel in stub_blocks(text):
            block = text[start:end]
            if f"[{cls} " not in tag:
                continue  # another class's method (e.g. a file matched by the split-file glob)
            if "TODO_PORT" not in block or not block.count("TODO_PORT();") == 1:
                continue
            body_lines = [l for l in text[brace + 1:end - 1].splitlines() if l.strip()]
            if any(("TODO_PORT" not in l and not l.strip().startswith(("return", "ax::", "TODO"))) for l in body_lines):
                continue  # partially translated by hand: leave it
            lifted = extract(WORK / "lifted", tag)
            tried += 1
            if not lifted or len(lifted.splitlines()) > max_lines:
                reasons["too long/missing"] = reasons.get("too long/missing", 0) + 1
                continue
            sig = text[after_marker:brace].strip()
            pnames = re.findall(r"(\w+)\s*(?:,|$)", sig[sig.index("(") + 1:sig.rindex(")")]) if "(" in sig else []
            params = {f"param_{i + 3}": n for i, n in enumerate(pnames)}
            try:
                code = transpile_body(lifted, sig, Ctx(cls, base, classes, params), sel.startswith("init"))
            except Reject as e:
                key = str(e).split(":")[0]
                reasons[key] = reasons.get(key, 0) + 1
                continue
            except Exception as e:  # parser corner cases
                reasons["parser"] = reasons.get("parser", 0) + 1
                continue
            cands.append((start, end, f"// PORT: {tag}\n// PORT-AUTO: tools/codegen/transpile.py (review)\n{code}", tag))
        if not cands or dry:
            accepted += len(cands)
            continue
        original = text
        live = list(cands)
        for _attempt in range(12):
            t = original
            for start, end, code, tag in sorted(live, key=lambda c: -c[0]):
                t = t[:start] + code + t[end:]
            if '#include "core/ObjC.h"' not in t:
                t = t.replace("using namespace ax;", '#include "core/Audio.h"\n#include "core/ObjC.h"\n#include "game/All.h"\n\nusing namespace ax;', 1)
            cpp.write_text(t)
            ok, log = compile_file(cpp)
            if ok:
                break
            bad_lines = {int(n) for n in re.findall(rf"{re.escape(cpp.name)}:(\d+):\d+: error", log)}
            if not bad_lines:
                live = []
                continue
            # find which inserted methods contain the error lines
            keep = []
            for c in live:
                idx = t.find(c[2])
                if idx < 0:
                    continue
                first = t[:idx].count("\n") + 1
                last = first + c[2].count("\n")
                if not any(first <= b <= last for b in bad_lines):
                    keep.append(c)
            if len(keep) == len(live):  # error outside inserted code: give up on this file
                live = []
            else:
                reasons["compile"] = reasons.get("compile", 0) + len(live) - len(keep)
                live = keep
        else:
            cpp.write_text(original)
            live = []
        if not live:
            cpp.write_text(original)
        accepted += len(live)
    return accepted, tried, reasons


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("classes", nargs="+")
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--max-lines", type=int, default=60)
    a = ap.parse_args()
    data = json.loads((WORK / "classes.json").read_text())
    total_ok = total = 0
    allreasons: dict[str, int] = {}
    for cls in a.classes:
        ok, tried, reasons = process_class(cls, data, a.max_lines, a.dry_run)
        total_ok += ok
        total += tried
        for k, v in reasons.items():
            allreasons[k] = allreasons.get(k, 0) + v
        print(f"{cls:28} {ok:4}/{tried}")
    print(f"TOTAL {total_ok}/{total} accepted;  rejections: {dict(sorted(allreasons.items(), key=lambda kv: -kv[1]))}")


if __name__ == "__main__":
    main()
