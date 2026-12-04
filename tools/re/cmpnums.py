#!/usr/bin/env python3
"""Compare, method by method, the numeric constants of the original code with the number literals of the port.

  python3 cmpnums.py <Mobimon binary> Source/game/Foo.cpp [more .cpp ...] [--method SEL] [-v] [--objdump PATH]

Each `// PORT: -[Class sel]` method of the given files is matched with the same method in the binary.
"arm-only" lists constants the ARM code uses that no literal of the C++ method stands for (a dropped
factor, a wrong threshold); "cpp-only" lists literals the ARM code never uses (an invented factor, a
threshold that is off by one). Each arm-only line gives the instruction kind and its addresses, to
look up with disasm.py. -v also prints the constants that match. Literals in file-level helpers
count for every method; methods whose body is only TODO_PORT() are skipped.

Collected from the ARM code:
  float   vmov.f32/f64 #imm, vldr from a literal pool (float or double by the register width), adr
          tables of floats, and movw/movt pairs, mov.w immediates and ldr from a pool that hold a
          float bit pattern (floats passed to objc_msgSend travel in core registers, doubles in two)
  int     immediates of cmp/cmn, mov/movs/mvn, add/sub/rsb; lsl, add/orr x, x, lsl #k chains
          (x * 130 is (x + x << 6) << 1), and #2^k-1 (% 2^k), umull/smmul by a magic number (/ n);
          values over 0xffff that are not floats are shown with their bytes (packed ccColor3B)
  cond    the condition of the branch or IT block after a cmp or vcmpe, shown next to the constant
          (the branch often tests the C++ condition inverted)
A comparison may be written either way round in C++: `cmp 5; gt` also matches 6, `cmp 6; lt` also 5;
`sub a; cmp b` with an unsigned condition is a range check and counts as a + b (or a + b +/- 1).
Signs are ignored (sub #k and add #-k compile alike). `1.0 / 45.0` in the C++ matches 0.0222.
A float constant the compiler folded from two C++ literals (2.0f * 6.0f = 12) stays arm-only, with
the literals that make it named next to it.

Ignored: 0 and 1 when nothing matches them; instructions addressing sp or r7 (stack frame) or an adr
table; movw/movt pairs and pool words followed by `add rX, pc` (selectors, classes, CFStrings, ivar
offset slots, so ivar offsets never show up); ldr/str offsets (struct members); the source line
passed to TFLog; the 16-object buffer of for-in loops; literal pool words that objdump decodes as
instructions. Not ignored, so read the instruction kind: add/sub on pointers (CGPoint.y is +4),
enum values the port names (pixel formats 6 and 7, kSystemSoundID_Vibrate 0xfff).
"""
from __future__ import annotations

import argparse
import math
import re
import shutil
import struct
import sys
from dataclasses import dataclass, field
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
from cmpstrings import PORT_RE  # noqa: E402
from disasm import LINE_RE, PCREL_RE, all_methods, f32, f64  # noqa: E402
from objc_dump import MachO32  # noqa: E402

IMM = r"#(-?0x[0-9a-f]+|-?\d+)"
DP_RE = re.compile(r"^(mov|movs|mvn|mvns|cmp|cmn|adds?|subs?|addw|subw|rsbs?|ands?|orrs?|lsls?)(?:\.w)?$")
FIMM_RE = re.compile(r"#(-?[\d.]+(?:e[-+]?\d+)?)$")
COND_RE = re.compile(r"^b(eq|ne|hs|cs|lo|cc|mi|pl|hi|ls|ge|lt|gt|le)(?:\.w|\.n)?$")
REG_RE = re.compile(r"\b(r\d+|sb|sl|fp|ip|lr|sp|pc|[sdq]\d+)\b")
OPS = {"eq": "==", "ne": "!=", "hs": ">=u", "cs": ">=u", "lo": "<u", "cc": "<u", "mi": "<", "pl": ">=",
       "hi": ">u", "ls": "<=u", "ge": ">=", "lt": "<", "gt": ">", "le": "<="}
