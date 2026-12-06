#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""Preflight's flash map: what a 1 MiB FM-1 NOR image (upgrade_check's) holds, sector by sector, and how two differ.

  flashmap.py NOR                  the map: each 4 KiB sector's owner (the region), what is in it (a storage object,
                                   a pattern-pool chunk, a user sample, erased), and each object's room left
  flashmap.py --json NOR           the same as JSON (preflight.py reads it)
  flashmap.py --diff A B           the sectors that differ between two images, by region; a write outside the
                                   regions the firmware may write (fm1_flash_map.h FL_RANGE_OK) is an error (exit 1)

The formats read here are the firmware's own: storage.c's commit record ("FELU": magic type slot seq len crc rsv[2]
hcrc, payload at 256, up to 3840 B), bank.c's chunk header ("SKB1": magic chunk seq len sum rsv[2] hsum), and
eng_sample.c's user sample head ("FSMP"). Nothing else is assumed, so an image of any Skiff version reads."""
import json
import struct
import sys
import zlib

SECTOR = 0x1000
PAYLOAD_OFF, PAYLOAD_MAX = 256, 0x1000 - 256

# The regions (fm1_flash_map.h; storage.c's map). (lo, hi, name, writable by the app)
REGIONS = [
    (0x000000, 0x004000, "head (boot, never written)", False),
    (0x004000, 0x093000, "app image (the loader's)", False),
    (0x093000, 0x097000, "plain XIP window start (unused)", False),
    (0x097000, 0x09F000, "projects (4 x A/B)", True),
    (0x09F000, 0x0A0000, "user preset FM6 patches A", True),
    (0x0A0000, 0x0DC000, "user samples (3 x 80 KiB)", True),
    (0x0DC000, 0x0E0000, "user presets (2 banks x A/B)", True),
    (0x0E0000, 0x0E5000, "OTA staging", True),
    (0x0E5000, 0x0E7000, "autosave A/B", True),
    (0x0E7000, 0x0E9000, "pattern pool (2)", True),
    (0x0E9000, 0x0EA000, "BTIF (package's, never written)", False),
    (0x0EA000, 0x0FC000, "pattern pool (18)", True),
    (0x0FC000, 0x0FE000, "settings A/B", True),
    (0x0FE000, 0x0FF000, "user preset FM6 patches B", True),
    (0x0FF000, 0x100000, "top (never written)", False),
]
OBJ = {0: "settings", 1: "project 1", 2: "project 2", 3: "project 3", 4: "project 4", 5: "user presets 1",
       6: "user presets 2", 7: "FM6 bank (retired)", 8: "user preset FM6", 9: "autosave"}
SMP_BASE, SMP_SIZE, SMP_SLOTS = 0xA0000, 0x14000, 3


def region(off):
    for lo, hi, name, w in REGIONS:
        if lo <= off < hi:
            return name, w
    return "outside the map", False


def sector(img, off):
    s = img[off:off + SECTOR]
    if s == b"\xff" * SECTOR:
        return {"kind": "erased"}
    magic = struct.unpack_from("<I", s)[0]
    if magic == 0x554C4546:                               # FELU
        _, typ, slot, seq, ln, crc, _, _, hcrc = struct.unpack_from("<IHHIIII II", s)
        hok = zlib.crc32(s[:28]) & 0xFFFFFFFF == hcrc
        pok = ln <= PAYLOAD_MAX and zlib.crc32(s[PAYLOAD_OFF:PAYLOAD_OFF + ln]) & 0xFFFFFFFF == crc
        return {"kind": "object", "type": typ, "what": OBJ.get(typ, f"type {typ}"), "slot": slot, "seq": seq,
                "len": ln, "room": PAYLOAD_MAX - ln, "ok": hok and pok, "hok": hok, "pok": pok}
    if magic == 0x31424B53:                               # SKB1
        _, chunk, seq, ln = struct.unpack_from("<IIII", s)
        return {"kind": "pool", "chunk": chunk, "seq": seq, "len": ln, "room": PAYLOAD_MAX - ln}
    if magic == 0x504D5346:                               # FSMP
        return {"kind": "sample"}
    return {"kind": "data", "first": s[:8].hex()}


def read(path):
    img = open(path, "rb").read()
    if len(img) != 0x100000:
        raise SystemExit(f"flashmap: {path}: {len(img)} B, not 1 MiB")
    return img


def scan(img):
    out = []
    for off in range(0, len(img), SECTOR):
        d = sector(img, off)
        d["off"] = off
        d["region"] = region(off)[0]
        out.append(d)
    return out


def summary(img):
    secs = scan(img)
    objs = [s for s in secs if s["kind"] == "object"]
    pool = [s for s in secs if s["kind"] == "pool"]
    samples = [k for k in range(SMP_SLOTS) if img[SMP_BASE + k * SMP_SIZE:][:4] == struct.pack("<I", 0x504D5346)]
    largest = {}
    for o in objs:
        w = o["what"].rstrip("1234 ").strip() if o["what"].startswith(("project", "user presets")) else o["what"]
        largest[w] = max(largest.get(w, 0), o["len"])
    return {
        "objects": [{k: o[k] for k in ("off", "what", "seq", "len", "room", "ok")} for o in objs],
        "largest": {w: {"len": n, "room": PAYLOAD_MAX - n, "use": round(100 * n / PAYLOAD_MAX, 1)}
                    for w, n in sorted(largest.items())},
        "pool_sectors_used": len(pool), "pool_sectors": 20,
        "pool_chunk_len": max([p["len"] for p in pool], default=0),
        "user_samples_used": samples, "user_sample_slots": SMP_SLOTS, "user_sample_bytes": SMP_SIZE,
        "bad_objects": [o["off"] for o in objs if not o["ok"]],
        "erased_sectors": sum(s["kind"] == "erased" for s in secs),
    }


def diff(a, b):
    """the sectors that differ: [(off, region, writable, what in a, what in b)]"""
    out = []
    for off in range(0, len(a), SECTOR):
        if a[off:off + SECTOR] != b[off:off + SECTOR]:
            name, w = region(off)
            out.append((off, name, w, sector(a, off), sector(b, off)))
    return out


def label(d):
    k = d["kind"]
    if k == "object":
        return f'{d["what"]} seq {d["seq"]} {d["len"]} B{"" if d["ok"] else " BAD CRC"}'
    if k == "pool":
        return f'pool chunk {d["chunk"]} seq {d["seq"]}'
    return k if k != "data" else f'data {d["first"]}'


def main(argv):
    if len(argv) == 3 and argv[0] == "--diff":
        rows = diff(read(argv[1]), read(argv[2]))
        bad = [r for r in rows if not r[2]]
        for off, name, w, da, db in rows:
            print(f'{off:#08x} {name:34} {label(da)} -> {label(db)}{"" if w else "   <-- NOT A WRITABLE REGION"}')
        print(f"{len(rows)} sectors differ, {len(bad)} outside the writable regions")
        return 1 if bad else 0
    if len(argv) == 2 and argv[0] == "--json":
        print(json.dumps(summary(read(argv[1])), indent=1))
        return 0
    if len(argv) == 1:
        img = read(argv[0])
        for s in scan(img):
            if s["kind"] != "erased":
                print(f'{s["off"]:#08x} {s["region"]:34} {label(s)}')
        print(json.dumps(summary(img)["largest"]))
        return 0
    print(__doc__)
    return 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
