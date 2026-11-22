#!/usr/bin/env python3
"""ext/tools/retailextract.py for this project, with or without the retail game.

  build/retailextract.py resources  <retaildir>|- <gamedir>
  build/retailextract.py thirdparty <retaildir>|- <gamedir> [open]
  build/retailextract.py ranges write|check <retaildir>
                                    build/retail-ranges.txt, from the retail game
  build/retailextract.py assets check <retaildir>
                                    assets/rez/ against the retail Update_v1x1.rez
  build/retailextract.py <any other command of ext/tools/retailextract.py>

The steps are those of ext/tools/retailextract.py (its header), with the
layout of build/retail.py. This file adds three things:

- <retaildir> "-" means no retail game (NODISCS=1, build/all.sh): then
  `resources` and `thirdparty` copy nothing and write only the manifest's
  rows of the files, the same rows as with the retail game. They know the
  files from build/retail-files.txt.
- `ranges` writes or checks build/retail-ranges.txt: the retail game DLLs
  inside the archives that `resources` zeroes (offset, size), and the
  SHA-256 of each such archive after that. With the retail game,
  `resources` also checks the list. build/mkinstall.py reads it, so the
  install scripts of a public archive are made without the retail game.
- `assets check` fails unless each file of assets/rez/ is the entry of the
  same path in the retail Update_v1x1.rez (assets/README.md).
"""
import hashlib
import os
import sys

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(REPO, "build"))
os.chdir(REPO)                              # (the layout is build/retail.py)
import discs as disclist  # noqa: E402
import importlib.util  # noqa: E402

# (by its path: this file has the same name)
_spec = importlib.util.spec_from_file_location(
    "tools_retailextract", os.path.join(REPO, "ext", "tools", "retailextract.py"))
rx = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(rx)

RELEASE = "contract-jack-eu-1.1"            # the retail game's name (build/retail.sh)
RANGES = os.path.join(REPO, "build", "retail-ranges.txt")
ASSETS = os.path.join(REPO, "assets", "rez")
UPDATE_REZ = "Update_v1x1.rez"

RANGES_HEAD = """\
## Where the retail game's bytes go in a game directory, beyond the files
## that the build copies whole (build/retail-files.txt lists those). This
## list holds no game data: only names, offsets, sizes and SHA-256 values.
## build/retailextract.py writes it from the installed retail game (`make
## retail-ranges`). A build with the retail game checks it. The install
## scripts of a public archive (build/mkinstall.py) use it in place of the
## retail game.
##
## ZERO <archive> <offset> <size> <entry>
##   A retail game DLL in one of the archives: the build writes zeros over
##   its data in the game directory's copy. The offset is in the archive.
## ZSUM <archive> <size> <SHA-256>
##   The game directory's copy of that archive, with those zeros.
## The fields are separated by one TAB.
"""


# --- without the retail game ---------------------------------------------------

class NoRetail(rx.Retail):
    """The retail game as build/retail-files.txt lists it, with no file:
    nothing is copied, and the manifest's rows are the same."""
    def __init__(self):
        self.root, self.name = None, RELEASE
        self.files = [f.path for f in disclist.load().files]

    def copy(self, p, dest):
        pass

    def copy_if_changed(self, p, dest):
        pass

    def link_if_changed(self, p, dest):
        pass


def retail(retaildir):
    return NoRetail() if retaildir == "-" else rx.Retail(retaildir)


def resources_rows(gamedir):
    """`resources` without the retail game: its rows only."""
    os.makedirs(gamedir, exist_ok=True)
    man = rx.Manifest(gamedir)
    r = NoRetail()
    for p in r.files:
        top = p.split("/", 1)[0]
        if top in rx.DATA_DIRS and "/" in p:
            os.makedirs(os.path.join(gamedir, os.path.dirname(p)), exist_ok=True)
            man.add(p, f"data {r.name}:{p}")
    for name, copy in rx.RETAIL_COPIES:
        man.add(copy, f"data {r.name}:{r.find(name)}")
    for name in rx.REZ:
        p = r.find(name)
        man.add(p, f"data {r.name}:{p} (game binaries inside zeroed)")
    man.save()
    print(f"== no retail game: only the manifest's rows of its {len(man.rows)} files")


# --- build/retail-ranges.txt ------------------------------------------------------