CPP_NUM_RE = re.compile(r"(?<![\w.])(0[xX][0-9a-fA-F]+|(?:\d+\.\d*|\.\d+|\d+)(?:[eE][-+]?\d+)?)[fFuUlL]*(?![\w.])")
CPP_DIV_RE = re.compile(r"(?<![\w.])(\d+\.?\d*)[fF]?\s*/\s*(\d+\.?\d*)[fF]?(?![\w.])")


@dataclass
class Item:
    alts: list[float]  # values a C++ literal may have to stand for this constant; alts[0] is shown
    kind: str
    addr: int
    cond: str = ""
    packed: list[int] = field(default_factory=list)  # bytes of a packed ccColor3B/4B
    noise: bool = False


def nice_float(v: float, bits: int) -> bool:
    """A float bit pattern that a programmer would have typed (0.15, 1.3e-2, 1/45)."""
    if not math.isfinite(v) or v == 0 or not 1e-6 <= abs(v) <= 1e7:
        return False
    pack = (lambda x: struct.pack("<f", x)) if bits == 32 else (lambda x: struct.pack("<d", x))
    short = lambda x: pack(float(f"{x:.6g}")) == pack(x)
    return short(v) or (short(1 / v) and abs(1 / v) >= 1)


def as_f32(w: int) -> float:
    return struct.unpack("<f", struct.pack("<I", w & 0xFFFFFFFF))[0]


def as_f64(lo: int, hi: int) -> float:
    return struct.unpack("<d", struct.pack("<II", lo & 0xFFFFFFFF, hi & 0xFFFFFFFF))[0]


def fmt(v: float) -> str:
    if float(v).is_integer() and abs(v) < 1e9:
        i = int(v)
        return f"{i} ({i:#x})" if abs(i) >= 16 else str(i)
    return f"{v:.7g}"


