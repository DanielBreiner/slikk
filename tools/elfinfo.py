#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""A 32-bit little-endian ELF's sections and symbols (the pi32v2 builds'), in Python: no binutils needed.
  sections(path) -> {name: (addr, size)}
  symbols(path)  -> [(name, addr, size, section name)]   defined symbols only"""
import struct


def _read(path):
    b = open(path, "rb").read()
    if b[:4] != b"\x7fELF" or b[4] != 1 or b[5] != 1:
        raise ValueError(f"{path}: not a 32-bit little-endian ELF")
    shoff, = struct.unpack_from("<I", b, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", b, 0x2E)
    sh = [struct.unpack_from("<IIIIIIIIII", b, shoff + i * shentsize) for i in range(shnum)]
    stroff = sh[shstrndx][4]

    def name(tab_off, i):
        return b[tab_off + i:b.index(b"\0", tab_off + i)].decode(errors="replace")
    names = [name(stroff, s[0]) for s in sh]
    return b, sh, names, name


def sections(path):
    _, sh, names, _ = _read(path)
    return {n: (s[3], s[5]) for n, s in zip(names, sh) if n}


def symbols(path):
    b, sh, names, name = _read(path)
    out = []
    for s in sh:
        if s[1] != 2:                                   # SHT_SYMTAB
            continue
        strtab = sh[s[6]][4]
        for i in range(s[5] // 16):
            st_name, value, size, info, _, shndx = struct.unpack_from("<IIIBBH", b, s[4] + i * 16)
            if shndx == 0 or shndx >= 0xFF00 or not st_name:
                continue
            out.append((name(strtab, st_name), value, size, names[shndx]))
    return out
