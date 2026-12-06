#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""Preflight: the checks before a build goes onto a real FM-1. Run from the repo root:

  python3 tools/preflight/preflight.py [--base REF] [--no-device] [--no-tests]
  python3 tools/preflight/preflight.py --installed [REF]     after an install: REF (default HEAD) is the next base

It compares this tree (HEAD plus any uncommitted change) with a base: the build on the unit now. The base is --base,
else the one --installed recorded (build/preflight/installed.txt), else the tag v2.7.2. The base's sources go to
build/preflight/base (git archive); every check builds both sides from their own sources.

  safety    the device build's own checks (tools/build.py: entry, layout, size limits, register access), the package
            (identity, file CRCs, loader marker, flash.bin's head and size, the loader's size and whether it
            changed), the full host test suite (tests/run_tests.sh), the flash layout and write guards unchanged
  upgrade   the base saves projects, patterns, song lists, settings and a user preset; this build boots on that
            flash and must read every one of them back the same (tools/preflight/upgrade_check.c), and its first
            boot must rewrite nothing; a blank unit's defaults; the way back (the base on this build's flash)
  device    flash and RAM against their limits and the base (sizes, headroom, tools/size_diff.py); the storage
            objects' sizes against their 3,840 B sectors; the pattern pool, user sample and preset space; CPU per
            sound and mix (tests/regress.c, both builds on this Mac, and the pi32v2 loop cost when built); the
            sources that touch the hardware (hal/, loader/, the linker script, USB) and their diff

