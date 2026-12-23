#!/usr/bin/env python3
"""The versions of a build, and its release zip.

  versions.py OUT                 the table: the loader's version (SVM_LOADER_VERSION) and the
                                  id of every engine file (the CRC-32 in its footer), which is
                                  what the PAUSE menu shows on the console
  versions.py OUT --zip FILE      also writes the zip to unpack at the root of the SD card:
                                  cores/scummvm.bin, cores/scummvm/<engine>.svm,
                                  cores/scummvm/engines.txt (the loader's table of engines)
                                  and cores/scummvm/LICENSE.txt

OUT is the build's out/ directory. The zip is the same for the same files (fixed dates, sorted).
"""
import time, glob, os, re, struct, sys, zipfile

def license_text(top):
    """The GPL and the notices the parts inside the binaries ask for, in one file."""
    read = lambda *p: open(os.path.join(top, *p), encoding='utf-8').read().strip()
    tlsf = read('src', 'third_party', 'tlsf', 'tlsf.h')
    tlsf = tlsf[tlsf.index('/*') + 2:tlsf.index('*/')].strip().replace('** ', '').replace('**', '')
    line = '\n\n' + '=' * 78 + '\n\n'
    return line.join(['ScummVM for Game & Watch (Retro-Go SD)\n'
                      'Source code: https://github.com/julenvitoria/scummvm-retro-go-sd\n\n'
                      'License: GNU General Public License, version 3 or (at your option) any later\n'
                      'version (below), the license of ScummVM. Some parts have their own license:\n'
                      "see the README's License section and the notices after the GPL.",
                      read('COPYING'), read('sdk', 'LICENSE'), tlsf]) + '\n'

def main():
    out = sys.argv[1]
    here = os.path.dirname(os.path.abspath(__file__))
    hdr = open(os.path.join(here, '..', 'src', 'svm_xip.h')).read()
    loader = int(re.search(r'#define\s+SVM_LOADER_VERSION\s+(\d+)', hdr).group(1))
    files = [(os.path.join(out, 'scummvm.bin'), 'cores/scummvm.bin')]
    rows = [('`/cores/scummvm.bin`', 'loader', 'L%d' % loader, os.path.getsize(files[0][0]))]
    for path in sorted(glob.glob(os.path.join(out, 'scummvm', '*.svm'))):
        data = open(path, 'rb').read()
        magic, image_id = struct.unpack('<I', data[-52:-48])[0], struct.unpack('<I', data[-4:])[0]
        if magic != 0x474E4553:
            sys.exit('%s: not an engine file' % path)
        name = os.path.basename(path)
        files.append((path, 'cores/scummvm/' + name))
        rows.append(('`/cores/scummvm/%s`' % name, name[:-4], '%08X' % image_id, len(data)))
    table = os.path.join(out, 'scummvm', 'engines.txt')
    files.append((table, 'cores/scummvm/engines.txt'))
    for path in sorted(glob.glob(os.path.join(out, 'scummvm', '*.dat'))):
        # ScummVM's engine data files (lure.dat...), copied into a game's folder when it needs one
        name = os.path.basename(path)
        files.append((path, 'cores/scummvm/' + name))
        rows.append(('`/cores/scummvm/%s`' % name, 'ScummVM data', '-', os.path.getsize(path)))
    print('| File | Engine | Version / id | Size |')
    print('|---|---|---|---|')
    for f, e, i, n in rows:
        print('| %s | %s | `%s` | %d KB |' % (f, e, i, (n + 1023) // 1024))
    if '--zip' in sys.argv:
        dest = sys.argv[sys.argv.index('--zip') + 1]
        with zipfile.ZipFile(dest, 'w', zipfile.ZIP_DEFLATED, compresslevel=9) as z:
            for path, arc in files:
                # the file's own time, not a fixed one: the firmware knows a file it has cached
                # in the flash by its path, time and size, so a new build of the same size with
                # the same time ran the OLD copy (sci.svm, v12 -> v13)
                info = zipfile.ZipInfo(arc, time.localtime(os.path.getmtime(path))[:6])
                info.compress_type = zipfile.ZIP_DEFLATED
                info.external_attr = 0o644 << 16
                z.writestr(info, open(path, 'rb').read())
            info = zipfile.ZipInfo('cores/scummvm/LICENSE.txt', time.localtime(os.path.getmtime(files[0][0]))[:6])
            info.compress_type = zipfile.ZIP_DEFLATED
            info.external_attr = 0o644 << 16
            z.writestr(info, license_text(os.path.join(here, '..')))

main()