def load_ranges(path=RANGES):
    """({archive: [(offset, size, entry)]}, {archive: (size, sha)})"""
    zero, zsum = {}, {}
    for line in open(path, encoding="utf-8"):
        line = line.rstrip("\n")
        if not line or line.startswith("#"):
            continue
        f = line.split("\t")
        if f[0] == "ZERO":
            zero.setdefault(f[1], []).append((int(f[2]), int(f[3]), f[4]))
        elif f[0] == "ZSUM":
            zsum[f[1]] = (int(f[2]), f[3])
        else:
            sys.exit(f"retailextract: {path}: an unknown line: {line[:60]}")
    return zero, zsum


def zeroed_sha(path, zeros):
    """The SHA-256 of a file with the (offset, size) ranges as zeros."""
    h = hashlib.sha256()
    pos = 0
    with open(path, "rb") as f:
        for off, size in sorted(zeros) + [(os.path.getsize(path), 0)]:
            while pos < off:
                b = f.read(min(1 << 20, off - pos))
                h.update(b)
                pos += len(b)
            h.update(bytes(size))
            f.seek(size, 1)
            pos += size
    return h.hexdigest()


def make_ranges(r):
    lines = []
    for name in rx.REZ:
        p = r.find(name)
        hits = rx.rez_pe_entries(str(r.root / p))
        if not hits:
            continue
        for ename, pos, sz in hits:
            lines.append(f"ZERO\t{p}\t{pos}\t{sz}\t{ename}")
        sha = zeroed_sha(r.root / p, [(pos, sz) for _e, pos, sz in hits])
        lines.append(f"ZSUM\t{p}\t{r.size(p)}\t{sha}")
    return RANGES_HEAD + "".join(line + "\n" for line in lines)


def cmd_ranges(mode, retaildir):
    r = rx.Retail(retaildir)
    text = make_ranges(r)
    if mode == "write":
        with open(RANGES, "w") as f:
            f.write(text)
        print(f"== build/retail-ranges.txt written ({text.count(chr(10))} lines)")
    elif not os.path.exists(RANGES) or open(RANGES).read() != text:
        sys.exit("retailextract: build/retail-ranges.txt is not what the retail game gives -- "
                 "write it again: make retail-ranges")
    else:
        print("== build/retail-ranges.txt: as the retail game gives it")


# --- assets/rez/ --------------------------------------------------------------------

def cmd_assets_check(retaildir):
    r = rx.Retail(retaildir)
    rez = rx.Rez(str(r.root / r.find(UPDATE_REZ)))
    entries = {p.lower(): (pos, size) for p, pos, size in rez.walk()}
    bad, n = [], 0
    for root, _dirs, files in os.walk(ASSETS):
        for fn in files:
            full = os.path.join(root, fn)
            rel = os.path.relpath(full, ASSETS).replace(os.sep, "/")
            n += 1
            if rel.lower() not in entries:
                bad.append(f"{rel} (not in {UPDATE_REZ})")
                continue
            pos, size = entries[rel.lower()]
            rez.f.seek(pos)
            if rez.f.read(size) != open(full, "rb").read():
                bad.append(f"{rel} (not the same bytes)")
    rez.f.close()
    if bad:
        sys.exit("retailextract: assets/rez/ is not the 1.1 update's data: " + ", ".join(bad))
    print(f"== assets/rez/: {n} files, each the 1.1 update's {UPDATE_REZ} entry, unchanged")


def main():
    a = sys.argv[1:]
    if a[:1] == ["resources"] and len(a) == 3:
        if a[1] == "-":
            return resources_rows(a[2])
        rx.cmd_resources(a[1], a[2])
        cmd_ranges("check", a[1])
    elif a[:1] == ["thirdparty"] and len(a) in (3, 4):
        if a[1] == "-":
            rx.Retail = lambda _root: NoRetail()
        rx.cmd_thirdparty(a[1], a[2], a[3] if len(a) == 4 else "retail")
    elif a[:1] == ["ranges"] and len(a) == 3 and a[1] in ("write", "check"):
        cmd_ranges(a[1], a[2])
    elif a[:2] == ["assets", "check"] and len(a) == 3:
        cmd_assets_check(a[2])
    else:
        sys.argv = [sys.argv[0]] + a
        rx.main()


if __name__ == "__main__":
    main()