The report is build/preflight/report.md (also printed). The verdict: GO (nothing to look at), CHECK (a change to read
before installing: listed), STOP (do not install). Without the JieLi toolchain (tools/get_toolchain.sh) and the AC79
SDK there is no package to install: the device parts are skipped and the verdict is at best CHECK.
A Python with Pillow generates the headers: this one, or PREFLIGHT_PYTHON."""
import argparse
import datetime
import difflib
import os
import re
import shutil
import subprocess
import sys
import time
from pathlib import Path

SRC = Path(__file__).resolve().parents[2]
PF = SRC / "build" / "preflight"
BASE = PF / "base"
WORK = PF / "work"
INSTALLED = PF / "installed.txt"
DEFAULT_BASE = "v2.7.2"
sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, str(SRC / "tools"))
import flashmap  # noqa: E402

APP_SLOT = 0x8DFBC
RAM_LIMIT = 92 * 1024
POOL_SIZE = 0x58000
LDR_MAX = 0xE7F00 - 0xE6000
HW_PATHS = ["firmware/hal", "firmware/loader", "firmware/app.ld", "firmware/src/usb.c", "firmware/src/storage.c",
            "firmware/src/storage_hw.c", "tools/build.py", "tools/fm1pkg_make.py"]

GO, CHECK, STOP, SKIP, INFO = "GO", "CHECK", "STOP", "SKIP", "INFO"


class Report:
    def __init__(self):
        self.parts = []          # (section, [(status, line)], [detail lines])

    def section(self, title):
        self.parts.append((title, [], []))
        print(f"\n== {title}", flush=True)

    def item(self, status, text):
        self.parts[-1][1].append((status, text))
        print(f"  {status:5} {text}", flush=True)

    def detail(self, lines):
        self.parts[-1][2].extend(lines)

    def verdict(self):
        st = [s for _, items, _ in self.parts for s, _ in items]
        return STOP if STOP in st else CHECK if CHECK in st or SKIP in st else GO


def sh(cmd, cwd=SRC, env=None, timeout=None):
    t = time.time()
    r = subprocess.run(cmd, cwd=cwd, capture_output=True, text=True, errors="replace", env=env, timeout=timeout)
    return r.returncode, r.stdout + r.stderr, time.time() - t


def git(*a):
    return subprocess.run(["git", *a], cwd=SRC, capture_output=True, text=True, check=True).stdout.strip()


def python_with_pil():
    for py in (os.environ.get("PREFLIGHT_PYTHON"), sys.executable):
        if py and subprocess.run([py, "-c", "import PIL"], capture_output=True).returncode == 0:
            return py
    raise SystemExit("preflight: no Python with Pillow (set PREFLIGHT_PYTHON); the headers need it")


# ------------------------------------------------------------------------------------------------- the two trees

def base_ref(a):
    if a.base:
        return a.base
    if INSTALLED.exists():
        return INSTALLED.read_text().split()[0]
    return DEFAULT_BASE


def prepare_base(ref):
    commit = git("rev-parse", f"{ref}^{{commit}}")
    stamp = BASE / ".commit"
    if not (stamp.exists() and stamp.read_text().strip() == commit):
        if BASE.exists():
            shutil.rmtree(BASE)
        BASE.mkdir(parents=True)
        arch = subprocess.run(["git", "archive", commit], cwd=SRC, capture_output=True, check=True).stdout
        subprocess.run(["tar", "-x", "-C", str(BASE)], input=arch, check=True)
        stamp.write_text(commit + "\n")
    return commit


def generate(tree, py):
    """the tree's generated headers, by its own build.py's generate()"""
    code = ("import sys, os; sys.path.insert(0, 'tools'); os.environ.setdefault('FELUCCA_CDC', '0'); "
            "import build; build.generate()")
    rc, out, _ = sh([py, "-c", code], cwd=tree)
    if rc:
        raise SystemExit(f"preflight: generating {tree}'s headers failed:\n{out[-2000:]}")


def toolchain_env():
    env = dict(os.environ)
    tc = Path(env.get("JIELI_TOOLCHAIN", Path.home() / ".jieli" / "toolchain"))
    sdk = Path(env.get("AC79_SDK", Path.home() / "fw-AC79_AIoT_SDK"))
    if not (tc / "pi32v2" / "bin" / "clang").exists():
        return None, f"no JieLi toolchain at {tc} (tools/get_toolchain.sh; or JIELI_TOOLCHAIN)"
    if not sdk.exists():
        return None, f"no AC79 SDK at {sdk} (or AC79_SDK)"
    env["JIELI_TOOLCHAIN"], env["AC79_SDK"] = str(tc), str(sdk)
    return env, ""


# ------------------------------------------------------------------------------------------------------ checks

def elf_sections(elf):
    import elfinfo
    return {n: v[1] for n, v in elfinfo.sections(elf).items()}


def device_numbers(tree):
    s = elf_sections(tree / "build" / "felucca.elf")
    image = s.get(".text", 0) + s.get(".ram_text", 0) + s.get(".data", 0)
    return {"image (app slot)": (image, APP_SLOT), "RAM .data + .bss": (s.get(".data", 0) + s.get(".bss", 0), RAM_LIMIT),
            ".ram_text (internal RAM code)": (s.get(".ram_text", 0), None), "pool": (s.get(".pool", 0), POOL_SIZE)}


def package_facts(pkg):
    import fm1_install as fi
    raw = pkg.read_bytes()
    img = fi.deinterleave(raw)
    span = fi.flash_span(img)
    files = {}
    if len(img) >= 0x40:
        count = int.from_bytes(fi._dec(img[0:0x40])[8:10], "little")
        for i in range(min(count, 8)):
            e = fi._dec(img[0x40 + i * 0x50:0x90 + i * 0x50])
            typ = int.from_bytes(e[0:2], "little")
            off, size = int.from_bytes(e[8:12], "little"), int.from_bytes(e[12:16], "little")
            files[typ] = img[off:off + size]
    return {"identity": fi.product_of(raw), "files_ok": fi.files_ok(img), "marker": fi.LOADER_MARK in raw,
            "flash": files.get(0, b""), "ota": files.get(100, b""), "size": len(raw), "span": span}


def check_device(r, a, base_dir, base_commit, py):
    r.section("Device build and package")
    env, why = toolchain_env()
    if a.no_device or not env:
        r.item(SKIP, f"device build: {'--no-device' if a.no_device else why}. No package: nothing to install yet")
        return False
    for tree, name in ((SRC, "this build"), (base_dir, f"base {base_commit[:7]}")):
        rc, out, t = sh([py, "tools/build.py"], cwd=tree, env=env)
        if rc:
            r.item(STOP, f"{name}: tools/build.py failed ({t:.0f} s)")
            r.detail([f"### {name}: build output", "```", out[-4000:], "```"])
            return False
        oks = [ln.strip() for ln in out.splitlines() if ln.strip().startswith("ok")]
        r.item(GO, f"{name}: built, {len(oks)} build checks passed (entry, layout, limits, register access)")
        if tree is SRC:
            r.detail(["### the build's own checks", "```", *oks, "```"])
    new, old = package_facts(SRC / "build" / "felucca.fwsc"), package_facts(base_dir / "build" / "felucca.fwsc")
    r.item(GO if re.fullmatch(r"FM-1_7\d\d", new["identity"]) else STOP, f'identity {new["identity"]} (base {old["identity"]})')
    r.item(GO if new["files_ok"] else STOP, "package header and flash.bin / ota.bin CRCs")
    r.item(GO if new["marker"] else STOP, "the Felucca update loader marker is in the package")
    r.item(GO if len(new["flash"]) == len(old["flash"]) else STOP,
           f'flash.bin {len(new["flash"]):#x} B (base {len(old["flash"]):#x})')
    r.item(GO if new["flash"][:0x4000] == old["flash"][:0x4000] else CHECK,
           "flash.bin's first 16 KiB (the boot head the loader never writes) as the base's")
    r.item(GO if len(new["ota"]) <= LDR_MAX else STOP, f'update loader {len(new["ota"])} B of {LDR_MAX} B')
    same = new["ota"] == old["ota"]
    r.item(GO if same else CHECK, "the update loader is the base's, byte for byte" if same else
           "the update loader CHANGED: it runs during this install; read its diff below")
    r.item(INFO, f'package {new["size"]} B (base {old["size"]} B)')
    # limits and headroom
    nn, on = device_numbers(SRC), device_numbers(base_dir)
    rows = ["| | this build | base | change | limit | left |", "|---|---:|---:|---:|---:|---:|"]
    for k, (v, lim) in nn.items():
        ov = on[k][0]
        left = lim - v if lim else None
        rows.append(f"| {k} | {v:,} | {ov:,} | {v - ov:+,} | {lim and f'{lim:,}' or ''} | {'' if left is None else f'{left:,}'} |")
        if lim:
            st = STOP if left < 0 else CHECK if left < 8192 else GO
            r.item(st, f"{k}: {v:,} B of {lim:,} ({left:,} B left; base {ov:,}, {v - ov:+,})")
    r.detail(["### flash and RAM", *rows])
    rc, out, _ = sh([sys.executable, "tools/size_diff.py", str(base_dir / "build" / "felucca.elf"),
                     str(SRC / "build" / "felucca.elf"), "15"])
    r.detail(["### what grew and shrank (tools/size_diff.py)", "```", out.strip(), "```"])
    rc, out, _ = sh([sys.executable, "tests/target_budget.py", "build/felucca.dis",
                     str(base_dir / "tests" / "target_budget.txt")])
    r.item(GO if rc == 0 else CHECK, "pi32v2 render loop cost against the base's (tests/target_budget.py)")
    r.detail(["### pi32v2 render loops against the base", "```", out.strip()[-3000:], "```"])
    return True


def check_tests(r, a, built):
    r.section("Host test suite")
    if a.no_tests:
        r.item(SKIP, "tests/run_tests.sh: --no-tests")
        return
    if not built:
        r.item(SKIP, "tests/run_tests.sh needs the device build (its package and disassembly)")
        return
    rc, out, t = sh(["sh", "tests/run_tests.sh"])
    (PF / "run_tests.log").write_text(out)
    fails = [ln[len("!! FAILED: "):] for ln in out.splitlines() if ln.startswith("!! FAILED: ")]
    r.item(GO if rc == 0 else STOP, f"tests/run_tests.sh: {'all passed' if rc == 0 else f'{len(fails)} failed'} ({t:.0f} s; log: build/preflight/run_tests.log)")
    if rc:
        r.detail(["### failing tests", "```", *fails[:60], "```"])


def fp_read(path):
    d = {}
    for line in Path(path).read_text().splitlines():
        k, _, v = line.partition(" = ")
        d[re.sub(r" \[[^]]*\]", "", k)] = (v, re.search(r"\[([^]]*)\]", k))
    return {k: v[0] for k, v in d.items()}, {k: v[1].group(1) for k, v in d.items() if v[1]}


def compare_fp(ref, got):
    """(lost: keys of ref missing in got, changed: (key, ref value, got value), added: keys only in got)"""
    lost = [k for k in ref if k not in got and not k.startswith("write ")]
    changed = [(k, ref[k], got[k]) for k in ref if k in got and ref[k] != got[k]]
    added = [k for k in got if k not in ref]
    return lost, changed, added


def check_upgrade(r, base_dir):
    r.section("Your saved data across the update")
    WORK.mkdir(parents=True, exist_ok=True)
    uc = {}
    for tree, tag in ((base_dir, "base"), (SRC, "new")):
        uc[tag] = WORK / f"upgrade_check_{tag}"
        rc, out, _ = sh(["cc", "-O2", "-ffp-contract=off", "-w", f"-I{tree}/build/gen", f"-I{tree}/firmware/src",
                         f"-I{tree}/web/emu", "-o", str(uc[tag]), str(SRC / "tools/preflight/upgrade_check.c"), "-lm"])
        if rc:
            r.item(STOP, f"upgrade_check does not build against the {tag} tree")
            r.detail(["```", out[-3000:], "```"])
            return
    w = {k: str(WORK / k) for k in ("base.nor", "base.fp", "new.nor", "new.fp", "up.fp", "up_after.nor",
                                    "down.fp", "down_after.nor", "base_fresh.fp", "new_fresh.fp")}
    steps = [(uc["base"], "write", w["base.nor"], w["base.fp"]), (uc["new"], "write", w["new.nor"], w["new.fp"]),
             (uc["new"], "read", w["base.nor"], w["up.fp"], w["up_after.nor"]),
             (uc["base"], "read", w["new.nor"], w["down.fp"], w["down_after.nor"]),
             (uc["base"], "fresh", w["base_fresh.fp"]), (uc["new"], "fresh", w["new_fresh.fp"])]
    for s in steps:
        rc, out, _ = sh([str(x) for x in s])
        if rc:
            r.item(STOP, f"upgrade_check {s[1]} ({Path(s[0]).name}) failed: rc {rc} {out.strip()[-300:]}")
            return
    ref, labels = fp_read(w["base.fp"])
    up, _ = fp_read(w["up.fp"])
    fresh_new, _ = fp_read(w["new_fresh.fp"])
    fresh_base, _ = fp_read(w["base_fresh.fp"])
    lost, changed, added = compare_fp(ref, up)
    gone_rows = [k for k in lost if k.startswith("setting ") and k not in fresh_new]   # a menu row this build removed
    data_lost = [k for k in lost if k not in gone_rows]
    n = {g: sum(k.startswith(g) for k in ref) for g in ("project", "pattern", "list", "user preset", "setting", "now")}
    projects = sum(bool(re.fullmatch(r"project \d name", k)) for k in ref)
    r.item(GO if ref.get("write saves ok", "1") == "1" else STOP, "the base saved its test data")
    st = STOP if data_lost or changed else GO
    r.item(st, f"read back by this build: {projects} projects ({n['project']} values), {n['pattern']} patterns, "
               f"{n['list']} song list entries, user presets, {n['setting'] - len(gone_rows)} settings, the autosave "
               f"({n['now']} values): {len(changed)} differ, {len(data_lost)} missing")
    if data_lost or changed:
        r.detail(["### data that did not survive the update", "```",
                  *[f"missing  {k} (base: {ref[k]})" for k in data_lost[:80]],
                  *[f"changed  {k}: base {a} -> this build {b}" for k, a, b in changed[:80]], "```"])
    if gone_rows:
        r.item(CHECK, f"settings this build no longer has (their saved values are dropped): "
                      f"{', '.join(k[8:] for k in gone_rows)}")
    renamed = sorted({(labels.get(k), lb) for k, lb in fp_read(w["up.fp"])[1].items()
                      if k in labels and labels[k] != lb})
    if renamed:
        r.item(INFO, "parameters shown under a new name (same stored id, same value): "
                     + ", ".join(f"{a} -> {b}" for a, b in renamed))
    if added:
        r.item(INFO, f"{len(added)} values this build has that the base did not save (at their defaults): "
                     + ", ".join(sorted({re.sub(r'^(now|project \d) T\d ', '', k) for k in added})[:20]))
    rows = flashmap.diff(flashmap.read(w["base.nor"]), flashmap.read(w["up_after.nor"]))
    r.item(GO if not rows else CHECK if all(x[2] for x in rows) else STOP,
           "this build's first boot on the base's flash rewrites nothing" if not rows else
           f"this build's first boot rewrites {len(rows)} sectors: " +
           ", ".join(f"{o:#x} {nm}" for o, nm, *_ in rows))
    defaults = [(k, fresh_base[k], fresh_new[k]) for k in fresh_base if k in fresh_new and fresh_base[k] != fresh_new[k]]
    r.item(INFO if not defaults else CHECK,
           "a blank unit's defaults as the base's" if not defaults else
           f"{len(defaults)} defaults of a blank unit changed")
    if defaults:
        r.detail(["### a blank unit's defaults that changed", "```",
                  *[f"{k}: {a} -> {b}" for k, a, b in defaults[:60]], "```"])
    # the way back
    new_ref, _ = fp_read(w["new.fp"])
    down, _ = fp_read(w["down.fp"])
    dl, dc, _ = compare_fp(new_ref, down)
    kinds = {"project": "projects", "pattern": "patterns", "list": "song lists", "song lists": "song lists",
             "now": "the autosave", "setting": "settings", "user preset": "user presets"}
    hidden = sorted({v for k in dl + [c[0] for c in dc] for p, v in kinds.items() if k.startswith(p)})
    rows = flashmap.diff(flashmap.read(w["new.nor"]), flashmap.read(w["down_after.nor"]))
    r.item(INFO, "going back to the base later: " + ("it reads everything this build saves" if not (dl or dc) else
           f"the base cannot read this build's {', '.join(hidden)} ({len(dl) + len(dc)} values; they stay in flash "
           f"until overwritten, and come back on this build)"))
    r.item(GO if not rows else CHECK, "the base's first boot on this build's flash rewrites nothing" if not rows else
           f"the base's first boot on this build's flash rewrites {len(rows)} sectors")
    # storage room
    for tag, nor in (("this build", w["new.nor"]), ("base", w["base.nor"])):
        s = flashmap.summary(flashmap.read(nor))
        if tag == "this build":
            new_sum = s
        else:
            base_sum = s
    rows = ["| stored object (largest copy) | this build | base | of 3,840 B | left |", "|---|---:|---:|---:|---:|"]
    for k, v in new_sum["largest"].items():
        b = base_sum["largest"].get(k, {"len": 0})["len"]
        rows.append(f'| {k} | {v["len"]:,} B | {b:,} B | {v["use"]} % | {v["room"]:,} B |')
        r.item(STOP if v["room"] < 0 else CHECK if v["room"] < 256 else GO,
               f'{k}: {v["len"]:,} B stored (base {b:,}), {v["room"]:,} B of its sector left')
    bad = new_sum["bad_objects"] + base_sum["bad_objects"]
    r.item(STOP if bad else GO, "every stored object's CRCs check" if not bad else f"bad CRCs at {bad}")
    rows += ["", f'Space: 4 project slots, {new_sum["pool_sectors"]} pattern-pool sectors (saves rotate through '
                 f'them for wear: {new_sum["pool_sectors_used"]} written by the test), {new_sum["user_sample_slots"]} user sample slots of '
                 f'{new_sum["user_sample_bytes"] // 1024} KiB, 2 user preset banks.']
    r.detail(["### storage objects", *rows])
    rc, out, _ = sh([sys.executable, str(SRC / "tools/preflight/flashmap.py"), w["new.nor"]])
    r.detail(["### this build's flash after the test (tools/preflight/flashmap.py)", "```", out.strip(), "```"])


def check_cpu(r, base_dir):
    r.section("CPU (host, instructions per sample)")
    reg = {}
    for tree, tag in ((base_dir, "base"), (SRC, "new")):
        reg[tag] = WORK / f"regress_{tag}"
        rc, out, _ = sh(["cc", "-O2", "-w", "-Ibuild/gen", "-Ifirmware/src", "-o", str(reg[tag]), "tests/regress.c", "-lm"],
                        cwd=tree)
        if rc:
            r.item(STOP, f"tests/regress.c does not build ({tag})")
            return
    tab = {}
    for tag, tree in (("base", base_dir), ("new", SRC)):
        cpu = WORK / f"cpu_{tag}.txt"
        shutil.copy(tree / "tests" / "cpu_baseline.txt", cpu)
        gold = WORK / f"golden_{tag}.txt"
        shutil.copy(base_dir / "tests" / "golden.txt", gold)          # both against the base's sound
        env = dict(os.environ, BUDGET_UPDATE="1")
        rc, out, _ = sh([str(reg[tag]), str(gold), str(cpu)], cwd=tree, env=env)
        tab[tag] = {ln.split()[0]: int(ln.split()[1]) for ln in cpu.read_text().splitlines()
                    if ln and not ln.startswith("#")}
        if tag == "new":
            m = re.search(r"(\d+) golden renders \((\d+) changed, (\d+) gone\).*?(\d+) health failures.*?(\d+) crashes", out)
            if m:
                ch = int(m[2]) + int(m[3])
                r.item(INFO if ch == 0 else CHECK, f"sound: {ch} of {m[1]} reference renders differ from the base's")
                r.item(GO if m[4] == "0" and m[5] == "0" else STOP, f"health: {m[4]} failures, {m[5]} crashes")
    common = sorted(set(tab["base"]) & set(tab["new"]))
    ch = [(k, tab["base"][k], tab["new"][k], (tab["new"][k] / tab["base"][k] - 1) * 100) for k in common if tab["base"][k]]
    up = [c for c in ch if c[3] > 10]
    worst = max(ch, key=lambda c: tab["new"][c[0]]) if ch else None
    r.item(GO if not up else CHECK, f"{len(ch)} sounds and mixes: {len(up)} cost over 10 % more than the base"
           + (f"; the heaviest {worst[0]} {worst[2]} (base {worst[1]})" if worst else ""))
    rows = ["| render | base | this build | change |", "|---|---:|---:|---:|"]
    rows += [f"| {k} | {b} | {n} | {d:+.1f} % |" for k, b, n, d in sorted(ch, key=lambda c: -abs(c[3]))[:25]]
    r.detail(["### the biggest CPU changes (instructions per sample; the host's, as a guide)", *rows])


def fm1_view(tree, rel):
    """a source as the FM-1 build's compiler sees it: (its code preprocessed (BOARD_SMK37 0, as builds before 2.8
    defaulted: comments and other boards' code gone), its macros). None: it does not preprocess on its own"""
    f = tree / rel
    if not f.exists():
        return ""
    if rel.endswith(".ld"):
        return " ".join(re.sub(r"/\*.*?\*/", " ", f.read_text(), flags=re.S).split()), set()
    rc, out, _ = sh(["cc", "-E", "-P", "-dD", "-w", "-DBOARD_SMK37=0", "-DFELUCCA_CDC=0", "-x", "c",
                     f"-I{tree}/firmware/hal", f"-I{tree}/firmware/src", f"-I{tree}/firmware/loader",
                     f"-I{tree}/build/gen", str(f)], cwd=tree)
    if rc:
        return None
    lines = [" ".join(ln.split()) for ln in out.splitlines() if ln.strip()]
    defs = {ln for ln in lines if ln.startswith(("#define", "#undef")) and not ln.startswith("#define __")}
    code = " ".join(ln for ln in lines if not ln.startswith(("#define", "#undef")))
    return " ".join(code.replace("((void)0);", " ").split()), defs     # (an empty hook's statement: nothing)