def arm_constants(m: MachO32, lines: list[str]) -> list[Item]:
    insns = []
    notes: dict[int, str] = {}  # objdump's comment: the called stub
    it_left = 0
    for line in lines:
        mm = LINE_RE.match(line)
        if not mm:
            continue
        op = mm[2]
        if it_left and not COND_RE.match(op):  # movne -> mov inside an IT block
            op = re.sub(r"(eq|ne|hs|cs|lo|cc|mi|pl|hi|ls|ge|lt|gt|le)(\.[\w.]+)?$", r"\2", op)
        it_left = len(op) - 1 if re.fullmatch(r"it[te]*", op) else max(0, it_left - 1)
        insns.append((int(mm[1], 16), op, mm[3].split(" @")[0].strip()))
        notes[int(mm[1], 16)] = mm[3]

    # Literal pool words and float tables are disassembled too: find them first and skip them.
    items: list[Item] = []
    pool: set[int] = set()
    for addr, op, ops in insns:
        pc = PCREL_RE.search(ops)
        if pc and op.startswith(("vldr", "ldr")):
            lit = ((addr + 4) & ~3) + int(pc[1], 0)
            pool.update(range(lit, lit + (8 if re.match(r"vldr\S*\s*d", f"{op} {ops}") else 4), 2))
        ad = re.match(rf"\w+, {IMM}$", ops)
        if op.startswith("adr") and ad:  # a table of floats indexed by a condition or a variable
            table = ((addr + 4) & ~3) + int(ad[1], 0)
            n = 0
            while n < 16 and nice_float(f32(m, table + 4 * n), 32):
                items.append(Item([f32(m, table + 4 * n)], "adr float table", addr))
                n += 1
            pool.update(range(table, table + 4 * n, 2))
    insns = [i for i in insns if i[0] not in pool]

    fregs: dict[str, Item] = {}  # FP register -> literal it holds, for vcmpe
    consts: dict[str, int] = {}  # core register -> known constant, to pair doubles
    pending: dict[str, tuple[int, int, str]] = {}  # mov/movw (+ movt) not yet known to be pc-relative
    chains: dict[str, Item] = {}  # register -> multiplication by shifts and adds it holds

    def float_or_int(v: int, addr: int, kind: str) -> None:
        v &= 0xFFFFFFFF
        if v >= 0x10000 and nice_float(as_f32(v), 32):
            items.append(Item([as_f32(v)], kind + " float", addr))
        elif v >= 0xFFFF0000:
            items.append(Item([v - (1 << 32)], kind, addr))
        elif v >= 0x10000:
            items.append(Item([v], kind, addr, packed=[(v >> s) & 0xFF for s in (0, 8, 16, 24)]))
        else:
            items.append(Item([v], kind, addr))

    log_idx = -99  # last "%s [Line %d]" format string: TFLog's line argument follows it
    fast_enum = False  # for-in loops pass a 16-object buffer to countByEnumeratingWithState:objects:count:

    def resolve(value: int, addr: int, idx: int) -> None:
        nonlocal log_idx, fast_enum
        target = (value + addr + 4) & 0xFFFFFFFF
        cstring = m.sections.get(("__TEXT", "__cstring"))
        methname = m.sections.get(("__TEXT", "__objc_methname"))
        try:
            chars, sel = m.u32(target + 8), m.u32(target)
        except Exception:
            return
        if cstring and cstring[0] <= chars < cstring[0] + cstring[1] and m.cstr(chars).startswith("%s [Line"):
            log_idx = idx
        if methname and methname[0] <= sel < methname[0] + methname[1] and m.cstr(sel).startswith("countByEnum"):
            fast_enum = True

    def flush(reg: str, idx: int, suffix: str = "") -> None:
        value, addr, kind = pending.pop(reg)
        kind += suffix
        consts[reg] = value
        nxt = insns[idx] if idx < len(insns) else None
        if nxt and value and nxt[1].startswith(("umull", "smull", "smmul")):
            dst = [r for r in nxt[2].split(", ")]
            hi = dst[1] if nxt[1].startswith(("umull", "smull")) else dst[0]
            shift = 0
            for _, op2, ops2 in insns[idx + 1:idx + 6]:
                sm = re.match(rf"{hi}, (?:{hi}, )?#(\d+)$", ops2)
                if op2.startswith(("lsr", "asr")) and sm:
                    shift = int(sm[1])
                    break
            div = 2 ** (32 + shift) / value
            if abs(div - round(div)) < 1e-3 * div:
                items.append(Item([round(div)], "magic division", addr))
            return
        # A double split over two core registers (rN low word, rN+1 high word).
        rn = re.fullmatch(r"r(\d+)", reg)
        lo = consts.get(f"r{int(rn[1]) - 1}") if rn and int(rn[1]) % 2 == 1 else None
        d = as_f64(lo, value) if lo is not None else 0.0
        if lo is not None and nice_float(d, 64) and value >= 0x10000:
            f = as_f32(value)
            if not nice_float(f, 32):
                items.append(Item([d], kind + " double", addr))
            elif lo == 0:  # 0x3fe00000 is 1.75f, or the high word of 0.5
                items.append(Item([f, d], kind + " float (or double)", addr))
            else:
                items.append(Item([d, f], kind + " double (or float)", addr))
            return
        float_or_int(value, addr, kind)

    def multiply(f: int, kind: str) -> None:
        """x * 130 compiles to (x + x << 6) << 1: report the whole product, and each step."""
        if chain:
            chain.alts = [chain.alts[0] * f] + chain.alts + [f]
            chain.kind = "shift/add (multiply)"
            chains[dst] = chain
        else:
            chains[dst] = Item([f], kind, addr)
            items.append(chains[dst])

    chain: Item | None = None
    tables: set[str] = set()  # registers pointing into an adr table
    for idx, (addr, op, ops) in enumerate(insns):
        regs = REG_RE.findall(ops)
        dst = regs[0] if regs else ""
        # Settle pending movw/movt: an `add rX, pc` makes them an address, any other use a constant.
        for reg in list(pending):
            if op.startswith("add") and ops == f"{reg}, pc":
                resolve(pending.pop(reg)[0], addr, idx)
            elif reg in regs and not (op.startswith("movt") and dst == reg):
                flush(reg, idx)
        if op.startswith(("movw", "mov.w", "movs")) or op == "mov":
            mm = re.match(rf"(r\d+), {IMM}$", ops)
            if mm and int(mm[2], 0) >= 0:
                if mm[1] in pending:
                    flush(mm[1], idx)
                pending[mm[1]] = (int(mm[2], 0), addr, "movw" if op.startswith("movw") else "mov")
                continue
        if op.startswith("movt"):
            mm = re.match(rf"(\w+), {IMM}$", ops)
            if mm and mm[1] in pending:
                v, a, _ = pending[mm[1]]
                pending[mm[1]] = ((v & 0xFFFF) | int(mm[2], 0) << 16, a, "movw/movt")
                continue
        if op.startswith(("bl", "blx", "b.w")) and not COND_RE.match(op):
            # Call arguments. The third argument of TFLog is the source line of the log call.
            stub = re.search(r"symbol stub for: (\w+)", notes[addr])
            callee = stub[1] if stub else ops
            suffix = "" if "objc_msgSend" in callee or callee.startswith("0x") else f", arg of {callee}"
            for reg in sorted(r for r in pending if r in ("r0", "r1", "r2", "r3")):
                if reg == "r2" and ("TFLog" in callee or idx - log_idx <= 8):
                    pending.pop(reg)
                else:
                    flush(reg, idx, suffix)
            consts.clear()

        if dst and dst in consts and not op.startswith(("cmp", "cmn", "tst", "str", "vmov", "push", "vpush")):
            consts.pop(dst)
        chain = chains.pop(regs[1], None) if len(regs) > 1 else None
        chains.pop(dst, None)
        if dst in fregs and not op.startswith(("vcmp", "vstr", "vpush", "vmul", "vadd", "vsub", "vdiv")):
            fregs.pop(dst)
        if op.startswith("adr"):
            tables.add(dst)
            continue
        if dst in tables and not (op.startswith(("add", "sub")) and len(regs) == 1):
            tables.discard(dst)
        if "sp" in regs or "r7" in regs or dst in tables:
            continue

        # Floats
        if op.startswith("vmov.f"):
            mm = FIMM_RE.search(ops)
            if mm and float(mm[1]) != 0:
                fregs[dst] = Item([float(mm[1])], op, addr)
                items.append(fregs[dst])
            continue
        pc = PCREL_RE.search(ops)
        if pc:
            lit = ((addr + 4) & ~3) + int(pc[1], 0)
            if op.startswith("vldr"):
                v = f64(m, lit) if dst.startswith("d") else f32(m, lit)
                fregs[dst] = Item([v], f"vldr pool {'double' if dst.startswith('d') else 'float'}", addr)
                items.append(fregs[dst])
            elif op.startswith("ldr"):
                pending[dst] = (m.u32(lit), addr, "ldr pool")  # may be an offset for `add rX, pc`
            continue
        if op.startswith("vcmp"):
            cond = next_cond(insns, idx)
            mm = FIMM_RE.search(ops)
            if mm:
                items.append(Item([float(mm[1])], op, addr, cond))
            else:
                for r in regs[:2]:
                    if r in fregs:
                        fregs[r].cond = fregs[r].cond or cond
            continue

        # Integers
        if not DP_RE.match(op):
            continue
        mm = re.match(rf"(?:(\w+), )?(?:(\w+), )?{IMM}$", ops)
        sh = re.match(r"(\w+), (\w+), (\w+), lsl #(\d+)$", ops)
        if sh and op.startswith(("add", "orr")) and sh[2] == sh[3]:
            multiply(2 ** int(sh[4]) + 1, f"{op.split('.')[0]} lsl (multiply)")
            continue
        if not mm:
            continue
        v = int(mm[3], 0)
        v = v - (1 << 32) if v >= 1 << 31 else v  # cmp r0, #0xffffffff is a test against -1
        base = op.split(".")[0].rstrip("s") if op not in ("mvn", "mvns") else "mvn"
        if base == "mvn":
            consts[mm[1]] = ~v & 0xFFFFFFFF
            float_or_int(~v, addr, "mvn")
        elif base in ("cmp", "cmn"):
            cond = next_cond(insns, idx)
            v = -v if base == "cmn" else v
            alts = [v]
            a = range_base(insns, idx, mm[1]) if cond in ("hs", "cs", "lo", "cc", "hi", "ls") else None
            if a is not None:  # range check: x - a <u b  <=>  a <= x < a + b
                alts = [a + v, a + v + 1] if cond in ("hi", "ls") else [a + v, a + v - 1]
            elif cond in ("gt", "le", "hi", "ls"):
                alts = [v, v + 1]
            elif cond in ("lt", "ge", "lo", "hs", "cc", "cs"):
                alts = [v, v - 1]
            items.append(Item(alts, base, addr, cond))
        elif base in ("add", "sub", "addw", "subw", "rsb"):
            if base == "sub" and any(o.startswith("cmp") and x.startswith(mm[1] + ",") for _, o, x in insns[idx + 1:idx + 4]):
                items.append(Item([v], "sub (range check)", addr))
            else:
                items.append(Item([v], base, addr))
        elif base == "and":
            if v in (1, 3, 7, 15, 31, 63, 127):
                items.append(Item([v + 1, v], "and (modulo)", addr))
        elif base == "lsl":
            multiply(2 ** v, "lsl (multiply)")
    for reg in list(pending):
        flush(reg, len(insns))
    for i in items:
        i.noise = fast_enum and i.alts[0] == 16 and i.kind in ("mov", "add")
    return items


