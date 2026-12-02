#!/usr/bin/env python3
"""Dump Objective-C 2 runtime metadata from a 32-bit (armv7) Mach-O binary.

  python3 objc_dump.py Mobimon -o classes.json

Writes every class (superclass, ivars with offsets and type encodings, instance
and class methods with implementation addresses, properties, protocols) and
every category. The output drives the C++ skeleton generator and the Ghidra
decompile export.
"""
from __future__ import annotations

import argparse
import json
import struct
import sys
from pathlib import Path

LC_SEGMENT = 0x1
LC_SYMTAB = 0x2
MH_MAGIC = 0xFEEDFACE
FAT_MAGIC = 0xCAFEBABE
CPU_TYPE_ARM = 12


class MachO32:
    def __init__(self, data: bytes):
        if struct.unpack_from(">I", data)[0] == FAT_MAGIC:
            data = self._pick_arm_slice(data)
        magic, cpu, _sub, _ft, ncmds, _size, _flags = struct.unpack_from("<7I", data)
        if magic != MH_MAGIC or cpu != CPU_TYPE_ARM:
            sys.exit("expected a 32-bit ARM Mach-O")
        self.data = data
        self.segments = []   # (vmaddr, vmsize, fileoff, filesize)
        self.sections = {}   # (seg, sect) -> (addr, size, offset)
        self.symbols = {}    # addr -> name (from LC_SYMTAB, if not stripped)
        self.imported = {}   # addr of pointer slot -> symbol name (from external relocs / binds)
        off = 28
        for _ in range(ncmds):
            cmd, cmdsize = struct.unpack_from("<2I", data, off)
            if cmd == LC_SEGMENT:
                segname = data[off + 8:off + 24].rstrip(b"\0").decode()
                vmaddr, vmsize, fileoff, filesize, _mp, _ip, nsects, _fl = struct.unpack_from("<8I", data, off + 24)
                self.segments.append((vmaddr, vmsize, fileoff, filesize))
                so = off + 56
                for _ in range(nsects):
                    sect = data[so:so + 16].rstrip(b"\0").decode()
                    seg = data[so + 16:so + 32].rstrip(b"\0").decode()
                    addr, size, offset = struct.unpack_from("<3I", data, so + 32)
                    self.sections[(seg, sect)] = (addr, size, offset)
                    so += 68
            elif cmd == LC_SYMTAB:
                symoff, nsyms, stroff, _strsize = struct.unpack_from("<4I", data, off + 8)
                for i in range(nsyms):
                    strx, ntype, _sect, _desc, value = struct.unpack_from("<IBBhI", data, symoff + 12 * i)
                    if ntype & 0xE0:  # skip debug (stab) entries
                        continue
                    name = self._cstr_at_file(stroff + strx)
                    if value:
                        self.symbols.setdefault(value & ~1, name)
            elif cmd in (0x22, 0x80000022):  # LC_DYLD_INFO(_ONLY)
                bind_off, bind_size = struct.unpack_from("<2I", data, off + 16)
                self._parse_binds(bind_off, bind_size)
            off += cmdsize

    @staticmethod
    def _pick_arm_slice(data: bytes) -> bytes:
        n = struct.unpack_from(">I", data, 4)[0]
        for i in range(n):
            cpu, _sub, offset, size, _align = struct.unpack_from(">5I", data, 8 + 20 * i)
            if cpu == CPU_TYPE_ARM:
                return data[offset:offset + size]
        sys.exit("no 32-bit ARM slice in fat binary")

    def _parse_binds(self, off: int, size: int) -> None:
        """Minimal dyld bind-opcode interpreter: records pointer slot -> symbol."""
        data, end = self.data, off + size
        seg_addr = [s[0] for s in self.segments]
        sym, seg, addr = None, 0, 0
        i = off

        def uleb():
            nonlocal i
            r = s = 0
            while True:
                b = data[i]; i += 1
                r |= (b & 0x7F) << s
                s += 7
                if b < 0x80:
                    return r

        while i < end:
            b = data[i]; i += 1
            op, imm = b & 0xF0, b & 0x0F
            if op == 0x00:  # DONE (also separates lazy entries)
                continue
            elif op in (0x10, 0x30):  # SET_DYLIB_ORDINAL_IMM / SPECIAL_IMM
                pass
            elif op == 0x20:  # SET_DYLIB_ORDINAL_ULEB
                uleb()
            elif op == 0x40:  # SET_SYMBOL_TRAILING_FLAGS_IMM
                j = data.index(b"\0", i)
                sym = data[i:j].decode(errors="replace"); i = j + 1
            elif op == 0x50:  # SET_TYPE_IMM
                pass
            elif op == 0x60:  # SET_ADDEND_SLEB
                uleb()
            elif op == 0x70:  # SET_SEGMENT_AND_OFFSET_ULEB
                seg = imm; addr = seg_addr[seg] + uleb()
            elif op == 0x80:  # ADD_ADDR_ULEB
                addr = (addr + uleb()) & 0xFFFFFFFF
            elif op == 0x90:  # DO_BIND
                self.imported[addr] = sym; addr += 4
            elif op == 0xA0:  # DO_BIND_ADD_ADDR_ULEB
                self.imported[addr] = sym; addr = (addr + 4 + uleb()) & 0xFFFFFFFF
            elif op == 0xB0:  # DO_BIND_ADD_ADDR_IMM_SCALED
                self.imported[addr] = sym; addr += 4 + imm * 4
            elif op == 0xC0:  # DO_BIND_ULEB_TIMES_SKIPPING_ULEB
                count, skip = uleb(), uleb()
                for _ in range(count):
                    self.imported[addr] = sym; addr += 4 + skip
            else:
                break

    def off(self, addr: int) -> int | None:
        for vmaddr, vmsize, fileoff, filesize in self.segments:
            if vmaddr <= addr < vmaddr + min(vmsize, filesize):
                return fileoff + addr - vmaddr
        return None

    def u32(self, addr: int) -> int:
        o = self.off(addr)
        return 0 if o is None else struct.unpack_from("<I", self.data, o)[0]

    def _cstr_at_file(self, o: int) -> str:
        j = self.data.index(b"\0", o)
        return self.data[o:j].decode("utf-8", errors="replace")

    def cstr(self, addr: int) -> str | None:
        if not addr:
            return None
        o = self.off(addr)
        return None if o is None else self._cstr_at_file(o)

    def section_ptrs(self, seg: str, sect: str) -> list[int]:
        if (seg, sect) not in self.sections:
            return []
        addr, size, _ = self.sections[(seg, sect)]
        return [self.u32(addr + 4 * i) for i in range(size // 4)]


class ObjCDumper:
    def __init__(self, m: MachO32):
        self.m = m
        self.class_names: dict[int, str] = {}

    def class_name(self, cls: int, slot: int | None = None) -> str | None:
        """Name of the class at `cls`, or of the imported class bound at `slot`."""
        if cls:
            if cls in self.class_names:
                return self.class_names[cls]
            ro = self.m.u32(cls + 16) & ~3
            return self.m.cstr(self.m.u32(ro + 16)) if ro else None
        if slot is not None and slot in self.m.imported:
            return self.m.imported[slot].replace("_OBJC_CLASS_$_", "")
        return None

    def methods(self, lst: int) -> list[dict]:
        if not lst:
            return []
        entsize, count = self.m.u32(lst) & ~3, self.m.u32(lst + 4)
        out = []
        for i in range(count):
            e = lst + 8 + i * (entsize or 12)
            name, types, imp = self.m.u32(e), self.m.u32(e + 4), self.m.u32(e + 8)
            out.append({
                "selector": self.m.cstr(name),
                "types": self.m.cstr(types),
                "imp": f"0x{imp & ~1:08x}" if imp else None,
                "thumb": bool(imp & 1),
            })
        return out

    def ivars(self, lst: int) -> list[dict]:
        if not lst:
            return []
        entsize, count = self.m.u32(lst), self.m.u32(lst + 4)
        out = []
        for i in range(count):
            e = lst + 8 + i * (entsize or 20)
            off_ptr, name, typ, align, size = (self.m.u32(e + 4 * k) for k in range(5))
            out.append({
                "name": self.m.cstr(name),
                "type": self.m.cstr(typ),
                "offset": self.m.u32(off_ptr) if off_ptr else None,
                "size": size,
                "align_log2": align,
            })
        return out

    def properties(self, lst: int) -> list[dict]:
        if not lst:
            return []
        entsize, count = self.m.u32(lst), self.m.u32(lst + 4)
        return [{"name": self.m.cstr(self.m.u32(lst + 8 + i * (entsize or 8))),
                 "attributes": self.m.cstr(self.m.u32(lst + 12 + i * (entsize or 8)))}
                for i in range(count)]

    def protocols(self, lst: int) -> list[str]:
        if not lst:
            return []
        count = self.m.u32(lst)
        return [self.m.cstr(self.m.u32(self.m.u32(lst + 4 + 4 * i) + 4)) for i in range(count)]

    def read_ro(self, cls: int) -> dict:
        ro = self.m.u32(cls + 16) & ~3
        flags, istart, isize, _ivl, name, meths, protos, ivars, _wl, props = (self.m.u32(ro + 4 * k) for k in range(10))
        return {"flags": flags, "instance_start": istart, "instance_size": isize, "name": self.m.cstr(name),
                "methods": meths, "protocols": protos, "ivars": ivars, "properties": props}

    def dump(self) -> dict:
        m = self.m
        classlist = m.section_ptrs("__DATA", "__objc_classlist")
        for cls in classlist:
            self.class_names[cls] = self.read_ro(cls)["name"]
        classes = []
        for cls in classlist:
            ro = self.read_ro(cls)
            meta = m.u32(cls)
            mro = self.read_ro(meta) if meta else None
            sup = m.u32(cls + 4)
            classes.append({
                "name": ro["name"],
                "address": f"0x{cls:08x}",
                "superclass": self.class_name(sup, cls + 4),
                "instance_size": ro["instance_size"],
                "is_root": bool(ro["flags"] & 2),
                "protocols": self.protocols(ro["protocols"]),
                "ivars": self.ivars(ro["ivars"]),
                "properties": self.properties(ro["properties"]),
                "instance_methods": self.methods(ro["methods"]),
                "class_methods": self.methods(mro["methods"]) if mro else [],
            })
        categories = []
        for cat in m.section_ptrs("__DATA", "__objc_catlist"):
            name, cls, imeths, cmeths, protos, props = (m.u32(cat + 4 * k) for k in range(6))
            categories.append({
                "name": m.cstr(name),
                "class": self.class_name(cls, cat + 4),
                "instance_methods": self.methods(imeths),
                "class_methods": self.methods(cmeths),
                "protocols": self.protocols(protos),
                "properties": self.properties(props),
            })
        return {"classes": classes, "categories": categories}


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("binary", type=Path)
    ap.add_argument("-o", "--out", type=Path, required=True)
    args = ap.parse_args()
    m = MachO32(args.binary.read_bytes())
    result = ObjCDumper(m).dump()
    result["binary"] = args.binary.name
    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_text(json.dumps(result, indent=1))
    nm = sum(len(c["instance_methods"]) + len(c["class_methods"]) for c in result["classes"])
    print(f"{len(result['classes'])} classes, {len(result['categories'])} categories, {nm} methods -> {args.out}")


if __name__ == "__main__":
    main()