def same_for_fm1(old, new):
    """the same code, and no macro new or changed (one only removed changes nothing that still compiles)"""
    return old is not None and new is not None and old[0] == new[0] and new[1] <= old[1]


def check_sources(r, base_commit, base_dir):
    r.section("Sources that touch the hardware")
    stat = git("diff", "--stat", base_commit, "--", *HW_PATHS)
    files = git("diff", "--name-only", base_commit, "--", *HW_PATHS).split()
    hw = [f for f in files if f.startswith(("firmware/hal", "firmware/loader", "firmware/app.ld"))]
    same, removed, differ = [], [], []
    for f in hw:
        old, new = fm1_view(base_dir, f), fm1_view(SRC, f)
        if not (SRC / f).exists():
            removed.append(f)
        elif same_for_fm1(old, new):
            same.append(f)
        else:
            differ.append(f)
    if same:
        r.item(GO, f"changed only in comments or other boards' code (identical as the FM-1 compiles them): "
                   f"{', '.join(Path(f).name for f in same)}")
    if removed:
        r.item(INFO, f"removed: {', '.join(Path(f).name for f in removed)}")
    r.item(CHECK if differ else GO, f"hal/, loader/, app.ld changed for the FM-1: {', '.join(differ) or 'none'}")
    other = [f for f in files if f not in hw]
    if other:
        r.item(INFO, f"also changed (covered by the tests and checks above): {', '.join(other)}")
    r.detail(["### diff --stat against the base", "```", stat or "(none)", "```"])
    for f in differ:                              # what the FM-1's compiler gets that differs, statement by statement
        old, new = fm1_view(base_dir, f), fm1_view(SRC, f)
        if old is None or new is None:
            r.detail([f"### {f}", "```diff", git("diff", base_commit, "--", f)[:20000], "```"])
            continue
        d = difflib.unified_diff(old[0].replace(";", ";\n").splitlines(), new[0].replace(";", ";\n").splitlines(),
                                 lineterm="", n=1)
        r.detail([f"### {f} as the FM-1 compiles it (preprocessed; one statement a line)", "```diff",
                  *[ln[:200] for ln in d][:120], *[f"new or changed macro: {m}" for m in sorted(new[1] - old[1])][:40],
                  "```"])


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--base", help=f"the build on the unit now (default: the last --installed, else {DEFAULT_BASE})")
    ap.add_argument("--no-device", action="store_true", help="skip the device build (and the parts that need it)")
    ap.add_argument("--no-tests", action="store_true", help="skip tests/run_tests.sh")
    ap.add_argument("--installed", nargs="?", const="HEAD", metavar="REF", help="record REF as installed and stop")
    a = ap.parse_args()
    if a.installed:
        c = git("rev-parse", f"{a.installed}^{{commit}}")
        dirty = git("status", "--porcelain", "--", "firmware", "tools/build.py", "tools/fm1pkg_make.py")
        PF.mkdir(parents=True, exist_ok=True)
        INSTALLED.write_text(f"{c} {datetime.date.today()}{' (with uncommitted changes)' if dirty else ''}\n")
        print(f"preflight: {c[:7]} recorded as installed; the next preflight compares against it")
        return 0
    r = Report()
    head = git("rev-parse", "HEAD")
    ref = base_ref(a)
    r.section("What is compared")
    base_commit = prepare_base(ref)
    dirty = subprocess.run(["git", "status", "--porcelain", "--", "firmware", "web/emu", "tools/build.py",
                            "tools/fm1pkg_make.py"], cwd=SRC, capture_output=True, text=True).stdout
    r.item(INFO, f"this build: {head[:7]} ({git('log', '-1', '--format=%s', 'HEAD')[:70]})")
    r.item(CHECK if dirty else INFO, "with uncommitted firmware changes: " + ", ".join(
        ln[3:] for ln in dirty.splitlines() if ln) if dirty else "no uncommitted firmware changes")
    r.item(INFO, f"base: {ref} = {base_commit[:7]}, {len(git('rev-list', f'{base_commit}..HEAD').split())} commits back")
    py = python_with_pil()
    print("  (generating both trees' headers)", flush=True)
    generate(SRC, py)
    generate(BASE, py)
    built = check_device(r, a, BASE, base_commit, py)
    check_tests(r, a, built)
    check_upgrade(r, BASE)
    check_cpu(r, BASE)
    check_sources(r, base_commit, BASE)
    v = r.verdict()
    why = {GO: "Nothing to look at", CHECK: "Read the CHECK and SKIP lines before installing",
           STOP: "Do not install: a STOP line failed"}[v]
    md = [f"# Preflight: {v}", "", f"{why}. {datetime.datetime.now():%Y-%m-%d %H:%M}, this build {head[:7]} "
          f"against {ref} ({base_commit[:7]}).", ""]
    for title, items, det in r.parts:
        md += [f"## {title}", ""] + [f"- **{s}** {t}" for s, t in items] + [""] + det + [""]
    md += ["## What preflight cannot promise", "",
           "It runs the firmware's code on this Mac (the emulator and the host tests) and checks the device build "
           "statically. It cannot run the code on the FM-1's own CPU, so timing on the unit, the audio codec, USB "
           "with your computer and the hardware's flash chip are not tested here. What keeps an install recoverable "
           "if it goes wrong anyway: the boot head (0..0x4000) is never written; the loader writes the app's header "
           "sector last, so a cut install leaves the unit in update mode, which takes the install again; the chip's "
           "own ROM boot (UBOOT: tools/fm1_install.py --uboot, then jl-uboot-tool) can rewrite the flash whatever "
           "the app does. Back up first (web/ backup page) if your projects matter.", ""]
    (PF / "report.md").write_text("\n".join(md))
    print(f"\nPREFLIGHT: {v} ({why}). Report: {PF / 'report.md'}")
    return {GO: 0, CHECK: 1, STOP: 2}[v]


if __name__ == "__main__":
    sys.exit(main())
