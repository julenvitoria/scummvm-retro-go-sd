#!/usr/bin/env python3
"""
gwemu (tier 2) check of src/sd_onecmd.c: one card command per read.

Builds an SD image with the firmware's sd_content, out/scummvm.bin, the ONE
engine image a game needs, /roms/scummvm/<id>.scummvm and the game in
/scummvm/<id>/, preselects it in /CONFIG, boots gwemu and lets it run. Then:

  - the ScummVM lines of retro-go's log (what was copied, what failed);
  - the engine image's sd_rd_stats/sd_wr_stats: calls, how many went whole
    (one command), bytes, and the size histogram;
  - with --flash-check, every game file the log says was copied to the flash
    is looked for, byte for byte, in the external flash gwemu leaves behind.

gwemu does NOT model timing: the times it prints say nothing about the
console. What this proves is that the reads arrive intact and the game runs.
Run it twice, the second time with a build where SD_ONECMD=0
(make DIAG=-DSD_ONECMD=0), and compare.

The gwemu side comes from a DosAT checkout (julenvitoria/dosat-retro-go-sd,
scripts/common: target.py, sdcard.py, retrogo_config.py, rglog.py): --dosat.
Scratch goes to build/gwemu-test/ and is deleted at the end (--keep keeps it).

    python3 tools/test/gwemu_sd_onecmd.py --fw <firmware build> \\
        --game /path/to/lure --id lure --engine lure --flash-check
"""
import argparse
import atexit
import fnmatch
import os
import re
import shutil
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, HERE)
import sd_stats  # noqa: E402 (tools/test/sd_stats.py: the console measurements' own calls)


def nm(elf):
    import subprocess
    out = subprocess.run(["arm-none-eabi-nm", elf], capture_output=True, text=True).stdout
    syms = {}
    for line in out.splitlines():
        p = line.split()
        if len(p) == 3:
            try:
                syms[p[2]] = int(p[0], 16)
            except ValueError:
                pass
    return syms


HIST = ("<1K", "<4K", "<16K", "<64K", "<256K", ">=256K")


