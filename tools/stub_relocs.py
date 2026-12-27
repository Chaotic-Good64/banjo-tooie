#!/usr/bin/env python3
"""stub_relocs.py <object> <function>...

Overlay functions that other overlays may call are reached through a syscall stub with the same name plus a leading
underscore. In a data table of the overlay itself the original game also holds the address of the stub, while the code
of the function was compiled as if the table named the function directly (its register use shows it). So the C source
names the function, and this step points the table's relocations at the stub after compiling.

Only relocations in .data are changed. It stops with an error if a function has none.
"""
import struct
import sys


def main():
    path, names = sys.argv[1], sys.argv[2:]
    elf = bytearray(open(path, "rb").read())
    if elf[:6] != b"\x7fELF\x01\x02":
        sys.exit(f"{path}: not a 32-bit big-endian ELF object")
    shoff, = struct.unpack_from(">I", elf, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from(">HHH", elf, 0x2E)

    def header(i):
        return list(struct.unpack_from(">10I", elf, shoff + i * shentsize))

    sections = [header(i) for i in range(shnum)]

    def string(table, offset):
        start = sections[table][4] + offset
        return elf[start:elf.index(b"\0", start)].decode()

    by_name = {string(shstrndx, s[0]): i for i, s in enumerate(sections)}
    symtab, rel = by_name[".symtab"], by_name.get(".rel.data")
    if rel is None:
        sys.exit(f"{path}: no .rel.data")
    strtab = sections[symtab][6]
    symbols = bytearray(elf[sections[symtab][4]:sections[symtab][4] + sections[symtab][5]])
    strings = bytearray(elf[sections[strtab][4]:sections[strtab][4] + sections[strtab][5]])

    index = {string(strtab, struct.unpack_from(">I", symbols, o)[0]): o // 16 for o in range(0, len(symbols), 16)}
    for name in names:
        if name not in index:
            sys.exit(f"{path}: no symbol {name}")
        stub = "_" + name
        if stub not in index:
            index[stub] = len(symbols) // 16
            symbols += struct.pack(">IIIBBH", len(strings), 0, 0, 0x10, 0, 0)  # global, undefined
            strings += stub.encode() + b"\0"
        changed = 0
        for o in range(sections[rel][4], sections[rel][4] + sections[rel][5], 8):
            info, = struct.unpack_from(">I", elf, o + 4)
            if info >> 8 == index[name]:
                struct.pack_into(">I", elf, o + 4, index[stub] << 8 | info & 0xFF)
                changed += 1
        if not changed:
            sys.exit(f"{path}: {name} is not named in .data")

    for section, data in ((symtab, symbols), (strtab, strings)):
        elf += bytes(-len(elf) % 16)
        struct.pack_into(">II", elf, shoff + section * shentsize + 0x10, len(elf), len(data))
        elf += data
    open(path, "wb").write(elf)


main()
