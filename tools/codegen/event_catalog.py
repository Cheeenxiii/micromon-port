#!/usr/bin/env python3
"""Catalogue every event action Type used by the game's event scripts.

  python3 event_catalog.py <converted assets dir> -o <out dir>

Reads EventActionsData_SYSTEM.plist (the runtime scripts) and writes:
  event_actions.json  - per Type: count, keys with how often each appears,
                        sample values, example events
  event_actions.md    - the same as a readable table, most used first
The event interpreter's handlers are written from this list.
"""
from __future__ import annotations

import argparse
import collections
import json
import plistlib
from pathlib import Path


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("assets", type=Path)
    ap.add_argument("-o", "--out", type=Path, required=True)
    ap.add_argument("--file", default="EventActionsData_SYSTEM.plist")
    a = ap.parse_args()

    events = plistlib.load(open(a.assets / a.file, "rb"))
    count = collections.Counter()
    keys: dict[str, collections.Counter] = collections.defaultdict(collections.Counter)
    samples: dict[str, dict[str, list]] = collections.defaultdict(lambda: collections.defaultdict(list))
    examples: dict[str, list[str]] = collections.defaultdict(list)
    for name, actions in events.items():
        if not isinstance(actions, list):
            continue
        for act in actions:
            if not isinstance(act, dict):
                continue
            t = str(act.get("Type", "?"))
            count[t] += 1
            if len(examples[t]) < 5 and name not in examples[t]:
                examples[t].append(name)
            for k, v in act.items():
                if k == "Type":
                    continue
                keys[t][k] += 1
                sv = v if isinstance(v, (str, int, float, bool)) else json.dumps(v, default=str)[:80]
                if len(samples[t][k]) < 6 and sv not in samples[t][k]:
                    samples[t][k].append(sv)

    out = {t: {"count": n, "keys": dict(keys[t]), "samples": {k: v for k, v in samples[t].items()},
               "examples": examples[t]} for t, n in count.most_common()}
    a.out.mkdir(parents=True, exist_ok=True)
    (a.out / "event_actions.json").write_text(json.dumps(out, indent=1, default=str))

    lines = [f"# Event action types ({len(count)} types, {sum(count.values())} uses in {len(events)} events)", "",
             "| Type | Uses | Keys (uses) | Example events |", "|---|---|---|---|"]
    for t, n in count.most_common():
        ks = ", ".join(f"{k} ({c})" for k, c in keys[t].most_common())
        lines.append(f"| {t} | {n} | {ks} | {', '.join(examples[t][:3])} |")
    (a.out / "event_actions.md").write_text("\n".join(lines) + "\n")
    print(f"{len(count)} action types, {sum(count.values())} uses, {len(events)} events -> {a.out}")


if __name__ == "__main__":
    main()
