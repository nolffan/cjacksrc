#!/usr/bin/env python3
"""Install the retail game from your own disc images and 1.1 update, and check it.

  build/discs.py install <outdir> [file ...]
  build/discs.py verify  <outdir>
  build/discs.py find    [file ...]

The retail game is Contract J.A.C.K. (Europe), on two discs, with the free
English 1.1 update (contractjack_update_en_10_11.exe). No part of it is in
this repository. build/retail-files.txt is the list of its files: for each
file, its size, its SHA-256, and where its bytes are, on which disc or in
the update. This script uses that list and nothing else to install the
game, as the discs' setup and then the update's setup do.

The files are the ones you give on the command line. If you give no files,
the script looks in $CJACKSRC_ISOS, or else in isos/ at the root of the
repository. Each disc image can be:

  .iso   a plain image, 2048-byte sectors (your own rip, for example)
  .bin   a raw image, 2352-byte MODE1 sectors (for example a redump dump)
  .cue   a cue sheet: the .bin it names is used
  .zip   a zip that holds one such .bin or .iso (it is read in place;
         nothing is unpacked to the disk)

The update is the .exe as it was published. The script does not run it.

A disc is recognised by the volume label and the volume size in its file
system, and the update by its size and SHA-256. A disc image does not have
to be identical to a known image: every file that the install writes is
checked against the list (its size and its SHA-256). Thus any correct copy
of the discs works.

Setup stores the files in InstallShield 6 cabinets that span the two discs
(and the update stores its own cabinets in a Microsoft cabinet inside the
.exe). A file in a cabinet is a byte range of a disc image (`copy`), or a
run of chunks, each a 16-bit length and a raw deflate stream (`is`). The
list gives those byte ranges ("W" lines), so this script reads no file
system and no cabinet header. The install scripts of a public archive
(build/game-scripts/, build/mkinstall.py) read the same ranges.

`install` writes every file of the list into <outdir> (the build uses
out/retail/contract-jack-eu-1.1/). A file that is already correct stays.
Each file is written to <name>.part, checked, and then renamed. At the end
the script writes <outdir>/MANIFEST.txt (each file and where it came from,
which build/retailextract.py reads) and <outdir>/.retail-files, a copy of
the list that it installed. `verify` checks every file of <outdir> against
the list: all the files must be there, with the correct size and SHA-256.
Exit status 0 if they are, 1 if not. `find` shows which file is which disc
or the update.

Exit status 3 if a disc image or the update is missing: the message tells
you what to supply.
"""
import hashlib
import os
import struct
import sys
import zipfile
import zlib

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
LIST = os.path.join(REPO, "build", "retail-files.txt")
SECTOR = 2048
RAW_SECTOR = 2352
RAW_HEAD = 16                               # sync (12) + header (4), MODE1
SYNC = b"\x00" + b"\xff" * 10 + b"\x00"
CHUNK = 1 << 20
EXTS = (".iso", ".bin", ".cue", ".zip")
INSTALL_SETS = ("Europe", "update")         # the release the build takes
RELEASE_DISCS = ("eu1", "eu2")


class Disc:
    """One disc image of the list ("D")."""
    def __init__(self, ident, label, blocks, size, sha, redump, name):
        self.id, self.label, self.blocks = ident, label, blocks
        self.size, self.sha, self.redump, self.name = size, sha, redump, name


class File:
    """One file of the install ("F"), and its ways ("W": set -> (kind, ranges))."""
    def __init__(self, path, size, sha):
        self.path, self.size, self.sha = path, size, sha
        self.ways = {}


class List:
    def __init__(self, path=LIST):
        self.discs, self.files = {}, []
        self.update = self.payload = None
        for line in open(path, encoding="utf-8"):
            line = line.rstrip("\n")
            if not line or line.startswith("#"):
                continue
            f = line.split("\t")
            if f[0] == "D":
                self.discs[f[1]] = Disc(f[1], f[2], int(f[3]), int(f[4]), f[5], f[6], f[7])
            elif f[0] == "U":
                self.update = (f[1], int(f[2]), f[3], f[4])
            elif f[0] == "M":
                self.payload = (f[1], f[2], int(f[3]), int(f[4]), f[5])
            elif f[0] == "F":
                self.files.append(File(f[1], int(f[2]), f[3]))
            elif f[0] == "W":
                ranges = []
                for r in f[3].split():
                    ident, off, n = r.split(":")
                    ranges.append((ident, int(off), int(n)))
                self.files[-1].ways[f[1]] = (f[2], ranges)
            else:
                sys.exit(f"discs.py: {path}: an unknown line: {line[:60]}")


def load(path=LIST):
    return List(path)


