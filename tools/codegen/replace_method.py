#!/usr/bin/env python3
"""Replace one generated method (found by its PORT tag) with new code.

  python3 replace_method.py Source/game/Event.cpp "-[Event loadGraphic]" new_code.cpp

The definition from the "// PORT: <tag>" line to the end of the function is
replaced by the contents of new_code.cpp (which should start with its own
"// PORT:" line). Used by the porting tools and handy for scripted edits.
"""
from __future__ import annotations

import re
import sys
from pathlib import Path


def replace(path: Path, tag: str, code: str) -> None:
    text = path.read_text()
    start = text.find(f"// PORT: {tag}")
    if start < 0:
        raise SystemExit(f"{tag} not found in {path}")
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
    end = i + 1
    path.write_text(text[:start] + code.rstrip() + text[end:])


if __name__ == "__main__":
    if len(sys.argv) != 4:
        raise SystemExit(__doc__)
    replace(Path(sys.argv[1]), sys.argv[2], Path(sys.argv[3]).read_text())
