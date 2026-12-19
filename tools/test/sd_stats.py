#!/usr/bin/env python3
"""
sd_stats: read, reset and switch src/sd_onecmd.c in a running engine, over the probe.

The measurements of docs/sd-un-comando.md: each load (making a .gwpack, an SCI room
change, a scene with voices read from the card) done with the switches one way and the
other, in ONE build:

    python3 tools/test/sd_stats.py --engine sci set sd_onecmd=0   # stdio, as before
    python3 tools/test/sd_stats.py --engine sci reset             # counters to zero
      ... the load, on the console ...
    python3 tools/test/sd_stats.py --engine sci read              # calls, sizes, ms

    set sd_onecmd=1          one card command per transfer of 1 KB or more (the default)
    set sd_rdbuf=16384       the larger read buffer for the game files read from the card
                             (0 = stdio's 1 KB, the default); applies from the next read:
                             GWCardFile reopens its files with the new size

Symbols come from build/arm/eng/<engine>/scummvm.elf: every engine image carries its own
copy of the counters, so --engine must be the engine that is RUNNING. Its RAM image is at
the same address in every run, so the ELF's addresses are the live ones.

Time: the counters hold CPU cycles / 256; ms = cyc256 * 256 / (MHz * 1000), at --mhz
(280 unless overclocked).

The probe is shared between conversations: this opens it only through the shared
build/run/nucleos-comun/sonda.py of DosAT (--sonda), which refuses when `pgrep -a openocd`
shows anything (exit 5: someone else has it -- stop, do not retry), and closes it with the
remote input word at zero. Every read or write halts the CPU for a moment: this does one
short burst per call, never a loop.

As a module, read_stats()/reset_stats()/set_var() take any backend with
read_uint32/write_uint32 (gwemu's too: tools/test/gwemu_sd_onecmd.py uses them).
"""
import argparse
import os
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, "..", ".."))
HIST = ("<1K", "<4K", "<16K", "<64K", "<256K", ">=256K")
WORDS = 11                       # sd_onecmd_stats_t: calls, whole, lo, hi, cyc256, hist[6]
VARS = {"sd_onecmd": 1, "sd_rdbuf": 4}   # name -> width in bytes


def symbols(elf):
    out = subprocess.run(["arm-none-eabi-nm", elf], capture_output=True, text=True,
                         check=True).stdout
    syms = {}
    for line in out.splitlines():
        p = line.split()
        if len(p) == 3:
            try:
                syms[p[2]] = int(p[0], 16)
            except ValueError:
                pass
    for need in ("sd_rd_stats", "sd_wr_stats", "sd_onecmd"):
        if need not in syms:
            sys.exit(f"{elf}: no {need} (a build without src/sd_onecmd.c?)")
    return syms


def read_stats(b, syms, name):
    a = syms[name]
    w = [b.read_uint32(a + 4 * i) for i in range(WORDS)]
    return {"calls": w[0], "whole": w[1], "bytes": w[3] << 32 | w[2], "cyc256": w[4],
            "hist": dict(zip(HIST, w[5:]))}


def reset_stats(b, syms):
    for name in ("sd_rd_stats", "sd_wr_stats"):
        for i in range(WORDS):
            b.write_uint32(syms[name] + 4 * i, 0)


def get_var(b, syms, name):
    a = syms[name]
    if VARS[name] == 4:
        return b.read_uint32(a)
    return (b.read_uint32(a & ~3) >> (8 * (a & 3))) & 0xFF


def set_var(b, syms, name, value):
    if name not in syms:
        sys.exit(f"no {name} in this engine's ELF (sd_rdbuf needs a build from 2026-12-19 on)")
    a = syms[name]
    if VARS[name] == 4:
        b.write_uint32(a, value)
    else:                        # a byte, inside its word: read-modify-write
        w, sh = a & ~3, 8 * (a & 3)
        b.write_uint32(w, (b.read_uint32(w) & ~(0xFF << sh)) | ((value & 0xFF) << sh))
    return get_var(b, syms, name)


def describe(s, mhz):
    ms = s["cyc256"] * 256 / (mhz * 1000.0)
    hist = ", ".join(f"{k} {v}" for k, v in s["hist"].items() if v)
    mb = s["bytes"] / 1048576
    rate = f", {mb / (ms / 1000):.2f} MB/s inside" if ms > 0 and s["bytes"] else ""
    return (f"{s['calls']} calls, {s['whole']} whole, {mb:.2f} MB, {ms:.1f} ms{rate}"
            f" [{hist}]")


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--engine", required=True, help="the engine that is running (sci, scumm, sky...)")
    ap.add_argument("--elf", help="default build/arm/eng/<engine>/scummvm.elf")
    ap.add_argument("--mhz", type=float, default=280.0)
    ap.add_argument("--sonda", default=os.path.expanduser(
        "~/DosAT-retro-go-sd/build/run/nucleos-comun"), help="folder with the shared sonda.py")
    ap.add_argument("cmd", choices=("read", "reset", "set"))
    ap.add_argument("assign", nargs="*", help="for set: sd_onecmd=N and/or sd_rdbuf=N")
    args = ap.parse_args()

    elf = args.elf or os.path.join(REPO, "build", "arm", "eng", args.engine, "scummvm.elf")
    syms = symbols(elf)
    todo = []
    if args.cmd == "set":
        if not args.assign:
            sys.exit("set what? sd_onecmd=N or sd_rdbuf=N")
        for a in args.assign:
            k, _, v = a.partition("=")
            if k not in VARS or not v:
                sys.exit(f"cannot set {a!r}: only sd_onecmd=N, sd_rdbuf=N")
            todo.append((k, int(v, 0)))

    sys.path.insert(0, args.sonda)
    import sonda                                    # noqa: E402 (the shared one, on purpose)
    b = sonda.abre()                                # exits 5 if the probe is someone else's
    try:
        if args.cmd == "reset":
            reset_stats(b, syms)
        for k, v in todo:
            print(f"{k} = {set_var(b, syms, k, v)}")
        print("sd_onecmd =", get_var(b, syms, "sd_onecmd"),
              "| sd_rdbuf =", get_var(b, syms, "sd_rdbuf") if "sd_rdbuf" in syms else "(not in this build)")
        print("read: ", describe(read_stats(b, syms, "sd_rd_stats"), args.mhz))
        print("write:", describe(read_stats(b, syms, "sd_wr_stats"), args.mhz))
    finally:
        sonda.cierra(b)


if __name__ == "__main__":
    main()