# --- disc images ------------------------------------------------------------

class Image:
    """The 2048-byte user data of one disc image, read from any of the
    accepted formats. Reads that go forward are cheap in all of them; a
    .zip goes back to the start of its member for a read that goes back."""

    def __init__(self, path):
        self.path, self.label = path, os.path.basename(path)
        self.zip = self.f = None
        src = path
        if path.lower().endswith(".cue"):
            src = self._cue(path)
        if zipfile.is_zipfile(src):
            self.zip = zipfile.ZipFile(src)
            members = [i for i in self.zip.infolist()
                       if i.filename.lower().endswith((".bin", ".iso"))]
            if len(members) != 1:
                raise ValueError("not one .bin or .iso in the zip")
            self.member = members[0]
            self.f = self.zip.open(self.member)
            self.length = self.member.file_size
        else:
            self.f = open(src, "rb")
            self.length = os.path.getsize(src)
        head = self.f.read(len(SYNC))
        self.raw = head == SYNC and self.length % RAW_SECTOR == 0
        self._rewind()

    @staticmethod
    def _cue(path):
        import re
        text = open(path, encoding="latin-1").read()
        m = re.search(r'^\s*FILE\s+"([^"]+)"', text, re.M | re.I)
        if not m or not re.search(r"TRACK\s+01\s+MODE1/(2352|2048)", text, re.I):
            raise ValueError("not a cue sheet of one MODE1 data track")
        return os.path.join(os.path.dirname(path), m.group(1))

    def _rewind(self):
        if self.zip:
            self.f.close()
            self.f = self.zip.open(self.member)
        else:
            self.f.seek(0)
        self.pos = 0

    def _seek(self, raw_off):
        if raw_off < self.pos:
            self._rewind()
        if self.zip:
            while self.pos < raw_off:      # forward: read and drop
                n = len(self.f.read(min(CHUNK, raw_off - self.pos)))
                if not n:
                    raise EOFError
                self.pos += n
        else:
            self.f.seek(raw_off)
            self.pos = raw_off

    def _read(self, n):
        b = self.f.read(n)
        self.pos += len(b)
        return b

    def chunks(self, off, n):
        """The user data bytes off .. off + n, in chunks."""
        if not self.raw:
            self._seek(off)
            while n:
                b = self._read(min(CHUNK, n))
                if not b:
                    raise EOFError
                n -= len(b)
                yield b
            return
        sec, within = divmod(off, SECTOR)
        self._seek(sec * RAW_SECTOR)
        per = CHUNK // SECTOR
        while n:
            buf = self._read(RAW_SECTOR * per)
            if not buf or len(buf) % RAW_SECTOR and len(buf) < RAW_SECTOR:
                raise EOFError
            while len(buf) % RAW_SECTOR:
                more = self._read(RAW_SECTOR - len(buf) % RAW_SECTOR)
                if not more:
                    raise EOFError
                buf += more
            data = b"".join(buf[i + RAW_HEAD:i + RAW_HEAD + SECTOR]
                            for i in range(0, len(buf), RAW_SECTOR))
            data = data[within:within + n]
            within = 0
            n -= len(data)
            yield data

    def read(self, off, n):
        return b"".join(self.chunks(off, n))

    def volume(self):
        """(volume label, volume size in blocks) of its ISO 9660 file system."""
        pvd = self.read(16 * SECTOR, SECTOR)
        if pvd[1:6] != b"CD001" or pvd[0] != 1:
            return None
        return pvd[40:72].decode("ascii", "replace").rstrip(), struct.unpack_from("<I", pvd, 80)[0]


class Memory:
    """Bytes in memory, read as an image is (the update's cabinet)."""
    def __init__(self, data, label):
        self.data, self.label = data, label

    def chunks(self, off, n):
        if off + n > len(self.data):
            raise EOFError
        for i in range(off, off + n, CHUNK):
            yield self.data[i:min(i + CHUNK, off + n)]


def unpack_folder(exe, base):
    """The one folder of the Microsoft cabinet at `base` of `exe`, unpacked
    (MSZIP: deflate blocks, each with the previous one's output as its
    dictionary)."""
    nfolders, _nfiles, flags = struct.unpack_from("<HHH", exe, base + 26)
    if exe[base:base + 4] != b"MSCF" or nfolders != 1 or flags & 4:
        raise ValueError("not the cabinet of the list")
    off, nblocks, kind = struct.unpack_from("<IHH", exe, base + 36)
    if kind & 0xF not in (0, 1):
        raise ValueError("the cabinet is neither MSZIP nor stored")
    p, out, window = base + off, bytearray(), b""
    for _ in range(nblocks):
        _csum, cb, cu = struct.unpack_from("<IHH", exe, p)
        block = exe[p + 8:p + 8 + cb]
        p += 8 + cb
        if kind & 0xF == 0:
            piece = block
        else:
            z = zlib.decompressobj(-15, zdict=window) if window else zlib.decompressobj(-15)
            piece = z.decompress(block[2:]) + z.flush()
        if len(piece) != cu:
            raise ValueError("an MSZIP block of the wrong size")
        out += piece
        window = bytes(piece[-32768:])
    return bytes(out)