def range_base(insns: list, idx: int, reg: str) -> int | None:
    """The constant a of a `sub reg, x, #a` shortly before a cmp on reg."""
    for _, op, ops in reversed(insns[max(0, idx - 6):idx]):
        if op.startswith(("cmp", "cmn", "tst", "it", "str", "vstr")) or COND_RE.match(op):
            continue  # these do not write their first register
        regs = REG_RE.findall(ops)
        if regs and regs[0] == reg:
            mm = re.match(rf"\w+, (?:\w+, )?{IMM}$", ops)
            return int(mm[1], 0) if op.startswith("sub") and mm else None
    return None


def next_cond(insns: list, idx: int) -> str:
    for _, op, ops in insns[idx + 1:idx + 5]:
        if op.startswith("it"):
            return ops.split()[0]
        mm = COND_RE.match(op)
        if mm:
            return mm[1]
        if op.startswith(("cmp", "cmn", "tst", "vcmp")):
            break
    return ""


def cpp_numbers(code: str) -> tuple[set[float], dict[float, set[float]]]:
    """Literal values of a piece of C++, and values of `a / b` constant quotients (matched, never reported)."""
    code = re.sub(r"//[^\n]*|/\*.*?\*/", "", code, flags=re.S)
    code = re.sub(r'"(?:[^"\\]|\\.)*"|\'(?:[^\'\\]|\\.)*\'', '""', code)
    code = re.sub(r"^\s*#\s*include[^\n]*", "", code, flags=re.M)
    lits = {abs(float(int(x, 16)) if x[:2].lower() == "0x" else float(x)) for x in CPP_NUM_RE.findall(code)}
    quots = {float(a) / float(b): {float(a), float(b)} for a, b in CPP_DIV_RE.findall(code) if float(b)}
    return lits, quots


