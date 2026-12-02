#!/usr/bin/env python3
"""Move a class's untranslated stubs into themed .cpp files.

  python3 tools/codegen/split_class.py Source/game/Game.cpp Game \
      Grass=grass,encounter,region,monster Visuals=camera,cloud,weather ...

Each GROUP=word,word... rule moves every method still containing TODO_PORT
whose selector contains one of the words (case-insensitive) into
<dir>/<Class><Group>.cpp. Methods matching no rule stay put. Translated
methods are never moved. Splits one big class so its parts can be
translated separately. Re-run `cmake -S . -B build` afterwards.
"""
from __future__ import annotations

import re
import sys
from pathlib import Path


def blocks(text: str):
    """Yield (start, end, tag) for each '// PORT:' method block."""
    for m in re.finditer(r"// PORT: ([-+]\[\S+ [^\]]+\])", text):
        start = m.start()
        brace = text.index("{", text.index("\n", start))
        depth, i = 0, brace
        while True:
            if text[i] == "{":
                depth += 1
            elif text[i] == "}":
                depth -= 1
                if depth == 0:
                    break
            i += 1
        yield start, i + 1, m.group(1)


def main() -> None:
    if len(sys.argv) < 4:
        raise SystemExit(__doc__)
    src = Path(sys.argv[1])
    cls = sys.argv[2]
    rules = []
    for r in sys.argv[3:]:
        group, words = r.split("=", 1)
        rules.append((group, [w.lower() for w in words.split(",") if w]))
    text = src.read_text()
    header = text[:text.index("namespace mm")]
    moved: dict[str, list[str]] = {g: [] for g, _ in rules}
    cuts = []
    for start, end, tag in blocks(text):
        body = text[start:end]
        if "TODO_PORT" not in body:
            continue
        sel = tag.split(" ", 1)[1].rstrip("]").lower()
        for group, words in rules:
            if any(w in sel for w in words):
                moved[group].append(body)
                cuts.append((start, end))
                break
    for start, end in sorted(cuts, reverse=True):
        rest = text[end:]
        text = text[:start] + rest.lstrip("\n")
    src.write_text(text)
    for group, bodies in moved.items():
        if not bodies:
            continue
        out = src.parent / f"{cls}{group}.cpp"
        existing = out.read_text() if out.exists() else None
        if existing:
            existing = existing.rstrip().removesuffix("}  // namespace mm").rstrip()
            out.write_text(existing + "\n\n" + "\n\n".join(bodies) + "\n\n}  // namespace mm\n")
        else:
            out.write_text(header + f"// {cls} methods: {group} (split by tools/codegen/split_class.py)\n\n"
                           "namespace mm\n{\n" + "\n\n".join(bodies) + "\n\n}  // namespace mm\n")
        print(f"{out.name}: {len(bodies)} methods")
    print(f"{src.name}: {sum(1 for _ in blocks(text))} methods left")


if __name__ == "__main__":
    main()
