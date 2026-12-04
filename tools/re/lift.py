#!/usr/bin/env python3
"""Rewrite Ghidra's decompiled C of Objective-C methods into readable pseudo-ObjC.

  python3 lift.py work/re/decomp work/re/lifted

Rewrites:
  _objc_msgSend(r,"a:b:",x,y)            -> [r a:x b:y]
  _objc_msgSendSuper2(&local,"init")      -> [super init]
  __Class_sel_(r,"sel",...)  (resolved)   -> [r sel...]
  (ID)&objc::class_t::Foo                 -> Foo
  *(T *)(self + Foo::ivar)                -> self->ivar
  &cf_Hello                               -> @"Hello"
  param_1 / param_2                       -> self / _cmd
  0x42c80000 (float-looking constants)    -> 0x42c80000 /*100.0f*/
  [CCSequence actions:a,b,0] (variadic)    -> [CCSequence actions:a, b, nil]
"""
from __future__ import annotations

import re
import struct
import sys
from pathlib import Path

HEADER_RE = re.compile(r"^// ([-+])\[(\S+) (.+)\]  @ (0x[0-9a-f]+)$", re.M)
IDENT_CALL_RE = re.compile(r"\b([A-Za-z_][\w:]*)\s*\(")


def split_args(s: str, start: int) -> tuple[list[str], int] | None:
    """Parse a call's argument list starting just after '('. Returns (args, index after ')')."""
    depth, i, cur, args, quote = 0, start, [], [], None
    while i < len(s):
        ch = s[i]
        if quote:
            cur.append(ch)
            if ch == "\\":
                cur.append(s[i + 1]); i += 2; continue
            if ch == quote:
                quote = None
        elif ch in "\"'":
            quote = ch; cur.append(ch)
        elif ch in "([{":
            depth += 1; cur.append(ch)
        elif ch in ")]}":
            if depth == 0:
                if ch != ")":
                    return None
                a = "".join(cur).strip()
                if a or args:
                    args.append(a)
                return args, i + 1
            depth -= 1; cur.append(ch)
        elif ch == "," and depth == 0:
            args.append("".join(cur).strip()); cur = []
        else:
            cur.append(ch)
        i += 1
    return None


SEL_LITERAL_RE = re.compile(r'"([A-Za-z_][\w:]*)"')
# Keyword parts whose argument is a SEL (passed by the decompiler as a plain string).
SEL_KEYWORDS = {"schedule", "unschedule", "performSelector", "selector", "action", "callback", "sel"}


# selector -> list of possible argument layouts; each layout is a list of
# (kind, words) per argument, where kind is "f" (float), "struct:<Name>", "d", or "w".
SELECTOR_LAYOUTS: dict[str, list[list[tuple[str, int]]]] = {}


def _parse_type(enc: str, i: int) -> tuple[str, int, int]:
    """Parse one ObjC type at enc[i]. Returns (kind, size_in_bytes, next_index)."""
    while i < len(enc) and enc[i] in "rnNoORV":
        i += 1
    c = enc[i]
    if c == "{":
        depth, j = 0, i
        while True:
            if enc[j] == "{":
                depth += 1
            elif enc[j] == "}":
                depth -= 1
                if depth == 0:
                    break
            j += 1
        body = enc[i + 1:j]
        name, _, fields = body.partition("=")
        size, k = 0, 0
        while k < len(fields):
            _, fsz, k = _parse_type(fields, k)
            align = min(4, fsz) or 1
            size = (size + align - 1) // align * align + fsz
            while k < len(fields) and fields[k].isdigit():
                k += 1
        return f"struct:{name}", (size + 3) // 4 * 4, j + 1
    if c == "[":
        j = enc.index("]", i)
        return "w", 4, j + 1
    if c == "^":
        _, _, j = _parse_type(enc, i + 1)
        return "w", 4, j
    if c == "b":
        j = i + 1
        while j < len(enc) and enc[j].isdigit():
            j += 1
        return "w", 4, j
    size = {"c": 1, "C": 1, "s": 2, "S": 2, "B": 1, "q": 8, "Q": 8, "d": 8}.get(c, 4)
    kind = {"f": "f", "d": "d"}.get(c, "w")
    return kind, size, i + 1