def read_ranges(images, ranges):
    for ident, off, n in ranges:
        yield from images[ident].chunks(off, n)


def inflate_chunks(gen):
    """An InstallShield 6 compressed file: chunks of a 16-bit length and a
    raw deflate stream."""
    buf = b""
    while True:
        while len(buf) < 2:
            more = next(gen, None)
            if more is None:
                if buf:
                    raise EOFError
                return
            buf += more
        n, = struct.unpack_from("<H", buf)
        while len(buf) < 2 + n:
            more = next(gen, None)
            if more is None:
                raise EOFError
            buf += more
        z = zlib.decompressobj(-15)
        out = z.decompress(buf[2:2 + n])
        if not z.eof:
            raise ValueError("a chunk is not a whole deflate stream")
        yield out
        buf = buf[2 + n:]


def file_data(images, kind, ranges):
    gen = read_ranges(images, ranges)
    return gen if kind == "copy" else inflate_chunks(gen)


# --- finding the files ----------------------------------------------------------

def candidates(args):
    """The files to look at: the arguments, or the files in $CJACKSRC_ISOS
    or isos/ (and the directories given)."""
    if args:
        out = []
        for a in args:
            if os.path.isdir(a):
                out += candidates_in(a)
            else:
                out.append(a)
        return out
    d = os.environ.get("CJACKSRC_ISOS") or os.path.join(REPO, "isos")
    return candidates_in(d)


def candidates_in(d):
    if not os.path.isdir(d):
        return []
    names = sorted(n for n in os.listdir(d) if n.lower().endswith(EXTS + (".exe",)))
    # .iso first (no conversion), and a .bin before the .cue that names it
    order = {e: i for i, e in enumerate(EXTS + (".exe",))}
    names.sort(key=lambda n: order[os.path.splitext(n)[1].lower()])
    return [os.path.join(d, n) for n in names]


def sha256_file(path):
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for b in iter(lambda: f.read(CHUNK), b""):
            h.update(b)
    return h.hexdigest()


def identify(lst, paths, quiet=False):
    """{id: image} for the discs of the release (RELEASE_DISCS) and the
    update ("pay": its cabinet, unpacked) among `paths`: the first found
    for each."""
    say = (lambda s: None) if quiet else print
    found, seen = {}, set()
    discs = {i: lst.discs[i] for i in RELEASE_DISCS}
    uid, usize, usha, _uname = lst.update
    for p in paths:
        if all(i in found for i in list(discs) + [uid]):
            break
        try:
            real = os.path.realpath(Image._cue(p) if p.lower().endswith(".cue") else p)
        except (OSError, ValueError):
            real = p
        if real in seen:
            continue
        seen.add(real)
        if p.lower().endswith(".exe"):
            if uid in found or os.path.getsize(p) != usize or sha256_file(p) != usha:
                say(f"   {os.path.basename(p)}: not the update")
                continue
            exe = open(p, "rb").read()
            pid, _of, off, psize, psha = lst.payload
            try:
                pay = unpack_folder(exe, off)
            except (ValueError, struct.error) as e:
                say(f"   {os.path.basename(p)}: not read ({e})")
                continue
            if len(pay) != psize or hashlib.sha256(pay).hexdigest() != psha:
                say(f"   {os.path.basename(p)}: its cabinet is not the list's")
                continue
            found[uid] = True
            found[pid] = Memory(pay, os.path.basename(p))
            say(f"   {os.path.basename(p)}: the 1.1 update")
            continue
        try:
            img = Image(p)
            vol = img.volume()
        except (OSError, ValueError, EOFError, zipfile.BadZipFile) as e:
            say(f"   {os.path.basename(p)}: not read ({e})")
            continue
        for i, d in discs.items():
            if i not in found and vol == (d.label, d.blocks):
                found[i] = img
                say(f"   {os.path.basename(p)}: {d.name}")
                break
        else:
            say(f"   {os.path.basename(p)}: not a disc of this release")
    return found


