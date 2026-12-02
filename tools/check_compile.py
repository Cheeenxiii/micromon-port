#!/usr/bin/env python3
"""Compile individual source files without touching the shared build.

  python3 tools/check_compile.py Source/game/Event.cpp [more.cpp ...]

Uses build/compile_commands.json (configure with
-DCMAKE_EXPORT_COMPILE_COMMANDS=ON) and runs each file's compiler command
with -fsyntax-only, so files can be checked while a build is running.
Exit status is non-zero if any file fails; errors are printed.
"""
from __future__ import annotations

import json
import shlex
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


def main() -> None:
    db_path = ROOT / "build" / "compile_commands.json"
    if not db_path.is_file():
        sys.exit("build/compile_commands.json missing: configure with -DCMAKE_EXPORT_COMPILE_COMMANDS=ON")
    db = {str(Path(e["file"]).resolve()): e for e in json.loads(db_path.read_text())}
    failed = 0
    for arg in sys.argv[1:]:
        f = str(Path(arg).resolve())
        entry = db.get(f)
        if not entry:
            print(f"{arg}: not in compile_commands.json (new file? re-run cmake configure)")
            failed += 1
            continue
        cmd = shlex.split(entry["command"]) if "command" in entry else list(entry["arguments"])
        # Drop the output file and replace compilation by a syntax check.
        out = []
        skip = False
        for c in cmd:
            if skip:
                skip = False
                continue
            if c == "-o":
                skip = True
                continue
            if c == "-c":
                continue
            out.append(c)
        out.insert(1, "-fsyntax-only")
        p = subprocess.run(out, cwd=entry["directory"], capture_output=True, text=True)
        if p.returncode != 0:
            failed += 1
            print(f"FAIL {arg}\n{p.stderr}")
        else:
            print(f"ok   {arg}")
    sys.exit(1 if failed else 0)


if __name__ == "__main__":
    main()