def close(a: float, b: float) -> bool:
    return math.isclose(abs(a), abs(b), rel_tol=1e-6, abs_tol=1e-9)


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("binary")
    ap.add_argument("files", nargs="+")
    ap.add_argument("--method", help='only this method: "-[Class sel]" or part of it')
    ap.add_argument("-v", "--verbose", action="store_true", help="also list the constants that match")
    ap.add_argument("--objdump", default=shutil.which("llvm-objdump") or "llvm-objdump")
    args = ap.parse_args()

    m = MachO32(Path(args.binary).read_bytes())
    methods = all_methods(args.objdump, args.binary)

    for f in args.files:
        parts = PORT_RE.split(Path(f).read_text())
        shared, shared_q = cpp_numbers(parts[0])
        for name, body in zip(parts[1::2], parts[2::2]):
            if args.method and args.method != name and args.method not in name:
                continue
            if name not in methods:
                print(f"{Path(f).name} {name}: not in the binary")
                continue
            if "TODO_PORT" in body and not re.sub(r"(?s)^.*?\{|TODO_PORT\(\);|return[^;]*;|//[^\n]*|\}\s*$|\s", "", body):
                continue  # not translated yet
            lits, quots = cpp_numbers(body)
            known = lits | set(quots) | shared | set(shared_q)
            items = arm_constants(m, methods[name])
            def found(v: float) -> bool:
                return any(close(v, k) for k in known)

            matched = [i for i in items if any(found(a) for a in i.alts)
                       or i.packed and all(b in (0, 1) or found(b) for b in i.packed)]
            missing = [i for i in items if i not in matched and abs(i.alts[0]) not in (0, 1) and not i.noise]
            used = {k for k in lits if any(close(a, k) for i in items for a in i.alts + i.packed)}
            for q, operands in quots.items():  # 45 in `1.0 / 45.0` when the ARM loads 0.0222
                if any(close(a, q) for i in items for a in i.alts):
                    used |= operands
            extra = sorted(k for k in lits - used if k not in (0, 1) and k not in shared)
            notes = {id(i): folded(i.alts[0], i.kind, lits - {0.0, 1.0}) for i in missing}
            for n in notes.values():
                extra = [k for k in extra if not (n and k in n[1])]
            if not (missing or extra or args.verbose):
                continue
            print(f"{Path(f).name} {name}")
            if args.verbose and matched:
                rows = {describe(i, short=True): abs(i.alts[0]) for i in matched}
                print("   matched:  " + ", ".join(sorted(rows, key=lambda r: (rows[r], r))))
            for i in group(missing, notes):
                print(f"   arm-only: {i}")
            if extra:
                print("   cpp-only: " + ", ".join(fmt(v) for v in extra))