def missing_message(lst, found):
    lines = ["error: the retail game's disc images or its update are missing. Bring your own discs:"]
    for i in RELEASE_DISCS:
        d = lst.discs[i]
        if i not in found:
            lines.append(f"  {d.name} (redump ID {d.redump}; volume label \"{d.label}\")")
    uid, usize, usha, uname = lst.update
    if uid not in found:
        lines.append(f"  the English 1.1 update, {uname} ({usize} bytes, SHA-256 {usha})")
    lines += [
        "Put both disc images of Contract J.A.C.K. (Europe) and the update in isos/",
        "at the root of the repository (a hard link is good: ln <file> isos/), or",
        "set CJACKSRC_ISOS=<directory>. A disc image can be a .iso, a .bin with its",
        ".cue, or a .zip that holds one of them. See docs/BUILDING.md, \"What you need\".",
    ]
    return "\n".join(lines)


# --- install and verify -------------------------------------------------------

def correct(path, f):
    return os.path.isfile(path) and os.path.getsize(path) == f.size and \
        sha256_file(path) == f.sha


def way(f):
    for s in INSTALL_SETS:
        if s in f.ways:
            return s, f.ways[s]
    sys.exit(f"discs.py: {f.path}: no way to read it from the release's discs or update")


def install(outdir, args):
    lst = load()
    found = identify(lst, candidates(args))
    need = list(RELEASE_DISCS) + [lst.update[0]]
    if any(i not in found for i in need):
        print(missing_message(lst, found), file=sys.stderr)
        return 3
    os.makedirs(outdir, exist_ok=True)
    stamp = os.path.join(outdir, ".retail-files")
    if os.path.exists(stamp):
        os.unlink(stamp)                   # not whole until the end
    written = kept = 0
    # in the order of their data, forward through each image (a .zip is
    # read once, but for a file that spans the two discs)
    order = {i: n for n, i in enumerate(RELEASE_DISCS + ("pay",))}
    files = sorted(lst.files, key=lambda f: [(order[i], o) for i, o, _n in way(f)[1][1]])
    origin = {}
    for f in files:
        sname, (kind, ranges) = way(f)
        origin[f.path] = lst.update[3] if sname == "update" else \
            lst.discs[ranges[0][0]].name
        dest = os.path.join(outdir, f.path)
        if correct(dest, f):
            kept += 1
            continue
        os.makedirs(os.path.dirname(dest), exist_ok=True)
        part = dest + ".part"
        h, size = hashlib.sha256(), 0
        try:
            with open(part, "wb") as out:
                for b in file_data(found, kind, ranges):
                    h.update(b)
                    size += len(b)
                    out.write(b)
        except (EOFError, ValueError, zlib.error) as e:
            os.unlink(part)
            print(f"error: {f.path}: cannot read it from {origin[f.path]} ({e or 'it ends too soon'}): "
                  f"the image is not a whole, correct copy", file=sys.stderr)
            return 1
        if size != f.size or h.hexdigest() != f.sha:
            os.unlink(part)
            print(f"error: {f.path} from {origin[f.path]} is not the retail file "
                  f"(SHA-256 {h.hexdigest()}, the list has {f.sha}): the image is not "
                  f"a correct copy", file=sys.stderr)
            return 1
        os.replace(part, dest)
        written += 1
    with open(os.path.join(outdir, "MANIFEST.txt"), "w") as m:
        m.write("# contract-jack-eu-1.1: where each file came from (build/discs.py)\n")
        for p in sorted(origin, key=str.lower):
            m.write(f"{p}\t{origin[p]}\n")
    with open(LIST, "rb") as src, open(stamp, "wb") as out:
        out.write(src.read())
    print(f"   {written} files written, {kept} already correct -> {outdir}")
    return 0


def verify(outdir):
    lst = load()
    bad = []
    for f in lst.files:
        p = os.path.join(outdir, f.path)
        if not os.path.isfile(p):
            bad.append(f"missing  {f.path}")
        elif os.path.getsize(p) != f.size or sha256_file(p) != f.sha:
            bad.append(f"changed  {f.path}")
    for line in bad:
        print(f"   {line}")
    if bad:
        return 1
    print(f"   all {len(lst.files)} files match build/retail-files.txt")
    return 0


def main():
    a = sys.argv[1:]
    if a[:1] == ["install"] and len(a) >= 2:
        return install(a[1], a[2:])
    if a[:1] == ["verify"] and len(a) == 2:
        return verify(a[1])
    if a[:1] == ["find"]:
        lst = load()
        found = identify(lst, candidates(a[1:]))
        if any(i not in found for i in list(RELEASE_DISCS) + [lst.update[0]]):
            print(missing_message(lst, found), file=sys.stderr)
            return 3
        return 0
    sys.exit(__doc__)


if __name__ == "__main__":
    sys.exit(main())
