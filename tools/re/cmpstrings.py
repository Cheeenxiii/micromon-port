#!/usr/bin/env python3
"""Compare, method by method, the strings the original code loads with the string literals of the port.

  python3 cmpstrings.py <Mobimon binary> Source/game/Foo.cpp [more .cpp ...] [--objdump PATH]

Each `// PORT: -[Class sel]` method of the given files is matched with the same method in the binary.
"binary-only" lists CFStrings the ARM code loads that the C++ never uses (a dropped branch, a key
replaced by another, a list Ghidra cut short); "cpp-only" lists literals the original never loads
(an invented key or file name). Literals in file-level helpers count for every method. Scheduler keys
show up as cpp-only and are expected. Numbers and control flow are not compared.
"""
from __future__ import annotations

import argparse
import re
import shutil
import subprocess
import sys
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
from objc_dump import MachO32  # noqa: E402

LINE_RE = re.compile(r"\s*([0-9a-f]+):\t[0-9a-f ]+\t(\S+)\t?(.*)")
IMM_RE = re.compile(r"(\w+), #(0x[0-9a-f]+|\d+)$")
LIT_RE = re.compile(r'"((?:[^"\\]|\\.)*)"')
PORT_RE = re.compile(r"// PORT: ([-+]\[[^\]]+\])[^\n]*\n")
IGNORED = re.compile(r"^%s \[Line|^VERBOSE$|^$")  # debug logging


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("binary")
    ap.add_argument("files", nargs="+")
    ap.add_argument("--objdump", default=shutil.which("llvm-objdump") or "llvm-objdump")
    args = ap.parse_args()

    m = MachO32(Path(args.binary).read_bytes())
    cs_addr, cs_size, _ = m.sections[("__TEXT", "__cstring")]
    out = subprocess.run([args.objdump, "--macho", "-d", args.binary], capture_output=True, text=True, check=True).stdout

    methods: dict[str, list[str]] = defaultdict(list)
    current = None
    for line in out.splitlines():
        if re.match(r"^[-+]\[.*\]:$", line):
            current = line[:-1]
        elif current:
            methods[current].append(line)

    def cfstrings(name: str) -> set[str]:
        regs: dict[str, int] = {}
        found = set()
        for line in methods.get(name, []):
            mm = LINE_RE.match(line)
            if not mm:
                continue
            addr, op, ops = int(mm[1], 16), mm[2], mm[3]
            imm = IMM_RE.match(ops)
            if op.startswith("movw") and imm:
                regs[imm[1]] = int(imm[2], 0)
            elif op.startswith("movt") and imm and imm[1] in regs:
                regs[imm[1]] |= int(imm[2], 0) << 16
            elif op.startswith("add") and re.match(r"\w+, pc$", ops):
                reg = ops.split(",")[0]
                if reg in regs:
                    chars = m.u32(((regs.pop(reg) + addr + 4) & 0xFFFFFFFF) + 8)
                    if cs_addr <= chars < cs_addr + cs_size:
                        found.add(m.cstr(chars))
        return {s for s in found if not IGNORED.search(s)}

    def literals(code: str) -> set[str]:
        return set(LIT_RE.findall(re.sub(r"//[^\n]*", "", code)))

    for f in args.files:
        parts = PORT_RE.split(Path(f).read_text())
        shared = literals(parts[0])
        for name, body in zip(parts[1::2], parts[2::2]):
            if name not in methods:
                print(f"{Path(f).name} {name}: not in the binary")
                continue
            lits = literals(body)
            ref = cfstrings(name)
            missing, extra = sorted(ref - lits - shared), sorted(lits - shared - ref)
            if missing or extra:
                print(f"{Path(f).name} {name}\n   binary-only: {missing}\n   cpp-only:    {extra}")


if __name__ == "__main__":
    main()
