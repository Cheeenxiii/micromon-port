#!/usr/bin/env python3
"""Report how much of the original game code the port covers.

  python3 tools/progress.py <classes.json> [--source Source] [--class Game]

A method counts as ported when the port's code carries a marker comment
  // PORT: -[Class selector]
and that function's body has no TODO_PORT left. Methods of classes outside
the "game" and "review" groups (engine, SDKs, online...) are not counted.
"""
from __future__ import annotations

import argparse
import collections
import json
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent / "re"))
from class_groups import group_of  # noqa: E402

MARK_RE = re.compile(r"//\s*PORT:\s*([-+])\[(\S+) ([^\]]+)\]")


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("classes", type=Path)
    ap.add_argument("--source", type=Path, default=Path(__file__).resolve().parent.parent / "Source")
    ap.add_argument("--class", dest="cls", help="list one class's methods")
    a = ap.parse_args()

    ported: set[tuple[str, str, str]] = set()
    stubbed: set[tuple[str, str, str]] = set()
    for f in [*a.source.rglob("*.cpp"), *a.source.rglob("*.h")]:
        text = f.read_text(errors="replace")
        if f.suffix == ".h":  # generated accessors are one-line, complete
            for m in MARK_RE.finditer(text):
                ported.add((m.group(1), m.group(2), m.group(3).strip()))
            continue
        marks = list(MARK_RE.finditer(text))
        for i, m in enumerate(marks):
            end = marks[i + 1].start() if i + 1 < len(marks) else len(text)
            key = (m.group(1), m.group(2), m.group(3).strip())
            (stubbed if "TODO_PORT" in text[m.end():end] else ported).add(key)

    data = json.loads(a.classes.read_text())
    total = collections.Counter()
    done = collections.Counter()
    for c in data["classes"]:
        if group_of(c["name"]) not in ("game", "review"):
            continue
        for kind, key in (("+", "class_methods"), ("-", "instance_methods")):
            for m in c[key]:
                if m["selector"] in (".cxx_destruct", "dealloc"):
                    continue
                total[c["name"]] += 1
                if (kind, c["name"], m["selector"]) in ported:
                    done[c["name"]] += 1
                if a.cls == c["name"]:
                    k = (kind, c["name"], m["selector"])
                    state = "ported" if k in ported else "stub" if k in stubbed else "-"
                    print(f"  {state:7} {kind}[{c['name']} {m['selector']}]")
    t, d = sum(total.values()), sum(done.values())
    print(f"Ported {d}/{t} game methods ({100 * d / max(t, 1):.1f}%), "
          f"{sum(1 for c in total if done[c] == total[c] and total[c])}/{len(total)} classes complete")
    for name, n in sorted(total.items(), key=lambda kv: -done[kv[0]])[:15]:
        if done[name]:
            print(f"  {name:28} {done[name]:4}/{n}")


if __name__ == "__main__":
    main()