def describe(i: Item, short: bool = False) -> str:
    s = fmt(i.alts[0])
    if i.packed:
        s = f"{int(i.alts[0]):#x} (bytes {', '.join(str(b) for b in i.packed)})"
    if i.cond:
        s += f" [{OPS.get(i.cond, i.cond)}]"
    return s if short else f"{s}  {i.kind}"


def folded(v: float, kind: str, lits: set[float]) -> tuple[str, set[float]] | None:
    """The compiler folds `2.0f * angle` with angle = 6 into 12: name the C++ literals that make v."""
    if not re.search(r"float|double|vmov|vldr", kind):
        return None  # integer folds are too easy to hit by chance
    for a in sorted(lits):
        for b in sorted(lits):
            if close(a * b, v) and a <= b:
                return f"= {fmt(a)} x {fmt(b)}, folded", {a, b}
            if close(a / b, v):
                return f"= {fmt(a)} / {fmt(b)}, folded", {a, b}
    return None


def group(items: list[Item], notes: dict) -> list[str]:
    rows: dict[str, list[int]] = {}
    for i in items:
        n = notes.get(id(i))
        rows.setdefault(describe(i) + (f"  ({n[0]})" if n else ""), []).append(i.addr)
    return [f"{k:<34} @{', '.join(f'{a:x}' for a in v[:4])}{' ...' if len(v) > 4 else ''}" for k, v in rows.items()]


if __name__ == "__main__":
    main()
