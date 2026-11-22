#!/usr/bin/env python3
"""The install scripts of a game directory's public archive, from metadata only.

  build/mkinstall.py <gamedir> <outdir>

A game directory holds the retail game's data as well as what we built: the
.rez archives (with the retail game DLLs inside them zeroed), the movies,
the shipped autoexec.cfg and default profile, and, as third-party runtime,
RAD's binkw32.dll (legacy builds only) and the Microsoft C++ and MFC 7.1
DLLs (MANIFEST.txt's `data` and `THIRD-PARTY` rows: build/retailextract.py).
The public archive (build/package.sh) leaves all of that out, and three
scripts put it back from the player's own images of the two discs -- the
European or the USA release, as .iso images or as raw .bin/.cue images (or
a .zip of one), which the scripts convert to the .iso first:

  linux-install.sh       bash, coreutils and python3 (its zlib inflates)
  windows-install.bat    cmd running the PowerShell it carries (5.1, as every
                         Windows 10 and 11 has; .NET's DeflateStream inflates)
  mac-install.command    the Perl every Mac has, with its own modules (its
                         Compress::Raw::Zlib inflates), for CrossOver or
                         another Wine

The 1.1 update's data ships with the release (cjacksrc.rez,
assets/README.md), so the scripts ask for the discs only.

This script needs neither the retail game nor a disc image. It writes the
scripts' list from two committed lists: build/retail-files.txt (each retail
file's size and SHA-256, and the byte ranges of the disc images that it is
read from: as it is, or as InstallShield 6 cabinet data) and
build/retail-ranges.txt (the zeroed game DLLs in the archives, and each
archive's SHA-256 after that). The list's format is the one the scripts
read (build/game-scripts/):

  CJACKINSTALL 2
  D <id> <size> <sha256> <name>    a disc image (the .iso)
  R <id> <size>                    its raw .bin (2352-byte sectors)
  S <name> <id>...                 a set of images the game installs from
  V <n> <size> <sha256> <name>     a retail file ...
  W copy|is <id>:<offset>:<length>...
                                   ... and a way to read it from each set
  F <path> <size> <sha256> <flag> <n>
                                   a file of the game directory, made from
                                   retail file <n> by, in order:
  C <length>                       its next bytes, as they are
  Z <length>                       zeros in place of its next bytes
  E                                the end of the file: the script checks
                                   its size and SHA-256 before it moves it
                                   into place

A file's flag is `-`, or `once` for autoexec.cfg and Profiles/Default.prf
(the shipped settings, which the game rewrites: written only if there are
none). A game directory built with the retail game is checked: each file
that the scripts write must be in it as they write it. One built without it
(NODISCS=1: it has NOT-PLAYABLE.txt) has no game data to check, and gives
the same scripts.

Writes <outdir>/linux-install.sh, <outdir>/windows-install.bat,
<outdir>/mac-install.command, <outdir>/disc-files.txt (the game
directory's paths the scripts write: the archive leaves them out) and
<outdir>/disc-sums.txt (the SHA-256 of each of those but the `once` files,
for the archive's SHA256SUMS).
"""
import hashlib
import os
import re
import sys

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ARGS = [os.path.abspath(a) for a in sys.argv[1:]]   # (the import below changes directory)
sys.path.insert(0, os.path.join(REPO, "build"))
import discs as disclist  # noqa: E402
import retailextract as rd  # noqa: E402   (build/retailextract.py)

SCRIPTS = os.path.join(REPO, "build", "game-scripts")
SECTOR = 2048
RAW_SECTOR = 2352
CHUNK = 1 << 20
NODISCS_MARK = "NOT-PLAYABLE.txt"       # build/all.sh, CJACKSRC_NODISCS=1
SETS = [("Europe", ["eu1", "eu2"]), ("USA", ["us1", "us2"])]

# The files the game rewrites, kept as their shipped copies (<name>.retail;
# build/retail.py RETAIL_COPIES), and the live file each starts.
SETTINGS = {"autoexec.cfg.retail": "autoexec.cfg",
            "Default.prf.retail": "Profiles/Default.prf"}


def layout():
    ns = {}
    path = os.path.join(REPO, "build", "retail.py")
    with open(path) as f:
        exec(compile(f.read(), path, "exec"), ns)
    return ns


def sha256(path):
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for b in iter(lambda: f.read(CHUNK), b""):
            h.update(b)
    return h.hexdigest()


