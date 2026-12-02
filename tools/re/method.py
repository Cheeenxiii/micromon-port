#!/usr/bin/env python3
"""Print (or save) one lifted method, with Ghidra's declaration noise removed.

  python3 method.py <lifted dir> "-[Game interpretEvent:]" [-o out.m] [--stats]

Drops local variable declarations, stack-guard and zero-initialisation lines,
so the logic is easier to read while translating.
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

DECL_RE = re.compile(r"^\s*(?:undefined\d*|u?int|char|ID|bool|float|byte|cfstringStruct|CGPoint|CGSize|CGRect|SEL|"
                     r"double|u?longlong|u_int32_t|u?short|objc_super|__sigaction_u|undefined1)\b[\w\s*]*"
                     r"(?:\[\d+\])?;\s*$")
NOISE_RE = re.compile(r"stack_chk|^\s*\w+ = 0;\s*$|^\s*[a-zA-Z_]\w* = in_[qd]\d+\S*;\s*$|^\s*$")


def extract(lifted: Path, name: str) -> str | None:
    m = re.fullmatch(r"([-+])\[(\S+) (.+)\]", name)
    if not m:
        sys.exit("name must look like -[Class selector]")
    f = lifted / f"{m.group(2)}.m"
    if not f.is_file():
        return None
    text = f.read_text(errors="replace")
    head = f"// {name}  @"
    i = text.find(head)
    if i < 0:
        return None
    j = text.find("\n// ", i + len(head))
    while j >= 0 and not re.match(r"\n// [-+]\[", text[j:j + 6]):
        j = text.find("\n// ", j + 1)
    body = text[i:j if j >= 0 else len(text)]
    return "\n".join(l for l in body.splitlines() if not DECL_RE.match(l) and not NOISE_RE.search(l))


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("lifted", type=Path)
    ap.add_argument("names", nargs="+")
    ap.add_argument("-o", "--out", type=Path)
    ap.add_argument("--stats", action="store_true", help="only print line counts")
    a = ap.parse_args()
    chunks = []
    for n in a.names:
        body = extract(a.lifted, n)
        if body is None:
            print(f"not found: {n}", file=sys.stderr)
            continue
        if a.stats:
            print(f"{len(body.splitlines()):6} {n}")
        else:
            chunks.append(body)
    if chunks:
        out = "\n\n".join(chunks) + "\n"
        if a.out:
            a.out.write_text(out)
        else:
            sys.stdout.write(out)


if __name__ == "__main__":
    main()
