#!/usr/bin/env python3
"""
sd_console: one load on the console, timed, with the switches of src/sd_onecmd.c set
each run -- the measurements of docs/sd-un-comando.md.

The game must start by itself at boot (its .scummvm as the /CONFIG's startup_file:
tools/test/sd_stats.py does not touch the card; DosAT's tarjeta.py writes it). Per RUN, in
ONE probe session: a clean restart, wait for the engine (its counters zeroed and growing),
set sd_onecmd and sd_rdbuf, let it run --seconds (pressing --press buttons on the way), and
print what was read and written in that time, and the retro-go log's ScummVM lines when
the firmware ELF given is the one running.

    python3 tools/test/sd_console.py --engine sci --seconds 90 1:1024 0:0
    python3 tools/test/sd_console.py --engine scumm --seconds 180 --press "60:a 90:a" 1:1024

RUN is sd_onecmd:sd_rdbuf. Every run starts from a restart, so runs are comparable
(the same intro, the same rooms). The probe: the shared sonda.py (busy = exit 5).
"""
import argparse
import os
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, HERE)
import sd_stats  # noqa: E402

BITS = {"up": 0, "down": 1, "left": 2, "right": 3, "a": 4, "b": 5, "start": 6, "select": 7,
        "pause": 8, "game": 9, "time": 10}


def sane(s):
    return 0 < s["calls"] < 3000000 and sum(s["hist"].values()) == s["calls"] and s["bytes"] < (1 << 30)


def delta(a, b):
    d = {k: b[k] - a[k] for k in ("calls", "whole", "bytes", "cyc256")}
    d["hist"] = {k: b["hist"][k] - a["hist"][k] for k in b["hist"]}
    return d


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--engine", required=True)
    ap.add_argument("--elf", help="default build/arm/eng/<engine>/scummvm.elf")
    ap.add_argument("--seconds", type=float, default=90)
    ap.add_argument("--press", default="", help='"T:BUTTON[+BUTTON] ...", T seconds after the switches')
    ap.add_argument("--fw", default=os.path.expanduser(
        "~/DosAT-retro-go-sd/references/game-and-watch-retro-go-sd/build/gw_retro_go.elf"))
    ap.add_argument("--mhz", type=float, default=280.0)
    ap.add_argument("--sonda", default=os.path.expanduser("~/DosAT-retro-go-sd/build/run/nucleos-comun"))
    ap.add_argument("--dosat", default=os.path.expanduser("~/DosAT-retro-go-sd"))
    ap.add_argument("runs", nargs="+", metavar="ONECMD:RDBUF")
    args = ap.parse_args()

    syms = sd_stats.symbols(args.elf or os.path.join(REPO, "build", "arm", "eng", args.engine, "scummvm.elf"))
    press = []
    for p in args.press.split():
        t, _, keys = p.partition(":")
        press.append((float(t), sum(1 << BITS[k] for k in keys.lower().split("+"))))
    press.sort()
    sys.path[:0] = [args.sonda, args.dosat]
    import sonda                                    # noqa: E402 (the shared one, on purpose)
    from scripts.common.rglog import firmware_symbols, read_log  # noqa: E402

    fsyms = firmware_symbols(args.fw) if os.path.exists(args.fw) else {}
    for run in args.runs:
        keep = run == "x"           # x: the switches as the build has them
        if not keep:
            onecmd, _, rdbuf = run.partition(":")
            onecmd, rdbuf = int(onecmd, 0), int(rdbuf or "0", 0)
        b = sonda.abre()
        try:
            log_ok = "logbuf" in fsyms and sonda.nuestro(b, args.fw, "main")   # the firmware running is --fw
            sonda.reinicia(b)
            t_boot, prev, s = time.time(), None, None
            while time.time() - t_boot < 120:
                s = sd_stats.read_stats(b, syms, "sd_rd_stats")
                if sane(s) and prev is not None and sane(prev) and s["calls"] > prev["calls"]:
                    break
                prev, s = s, None
                time.sleep(0.05)
            if s is None:
                print(f"[{run}] the engine was not seen in 120 s", flush=True)
                continue
            before = s["calls"]
            if not keep:
                sd_stats.set_var(b, syms, "sd_onecmd", onecmd)
                sd_stats.set_var(b, syms, "sd_rdbuf", rdbuf)
            r0 = sd_stats.read_stats(b, syms, "sd_rd_stats")
            w0 = sd_stats.read_stats(b, syms, "sd_wr_stats")
            t0 = time.time()
            print(f"[{run}] engine {t0 - t_boot:.1f} s after the restart ({before} reads before the switches)",
                  flush=True)
            todo = list(press)
            big, t_big = r0["hist"]["<64K"], []      # 16 KB reads (a pack copied to the flash): when
            while time.time() - t0 < args.seconds:
                if todo and time.time() - t0 >= todo[0][0]:
                    b.write_uint32(sonda.REMOTO, todo.pop(0)[1])
                    time.sleep(0.4)
                    b.write_uint32(sonda.REMOTO, 0)
                time.sleep(0.5)
                n = sd_stats.read_stats(b, syms, "sd_rd_stats")["hist"]["<64K"]
                if n != big:
                    t_big = t_big[:1] + [time.time()] if t_big else [time.time()]
                    big = n
            r1 = sd_stats.read_stats(b, syms, "sd_rd_stats")
            w1 = sd_stats.read_stats(b, syms, "sd_wr_stats")
            v = (sd_stats.get_var(b, syms, "sd_onecmd"), sd_stats.get_var(b, syms, "sd_rdbuf"))
            print(f"  switches {v}; in {args.seconds:.0f} s:", flush=True)
            print("  read: ", sd_stats.describe(delta(r0, r1), args.mhz), flush=True)
            print("  write:", sd_stats.describe(delta(w0, w1), args.mhz), flush=True)
            if len(t_big) == 2:
                print(f"  16-64 KB reads from {t_big[0] - t0:.1f} s to {t_big[1] - t0:.1f} s"
                      f" ({t_big[1] - t_big[0]:.1f} s, +-0.5 s)", flush=True)
            if log_ok:
                lines = [l for l in (read_log(b, fsyms, 16384) or "").splitlines() if "ScummVM" in l or "sci" in l]
                print("\n".join("  | " + l for l in lines[-12:]), flush=True)
            else:
                print("  (the firmware running is not --fw: no log)", flush=True)
        finally:
            sonda.cierra(b)


if __name__ == "__main__":
    main()