def parse_layout(types: str) -> list[tuple[str, int]] | None:
    try:
        out, i, idx = [], 0, 0
        while i < len(types):
            kind, size, i = _parse_type(types, i)
            while i < len(types) and types[i].isdigit():
                i += 1
            if idx >= 3:  # skip return type, self, _cmd
                out.append((kind, max(1, (size + 3) // 4)))
            idx += 1
        return out
    except (IndexError, ValueError):
        return None


def load_layouts(classes_json: dict) -> None:
    for c in classes_json["classes"] + classes_json["categories"]:
        for m in c["instance_methods"] + c["class_methods"]:
            if m["selector"] and m["types"]:
                lay = parse_layout(m["types"])
                if lay is not None and lay not in SELECTOR_LAYOUTS.setdefault(m["selector"], []):
                    SELECTOR_LAYOUTS[m["selector"]].append(lay)


def float_lit(a: str) -> str:
    m = re.fullmatch(r"(0x[0-9a-f]{1,8})(?: /\*[^*]*\*/)?", a)
    if m:
        v = struct.unpack("<f", struct.pack("<I", int(m.group(1), 16)))[0]
        return f"{v:g}f"
    if a == "0":
        return "0.0f"
    return a


STRUCT_MAKERS = {"CGPoint": "ccp", "CGSize": "CGSizeMake", "CGRect": "CGRectMake",
                 "_ccColor3B": "ccc3", "_ccColor4B": "ccc4", "_ccColor4F": "ccc4f"}


def group_args(sel: str, args: list[str]) -> list[str] | None:
    """Regroup softfp-split words into one expression per declared argument."""
    for lay in SELECTOR_LAYOUTS.get(sel, []):
        if len(lay) == len(args):
            return [float_lit(a) if kind == "f" else a for a, (kind, _) in zip(args, lay)]
        if sum(w for _, w in lay) == len(args):
            out, k = [], 0
            for kind, words in lay:
                chunk = args[k:k + words]
                k += words
                if kind.startswith("struct:"):
                    name = kind[7:]
                    floats = name in ("CGPoint", "CGSize", "CGRect", "_ccColor4F", "_ccVertex2F", "_ccTex2F")
                    vals = [float_lit(x) for x in chunk] if floats else chunk
                    maker = STRUCT_MAKERS.get(name)
                    out.append(f"{maker}({', '.join(vals)})" if maker else "{" + ", ".join(vals) + "}")
                elif kind == "f":
                    out.append(float_lit(chunk[0]))
                elif kind == "d" and words == 2:
                    out.append(f"DOUBLE({chunk[0]}, {chunk[1]})")
                else:
                    out.append(chunk[0])
            return out
    return None


# Variadic selectors: "nil" lists end with a nil argument, "format" calls take
# one argument per conversion in their format string (the last fixed argument).
VARIADIC_NIL = {
    "actions:", "menuWithItems:", "arrayWithObjects:", "initWithObjects:", "setWithObjects:",
    "dictionaryWithObjectsAndKeys:", "initWithObjectsAndKeys:", "layerWithLayers:", "initWithLayers:",
    "itemWithTarget:selector:items:", "initWithTarget:selector:items:",
    "alignItemsInColumns:", "alignItemsInRows:",
}
VARIADIC_FORMAT = {
    "stringWithFormat:", "initWithFormat:", "appendFormat:", "stringByAppendingFormat:",
    "localizedStringWithFormat:", "predicateWithFormat:", "raise:format:",
}
FORMAT_SPEC_RE = re.compile(r"%(?:%|[-+ #0-9.]*(?:\*[-+ #0-9.]*)?(?:hh|h|ll|l|q|L|z|t|j)?[@diouxXeEfgGcsSpaAC])")
# softfp passes a double vararg in r2:r3 as two words; the decompiler shows both halves.
SPLIT_DOUBLE_RE = re.compile(r"SUB84\((.+),0\)")
VARARG_STATS = {"nil": 0, "nil_open": 0, "format": 0, "format_short": 0, "format_unknown": 0}


def join_split_doubles(args: list[str]) -> list[str]:
    out, k = [], 0
    while k < len(args):
        m = SPLIT_DOUBLE_RE.fullmatch(args[k])
        if m and k + 1 < len(args) and m.group(1) in args[k + 1] and ">> 0x20" in args[k + 1]:
            out.append(m.group(1)); k += 2
        else:
            out.append(args[k]); k += 1
    return out


def format_text(arg: str) -> str | None:
    m = re.fullmatch(r"&(cf_\w+)", arg)
    if m:
        cands = CF_BY_SANITIZED.get(m.group(1)) or ([CFSTRINGS[m.group(1)]] if m.group(1) in CFSTRINGS else [])
        return cands[0] if len(cands) == 1 else None
    m = re.fullmatch(r"(?:\(\w+ \*?\))?(0x[0-9a-f]{5,8})", arg)
    if m:
        return CFSTRINGS.get(f"@0x{int(m.group(1), 16):x}")
    return None


NIL_ARG_RE = re.compile(r"(?:\([\w\s*]+\)\s*)?(?:0|0x0|nil)")


def variadic_tail(sel: str, fixed: list[str], extra: list[str]) -> str:
    """Rebuild the variadic part of a call: ", a, b, nil" (or a marker when it is incomplete)."""
    if sel in VARIADIC_NIL:
        known = None
        if extra and NIL_COUNT_RE.fullmatch(extra[-1]):
            known = int(NIL_COUNT_RE.fullmatch(extra.pop()).group(1)) - len(fixed)
        if fixed and NIL_ARG_RE.fullmatch(fixed[-1]):  # the list is empty
            VARARG_STATS["nil"] += 1
            return ""
        for k, a in enumerate(extra):
            if NIL_ARG_RE.fullmatch(a):
                VARARG_STATS["nil"] += 1
                return "".join(f", {x}" for x in extra[:k]) + ", nil"
        if known is not None and len(extra) >= known:
            VARARG_STATS["nil"] += 1
            return "".join(f", {x}" for x in extra[:known]) + ", nil"
        VARARG_STATS["nil_open"] += 1
        return "".join(f", {x}" for x in extra) + ", /*? no nil*/"
    extra = join_split_doubles(extra)
    fmt = format_text(fixed[-1]) if fixed else None
    if fmt is None:
        VARARG_STATS["format_unknown"] += 1
        return "".join(f", {x}" for x in extra)
    want = sum(1 + m.group(0).count("*") for m in FORMAT_SPEC_RE.finditer(fmt) if m.group(0) != "%%")
    if len(extra) < want:
        VARARG_STATS["format_short"] += 1
        return "".join(f", {x}" for x in extra) + f", /*? {want - len(extra)} missing*/"
    VARARG_STATS["format"] += 1
    return "".join(f", {x}" for x in extra[:want])


def selector_call(sel: str, recv: str, args: list[str]) -> str | None:
    parts = sel.split(":")
    ncolon = sel.count(":")
    if sel in VARIADIC_NIL or sel in VARIADIC_FORMAT:
        fixed, extra = args[:ncolon], args[ncolon:]
        if len(fixed) == ncolon:
            if sel in VARIADIC_NIL and NIL_ARG_RE.fullmatch(fixed[-1]):
                fixed[-1] = "nil"
            call = selector_call_fixed(sel, recv, fixed)
            if call is not None:
                return call[:-1] + variadic_tail(sel, fixed, extra) + "]"
    return selector_call_fixed(sel, recv, args)


def selector_call_fixed(sel: str, recv: str, args: list[str]) -> str | None:
    parts = sel.split(":")
    ncolon = sel.count(":")
    if ncolon != len(args) or SELECTOR_LAYOUTS.get(sel):
        grouped = group_args(sel, args)
        if grouped is None and len(args) > ncolon:
            # objc_msgSend is variadic: Ghidra often appends stale registers.
            # Try trimming trailing words until a declared layout fits.
            for n in range(len(args) - 1, ncolon - 1, -1):
                grouped = group_args(sel, args[:n])
                if grouped is not None:
                    break
        if grouped is not None:
            args = grouped
    if len(args) > ncolon:
        args = args[:ncolon]  # stale registers beyond the declared arguments
    elif len(args) < ncolon:
        args = args + ["/*?*/"] * (ncolon - len(args))  # argument set outside the visible code
    if ncolon == 0:
        return f"[{recv} {sel}]"
    pieces = []
    for name, arg in zip(parts[:-1], args):
        if SEL_LITERAL_RE.fullmatch(arg) and (name in SEL_KEYWORDS or name.lower().endswith("selector")):
            arg = f"@selector({arg[1:-1]})"
        pieces.append(f"{name}:{arg}")
    return f"[{recv} {' '.join(pieces)}]"


def is_msgsend_name(name: str) -> bool:
    return (name.startswith("_objc_msgSend") or name.startswith("objc_msgSend")
            or (name.startswith("__") and name.endswith("_")) or ("::" in name and name.endswith("_")))


# Selectors the compiler cached in locals within the current method
# (e.g. local_ec0 = "isEqualToString:"; ... _objc_msgSend(x, local_ec0, @"Dialog")).
SEL_VARS: dict[str, str] = {}


def rewrite_calls(s: str) -> str:
    out, i = [], 0
    while True:
        m = IDENT_CALL_RE.search(s, i)
        if not m:
            out.append(s[i:]); break
        name = m.group(1)
        parsed = split_args(s, m.end())
        if not parsed or not is_msgsend_name(name):
            out.append(s[i:m.end()]); i = m.end(); continue
        args, end = parsed
        args = [rewrite_calls(a) for a in args]
        repl = None
        if len(args) >= 2 and args[1] in SEL_VARS:
            args[1] = f'"{SEL_VARS[args[1]]}"'
        if len(args) >= 2 and re.fullmatch(r'"[A-Za-z_][\w:]*"', args[1]):
            sel = args[1][1:-1]
            recv = args[0]
            if "Super" in name:
                recv = "super"
            elif "_stret" in name and len(args) >= 3:  # struct return: (out, recv, sel, ...)
                repl = None
            repl = selector_call(sel, recv, args[2:])
        elif "_stret" in name and len(args) >= 3 and re.fullmatch(r'"[A-Za-z_][\w:]*"', args[2]):
            repl = selector_call(args[2][1:-1], args[1], args[3:])
            if repl:
                repl = f"{args[0]} = {repl}"
        if repl is None:
            out.append(s[i:m.start()] + f"{name}({', '.join(args)})")
        else:
            out.append(s[i:m.start()] + repl)
        i = end
    return "".join(out)


def nice_float(hexstr: str) -> str | None:
    v = int(hexstr, 16)
    if not (0x3C000000 <= v <= 0x4F000000 or 0xBC000000 <= v <= 0xCF000000):
        return None
    f = struct.unpack("<f", struct.pack("<I", v))[0]
    for digits in range(0, 4):
        if abs(round(f, digits) - f) < 1e-6 * max(1.0, abs(f)):
            return f"{round(f, digits):g}f"
    return None


CFSTRINGS: dict[str, str] = {}


def objc_string_literal(s: str) -> str:
    esc = s.replace("\\", "\\\\").replace('"', '\\"').replace("\n", "\\n").replace("\t", "\\t")
    return f'@"{esc}"'


CF_BY_SANITIZED: dict[str, list[str]] = {}


def index_cfstrings() -> None:
    """The decompiler prints labels with non-identifier characters replaced by '_'."""
    for label, text in CFSTRINGS.items():
        key = re.sub(r"[^A-Za-z0-9_]", "_", label)
        if text not in CF_BY_SANITIZED.setdefault(key, []):
            CF_BY_SANITIZED[key].append(text)


def cfstring(label: str) -> str:
    cands = CF_BY_SANITIZED.get(label) or ([CFSTRINGS[label]] if label in CFSTRINGS else [])
    if len(cands) == 1:
        return objc_string_literal(cands[0])
    if cands:  # several strings share this sanitized label: list them all
        return f"{objc_string_literal(cands[0])} /*one of: {' | '.join(objc_string_literal(c) for c in cands[:6]).replace('*/', '* /')}*/"
    return "&" + label  # unknown: keep Ghidra's label rather than guess


# SetVarArgCalls.java leaves this comment before a nil-terminated list whose end the
# decompiler lost: the message has that many arguments before its nil (read from the
# ARM code). It is passed on to selector_call as a last pseudo-argument.
NIL_MARK_RE = re.compile(r"[ \t]*/\* varargs: (\d+) arguments before the nil \*/\n")
NIL_COUNT_RE = re.compile(r"__nil_after_(\d+)")


def mark_nil_ends(body: str) -> str:
    while (m := NIL_MARK_RE.search(body)):
        count = int(m.group(1))
        body = body[:m.start()] + body[m.end():]
        stmt_end = body.find(";", m.start())
        for c in IDENT_CALL_RE.finditer(body, m.start()):
            if c.start() > stmt_end:
                break
            parsed = split_args(body, c.end())
            if not parsed or not is_msgsend_name(c.group(1)):
                continue
            args, end = parsed
            if len(args) > 2 and args[1].strip('"') in VARIADIC_NIL:
                old = [a for a in args if NIL_COUNT_RE.fullmatch(a)]
                if old:  # two branches share the call: keep the longer list
                    count = max(count, int(NIL_COUNT_RE.fullmatch(old[0]).group(1)))
                    args = [a for a in args if not NIL_COUNT_RE.fullmatch(a)]
                body = body[:c.start()] + f"{c.group(1)}({','.join(args + [f'__nil_after_{count}'])})" + body[end:]
                break
    return body


def lift_method(body: str) -> str:
    body = mark_nil_ends(body)
    # Locals holding a selector, assigned exactly once in this method.
    assigns = re.findall(r"\b(\w+) = \"([A-Za-z_][\w:]*)\";", body)
    counts: dict[str, int] = {}
    for var, _ in assigns:
        counts[var] = counts.get(var, 0) + 1
    SEL_VARS.clear()
    SEL_VARS.update({v: s for v, s in assigns if counts[v] == 1})
    body = re.sub(r"\b__stdcall_softfp\s+", "", body)
    had_self_param = re.search(r"\bparam_1\b", body) is not None
    body = re.sub(r"\bparam_1\b", "self", body)
    body = re.sub(r"\bparam_2\b", "_cmd", body)
    if had_self_param:  # Ghidra sometimes also declares a local named self
        body = re.sub(r"\n  ID self;\n", "\n", body, count=1)
    body = re.sub(r"\*\((\w+) \*\)PTR__(\w+)_[0-9a-f]{8}\b", r"\2", body)
    body = re.sub(r"\bPTR__(\w+)_[0-9a-f]{8}\b", r"&\1", body)
    body = re.sub(r"\(ID\)\s*&objc::class_t::(\w+)", r"\1", body)
    body = re.sub(r"&objc::class_t::(\w+)", r"\1", body)
    body = re.sub(r"\(ID\)\s*&_OBJC_CLASS___(\w+)", r"\1", body)
    body = re.sub(r"&_OBJC_CLASS___(\w+)", r"\1", body)
    # *(T *)(x + Cls::ivar)  ->  x->ivar
    body = re.sub(r"\*\([\w\s]+\*\)\(([\w.>-]+) \+ \w+::(\w+)\)", r"\1->\2", body)
    body = re.sub(r"\(([\w.>-]+) \+ \w+::(\w+)\)", r"&\1->\2", body)
    body = rewrite_calls(body)
    body = re.sub(r"&(cf_\w+)", lambda m: cfstring(m.group(1)), body)
    # Raw CFString pointers (e.g. [CCSprite spriteWithFile:0x288118]).
    body = re.sub(r"(?<![\w.])0x([0-9a-f]{5,8})\b(?! /\*)",
                  lambda m: objc_string_literal(CFSTRINGS[f"@0x{int(m.group(1), 16):x}"])
                  if f"@0x{int(m.group(1), 16):x}" in CFSTRINGS else m.group(0), body)
    body = re.sub(r"\b0x[0-9a-f]{8}\b", lambda m: m.group(0) + (f" /*{nf}*/" if (nf := nice_float(m.group(0))) else ""), body)
    body = re.sub(r"\n/\* Function Stack Size: 0x[0-9a-f]+ bytes \*/\n", "\n", body)
    return body


def lift_file(text: str) -> str:
    heads = list(HEADER_RE.finditer(text))
    out = []
    for k, h in enumerate(heads):
        end = heads[k + 1].start() if k + 1 < len(heads) else len(text)
        kind, cls, sel, addr = h.groups()
        body = text[h.end():end]
        out.append(f"// {kind}[{cls} {sel}]  @ {addr}{lift_method(body)}")
    return "".join(out) if heads else text


def main() -> None:
    import argparse
    import json
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("src", type=Path, help="folder of DecompileList .c files")
    ap.add_argument("dst", type=Path, help="output folder for .m files")
    ap.add_argument("--cfstrings", type=Path, help="JSON label->string map from DumpCFStrings.java")
    ap.add_argument("--classes", type=Path, help="classes.json from objc_dump.py (for argument layouts)")
    a = ap.parse_args()
    src, dst = a.src, a.dst
    if a.cfstrings:
        CFSTRINGS.update(json.loads(a.cfstrings.read_text()))
        index_cfstrings()
    if a.classes:
        load_layouts(json.loads(a.classes.read_text()))
    dst.mkdir(parents=True, exist_ok=True)
    n = 0
    for f in sorted(src.glob("*.c")):
        (dst / (f.stem + ".m")).write_text(lift_file(f.read_text(errors="replace")))
        n += 1
    print(f"lifted {n} files -> {dst}")
    st = VARARG_STATS
    print(f"variadic calls: {st['nil']} nil-terminated lists complete, {st['nil_open']} without nil; "
          f"{st['format']} format calls complete, {st['format_short']} short, "
          f"{st['format_unknown']} with an unknown format")


if __name__ == "__main__":
    main()