def stats(b, syms, name):
    a = syms.get(name)
    if a is None:
        return f"{name}: not in the ELF"
    w = [b.read_uint32(a + 4 * i) for i in range(11)]
    calls, whole, lo, hi, cyc = w[:5]
    hist = ", ".join(f"{h} {n}" for h, n in zip(HIST, w[5:]) if n)
    return (f"{name}: {calls} calls, {whole} whole, {(hi << 32 | lo) / 1048576:.1f} MB"
            f" [{hist}]")


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--dosat", default=os.path.expanduser("~/DosAT-retro-go-sd"))
    ap.add_argument("--fw", required=True, help="firmware dir (qemu_bank1.bin, qemu_bank2.bin, "
                    "extflash.bin; gw_retro_go.elf if there is one): a firmware build, with "
                    "sd_content beside it, or a copy of the console's (DosAT's "
                    "build/run/nucleos-comun/fw-consola: sd/ inside, no ELF; linked for bank 2, "
                    "but booted from bank 1, whose vectors jump there: booting bank 2 directly "
                    "died before the core in 6 runs of 25)")
    ap.add_argument("--game", required=True, help="the game's folder on the PC")
    ap.add_argument("--id", required=True, help="the ScummVM game id (the .scummvm file's text)")
    ap.add_argument("--engine", required=True, help="the engine image, out/scummvm/<engine>.svm")
    ap.add_argument("--image", metavar="SVM", help="another engine image than out/scummvm/<engine>.svm "
                    "(with --elf: its ELF), e.g. a copy of a build with SD_ONECMD=0")
    ap.add_argument("--elf", metavar="ELF", help="the ELF of --image")
    ap.add_argument("--seconds", type=int, default=150, help="how long to let it run")
    ap.add_argument("--flash-check", action="store_true")
    ap.add_argument("--keep", action="store_true")
    ap.add_argument("--skip", action="append", default=[], metavar="GLOB",
                    help="leave the game's files matching GLOB off the card (e.g. '*.gwpack', "
                    "to make the game build its pack); may be given more than once")
    ap.add_argument("--until", metavar="REGEX",
                    help="stop as soon as the log matches REGEX (still at most --seconds)")
    ap.add_argument("--set", action="append", default=[], metavar="VAR=N",
                    help="once the engine is up, set sd_onecmd or sd_rdbuf in it through "
                    "tools/test/sd_stats.py (the same call the console measurements use)")
    ap.add_argument("--pull", action="append", default=[], metavar="CARD=LOCAL",
                    help="after the run, copy CARD (path on the card) to LOCAL on the PC")
    args = ap.parse_args()

    sys.path.insert(0, os.path.abspath(args.dosat))
    from scripts.common.sdcard import QemuSDCardManager, create_image, push_tree
    from scripts.common.retrogo_config import build as build_config, rom_path
    from scripts.common.target import GwemuTarget, Image
    from scripts.common.rglog import firmware_symbols, read_log

    fw = os.path.abspath(args.fw)
    work = os.path.join(REPO, "build", "gwemu-test" + os.environ.get("GWEMU_TEST_TAG", ""))
    shutil.rmtree(work, ignore_errors=True)
    os.makedirs(work)
    if not args.keep:
        atexit.register(shutil.rmtree, work, True)

    out = os.path.join(REPO, "out")
    svm = args.image or os.path.join(out, "scummvm", args.engine + ".svm")
    eng_elf = args.elf or os.path.join(REPO, "build", "arm", "eng", args.engine, "scummvm.elf")
    for f in (os.path.join(out, "scummvm.bin"), svm, eng_elf):
        if not os.path.exists(f):
            sys.exit(f"missing {f}: build first (make)")
    def expected_out(text):
        # "cannot open" a file left off the card with --skip is what was asked for
        return "\n".join(l for l in text.splitlines()
                         if not (args.skip and re.search(r"cannot open (\S+)", l)
                                 and skipped(re.search(r"cannot open (\S+)", l).group(1).rsplit("/", 1)[-1])))

    def skipped(name):
        return any(fnmatch.fnmatch(name.lower(), g.lower()) for g in args.skip)
    game_bytes = sum(os.path.getsize(os.path.join(r, f))
                     for r, _, fs in os.walk(args.game) for f in fs if not skipped(f))

    # The card.
    sd = os.path.join(work, "sd.img")
    # gwemu takes only a power-of-2 card size (128 MB, 256 MB, 1 GB...)
    need_mb = max(128, game_bytes // 1048576 + 96)
    create_image(sd, size_mb=1 << (need_mb - 1).bit_length())
    m = QemuSDCardManager(sd)
    fw_sd = os.path.join(os.path.dirname(fw), "sd_content")
    if not os.path.isdir(fw_sd):
        fw_sd = os.path.join(fw, "sd")          # fw-consola: the firmware's lang/ and fonts/
    push_tree(m, fw_sd)
    for d in ("cores", "cores/scummvm", "roms", "roms/scummvm", "scummvm",
              f"scummvm/{args.id}", "data"):
        m.mkdir(d)
    m.push_file(os.path.join(out, "scummvm.bin"), "cores/scummvm.bin")
    m.push_file(svm, f"cores/scummvm/{args.engine}.svm")
    for f in os.listdir(os.path.join(out, "scummvm")):
        if f.endswith(".dat") or f == "engines.txt":
            m.push_file(os.path.join(out, "scummvm", f), f"cores/scummvm/{f}")
    push_tree_to = f"scummvm/{args.id}"
    for root, dirs, files in os.walk(args.game):
        rel = os.path.relpath(root, args.game)
        rd = push_tree_to if rel == "." else push_tree_to + "/" + rel.replace(os.sep, "/")
        m.mkdir(rd)
        for f in sorted(files):
            if skipped(f):
                print(f"[SD image] {f}: left off (--skip)")
                continue
            m.push_file(os.path.join(root, f), f"{rd}/{f}")
    rom = os.path.join(work, f"{args.id}.scummvm")
    with open(rom, "w") as fh:
        fh.write(args.id)
    m.push_file(rom, f"roms/scummvm/{args.id}.scummvm")
    cfg = os.path.join(work, "CONFIG")
    with open(cfg, "wb") as fh:
        fh.write(build_config(startup_file=rom_path("scummvm", f"{args.id}.scummvm")))
    m.push_file(cfg, "CONFIG")

    # The run: no quit in the timeline, the script stops gwemu.
    tl = os.path.join(work, "boot.tl")
    with open(tl, "w") as fh:
        fh.write("4.0  press a\n5.0  press a\n")
    # Without the firmware's ELF (fw-consola has none) the log is found in RAM by its first
    # line, "Log started." (a QMP pmemsave of the AXI SRAM, DTCM and AHB SRAM).
    fw_elf = os.path.join(fw, "gw_retro_go.elf")
    fsyms = firmware_symbols(fw_elf) if os.path.exists(fw_elf) else {}

    def ram_log(t):
        data = b""
        for a, n in ((0x20000000, 0x20000), (0x24000000, 0x100000), (0x30000000, 0x20000)):
            f = os.path.join(t.tmpdir, "ram.bin")
            t.qmp._cmd("pmemsave", val=a, size=n, filename=f)
            with open(f, "rb") as fh:
                data += fh.read()
        k = data.find(b"Log started.")
        if k >= 0:
            return data[k:k + 65536].split(b"\0")[0].decode("latin1")
        # rc2's log is a ring of 4096 bytes at 0x30000008, its count at 0x30000004: once it has
        # wrapped, "Log started." is gone and the oldest byte is at count % 4096
        n = int.from_bytes(data[0x140004:0x140008], "little")   # (0x30000000 is at 0x140000)
        ring = data[0x140008:0x140008 + 4096]
        if n <= 4096:
            return ring[:n].decode("latin1")
        return (ring[n % 4096:] + ring[:n % 4096]).decode("latin1")

    def get_log(t, b):
        return read_log(b, fsyms, 65536) if fsyms else ram_log(t)
    esyms = nm(eng_elf)
    t = GwemuTarget(Image(bank1=os.path.join(fw, "qemu_bank1.bin"),
                          bank2=os.path.join(fw, "qemu_bank2.bin"),
                          extflash=os.path.join(fw, "extflash.bin"),
                          sdcard=sd, elf=eng_elf, intflash_bank=1),
                    timeline=tl, keep_temp=args.keep)
    flash = os.path.join(work, "extflash.out")
    if args.flash_check:
        t.flash_out = flash
    if args.pull:
        t.card_out = sd             # gwemu writes to its own copy of the card, deleted at stop()
    log = ""
    try:
        t.start()
        b = t.backend
        pending = [(k, int(v, 0)) for k, _, v in (a.partition("=") for a in args.set)]
        t0 = time.time()
        while time.time() - t0 < args.seconds:
            time.sleep(5)
            log = get_log(t, b) or log
            if re.search(r"ScummVM: .*(error|cannot|no room)", expected_out(log), re.I):
                break
            if pending and "ScummVM: version" in log:
                for k, v in pending:
                    print(f"[run] {k} = {sd_stats.set_var(b, esyms, k, v)} (after "
                          f"{time.time() - t0:.0f} s)")
                pending = []
            if args.until and re.search(args.until, log):
                print(f"[run] log matched --until after {time.time() - t0:.0f} s")
                break
        log = get_log(t, b) or log
        on = sd_stats.get_var(b, esyms, "sd_onecmd") if "sd_onecmd" in esyms else None
        rdbuf = sd_stats.get_var(b, esyms, "sd_rdbuf") if "sd_rdbuf" in esyms else None
        rd = stats(b, esyms, "sd_rd_stats")
        wr = stats(b, esyms, "sd_wr_stats")
    finally:
        t.stop()
    for spec in args.pull:
        card, local = spec.split("=", 1)
        import subprocess
        r = subprocess.run(["mcopy", "-i", m.spec, "-n", "-o", f"::{card.lstrip('/')}", local],
                           capture_output=True, text=True)
        print(f"[SD image] ::{card} -> {local}" + (f" FAILED: {r.stderr.strip()}" if r.returncode else ""))

    lines = [l for l in log.splitlines() if "ScummVM" in l]
    tail = log.splitlines()
    i = max((k for k, l in enumerate(tail) if "ScummVM loader" in l), default=0)
    print("\n".join("  | " + l for l in tail[i:][-60:]))
    print(f"sd_onecmd = {on}, sd_rdbuf = {rdbuf}")
    print(rd)
    print(wr)
    ok = bool(lines) and not any(re.search(r"cannot open|error|stopped \(exit|assert|abort", l, re.I)
                                 for l in expected_out("\n".join(tail[i:])).splitlines())

    if args.flash_check:
        copied = re.findall(r"ScummVM: copying (\S+) to the flash", log)
        if not copied:
            print("FAIL: no file was copied to the flash in the time given")
            ok = False
        with open(flash, "rb") as fh:
            img = fh.read()
        for p in copied:
            local = os.path.join(args.game, os.path.relpath(p, f"/scummvm/{args.id}"))
            if not os.path.exists(local):
                print(f"  ? {p}: not found on the PC as {local}")
                continue
            data = open(local, "rb").read()
            at = img.find(data[:4096])
            good = at >= 0 and img[at:at + len(data)] == data
            # A copy cut short by --seconds is not a failure of the reads.
            print(f"  {'ok  ' if good else 'DIFF'} {p} ({len(data)} B)"
                  + (f" at flash +0x{at:x}" if at >= 0 else " not found"))
            if not good and p == copied[-1] and not re.search(
                    r"copied 100%", log.split(f"copying {p}")[-1]):
                print("       (the last copy had not finished)")
                continue
            ok = ok and good
    print("PASS" if ok else "FAIL")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