def main():
    if len(ARGS) != 2:
        sys.exit(__doc__)
    ns = layout()
    tag, release = ns["INSTALL_TAG"], rd.RELEASE
    marker = f"__{tag}_INSTALL_DATA__"
    game, outdir = ARGS
    nodiscs = os.path.isfile(os.path.join(game, NODISCS_MARK))
    lst = disclist.load()
    files = {f.path: f for f in lst.files}
    zero, zsum = rd.load_ranges()

    # What in the game directory came from the retail game, and from which
    # of its files (build/all.sh's MANIFEST.txt).
    wanted = {}                           # game path -> retail path
    for line in open(os.path.join(game, "MANIFEST.txt")):
        line = line.rstrip("\n")
        if line.startswith("#") or "\t" not in line:
            continue
        frm, rel = line.split("\t", 1)
        m = re.match(r"(data|THIRD-PARTY) ([^:]+):(.+?)( \(.*\))?$", frm)
        if not m:
            continue
        if m.group(2) != release:
            sys.exit(f"mkinstall: {rel} came from {m.group(2)}, not {release}")
        if m.group(3) not in files:
            sys.exit(f"mkinstall: {rel}: {m.group(3)} is not in build/retail-files.txt")
        wanted[rel] = m.group(3)
    if not wanted:
        sys.exit(f"mkinstall: {game}/MANIFEST.txt names no file of the retail game")
    for rel in list(wanted) + list(wanted.values()):
        if re.search(r"[\s\"'`$\\%!]", rel):
            sys.exit(f"mkinstall: {rel}: a name the scripts do not quote")

    # Each retail file, and the ways to read it from each set of discs.
    sources, vlines = {}, []
    for rp in sorted(set(wanted.values()), key=str.lower):
        f = files[rp]
        n = len(sources) + 1
        sources[rp] = n
        vlines.append(f"V {n} {f.size} {f.sha} {rp}")
        for sname, _ids in SETS:
            if sname not in f.ways:
                sys.exit(f"mkinstall: {rp}: no way to read it from the {sname} discs")
            kind, ranges = f.ways[sname]
            vlines.append(f"W {kind} " + " ".join(f"{i}:{o}:{k}" for i, o, k in ranges))

    # Each file of ours: the retail file, with the zeroed ranges.
    records, sums = [], []
    for rel in sorted(wanted, key=str.lower):
        rp = wanted[rel]
        f = files[rp]
        ops, pos = [], 0
        for off, size, _entry in sorted(zero.get(rp, [])):
            if off > pos:
                ops.append(f"C {off - pos}")
            run = size
            if ops and ops[-1].startswith("Z ") and off == pos:     # one run
                run += int(ops.pop()[2:])
            ops.append(f"Z {run}")
            pos = off + size
        if pos < f.size:
            ops.append(f"C {f.size - pos}")
        size, sha = zsum.get(rp, (f.size, f.sha))
        if zero.get(rp) and rp not in zsum:
            sys.exit(f"mkinstall: build/retail-ranges.txt has no ZSUM of {rp}")
        if not nodiscs:
            path = os.path.join(game, rel)
            if not os.path.isfile(path) or os.path.getsize(path) != size or sha256(path) != sha:
                sys.exit(f"mkinstall: {rel} is not what the install scripts write "
                         "(build/retail-files.txt, build/retail-ranges.txt)")
        records.append(f"F {rel} {size} {sha} - {sources[rp]}")
        sums.append(f"{sha}  {rel}")
        records += ops + ["E"]
        if rel in SETTINGS:
            records.append(f"F {SETTINGS[rel]} {size} {sha} once {sources[rp]}")
            records += ops + ["E"]

    data = [f"{tag}INSTALL 2"]
    for name, ids in SETS:
        for i in ids:
            d = lst.discs[i]
            data.append(f"D {i} {d.size} {d.sha} {d.name}")
            data.append(f"R {i} {d.size // SECTOR * RAW_SECTOR}")
    for name, ids in SETS:
        data.append(f"S {name} {' '.join(ids)}")
    data += vlines + records

    os.makedirs(outdir, exist_ok=True)
    body = open(os.path.join(SCRIPTS, "linux-install.sh")).read()
    with open(os.path.join(outdir, "linux-install.sh"), "w", newline="\n") as f:
        f.write(body + marker + "\n" + "\n".join(data) + "\n")
    os.chmod(os.path.join(outdir, "linux-install.sh"), 0o755)

    perl = open(os.path.join(SCRIPTS, "mac-install.command")).read()
    if not perl.endswith("\n__END__\n"):
        sys.exit("mkinstall: mac-install.command must end with __END__ (the list follows it)")
    with open(os.path.join(outdir, "mac-install.command"), "w", newline="\n") as f:
        f.write(perl + marker + "\n" + "\n".join(data) + "\n")
    os.chmod(os.path.join(outdir, "mac-install.command"), 0o755)

    ps = open(os.path.join(SCRIPTS, "windows-install.ps1")).read()
    psm = f"#__{tag}_PS__"
    if not ps.isascii() or psm in ps or marker in ps:
        sys.exit("mkinstall: windows-install.ps1 must be ASCII, without the markers")
    bat = ns["INSTALL_BAT_HEADER"].splitlines() + [psm] + ps.splitlines() + [psm, marker] + data
    with open(os.path.join(outdir, "windows-install.bat"), "w", newline="\r\n") as f:
        f.write("\n".join(bat) + "\n")

    written = sorted(set(wanted) | {SETTINGS[r] for r in SETTINGS if r in wanted}, key=str.lower)
    with open(os.path.join(outdir, "disc-files.txt"), "w") as f:
        f.write("".join(rel + "\n" for rel in written))
    with open(os.path.join(outdir, "disc-sums.txt"), "w", newline="\n") as f:
        f.write("".join(line + "\n" for line in sums))
    print(f"   install scripts: {len(written)} files from {len(sources)} retail files "
          f"on the discs (build/retail-files.txt"
          + (", no game data to check: built without the retail game" if nodiscs else "") + ")")


if __name__ == "__main__":
    main()
