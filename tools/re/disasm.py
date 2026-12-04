#!/usr/bin/env python3
"""Disassemble one method of the original binary, with its string, selector and float operands resolved.

  python3 disasm.py <Mobimon binary> "-[PROBattleAI healParty]" [--objdump PATH]

Use it when the decompiled code of a method looks garbled (keys written back to themselves, a lost
argument, registers reused): the movw/movt + add pc pairs show which CFStrings and selectors the
method really loads, and pc-relative vldr show its float literals.
Needs llvm-objdump (any recent LLVM, e.g. the Android NDK's).
"""
from __future__ import annotations

import argparse
import re
import shutil
import struct
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
from objc_dump import MachO32  # noqa: E402

LINE_RE = re.compile(r"\s*([0-9a-f]+):\t[0-9a-f ]+\t(\S+)\t?(.*)")
IMM_RE = re.compile(r"(\w+), #(0x[0-9a-f]+|\d+)$")
PCREL_RE = re.compile(r"\[pc, #(-?0x[0-9a-f]+|-?\d+)\]")


def all_methods(objdump: str, binary: str) -> dict[str, list[str]]:
    """Disassembly lines of every Objective-C method of the binary, keyed by "-[Class sel]"."""
    out = subprocess.run([objdump, "--macho", "-d", binary], capture_output=True, text=True, check=True).stdout
    methods: dict[str, list[str]] = {}
    current = None
    for line in out.splitlines():
        if re.match(r"^[-+]\[.*\]:$", line):
            current = methods.setdefault(line[:-1], [])
        elif re.match(r"^\S.*:$", line):
            current = None  # a C function or stub: not part of the previous method
        elif current is not None:
            current.append(line)
    return methods


def method_lines(objdump: str, binary: str, name: str) -> list[str]:
    return all_methods(objdump, binary).get(name, [])


def f32(m: MachO32, addr: int) -> float:
    return struct.unpack("<f", struct.pack("<I", m.u32(addr)))[0]


def f64(m: MachO32, addr: int) -> float:
    return struct.unpack("<d", struct.pack("<II", m.u32(addr), m.u32(addr + 4)))[0]


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("binary")
    ap.add_argument("method", help='e.g. "-[PROBattleAI healParty]"')
    ap.add_argument("--objdump", default=shutil.which("llvm-objdump") or "llvm-objdump")
    args = ap.parse_args()

    m = MachO32(Path(args.binary).read_bytes())
    cstring = m.sections.get(("__TEXT", "__cstring"))
    methname = m.sections.get(("__TEXT", "__objc_methname"))
    in_sect = lambda s, v: s is not None and s[0] <= v < s[0] + s[1]

    def describe(lit: int) -> str:
        if in_sect(cstring, m.u32(lit + 8)):  # CFString: isa, flags, chars, length
            return f'CF "{m.cstr(m.u32(lit + 8))}"'
        if in_sect(methname, m.u32(lit)):  # selector reference
            return f"SEL {m.cstr(m.u32(lit))}"
        if in_sect(cstring, lit):
            return f'C "{m.cstr(lit)}"'
        return f"@{lit:#x} = {m.u32(lit):#x}"

    lines = method_lines(args.objdump, args.binary, args.method)
    if not lines:
        sys.exit(f"method not found: {args.method}")
    regs: dict[str, int] = {}
    for line in lines:
        mm = LINE_RE.match(line)
        if not mm:
            continue
        addr, op, ops = int(mm[1], 16), mm[2], mm[3]
        note = ""
        imm = IMM_RE.match(ops)
        if op.startswith("movw") and imm:
            regs[imm[1]] = int(imm[2], 0)
        elif op.startswith("movt") and imm and imm[1] in regs:
            regs[imm[1]] |= int(imm[2], 0) << 16
        elif op.startswith("add") and re.match(r"\w+, pc$", ops):
            reg = ops.split(",")[0]
            if reg in regs:
                note = describe((regs.pop(reg) + addr + 4) & 0xFFFFFFFF)
        pc = PCREL_RE.search(ops)
        if pc:
            lit = ((addr + 4) & ~3) + int(pc[1], 0)
            note = f"lit {m.u32(lit):#x} f={f32(m, lit):g} d={f64(m, lit):g}"
        print(f"{addr:x} {op:<8} {ops[:40]:<40} {note}")


if __name__ == "__main__":
    main()
