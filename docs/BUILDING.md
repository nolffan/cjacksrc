# Building

`make` is the whole build. This file describes what it does, how to run
parts of it by hand, and how the game is packaged.

## What you need

* **Linux with Docker.** The compilers are Win32 programs and run under Wine
  in a container; the host needs nothing else (no Wine, no Python).
* **Your own images of the two discs** of *Contract J.A.C.K.* (Europe), and
  **your copy of the free English 1.1 update**,
  `contractjack_update_en_10_11.exe` (7564402 bytes, SHA-256
  `7511a4a731a5d4eae31c669522c2a97ce1c73c5f72ef832f3db77cb51ef992b6`). The
  build takes the game's data from the discs, and the retail binaries that
  `make progress` compares against from the update. This repository does
  not supply them. Put the three files in `isos/` at the root of the
  checkout, or set `CJACKSRC_ISOS=<directory>` (make mounts that directory
  read-only in the container). The directory must hold the files, not
  symbolic links to files outside it: the container cannot follow those. A
  hard link is good and uses no more disk: `ln <image> isos/`. A disc image
  can be:
  * a `.iso`, 2048-byte sectors (your own rip, for example);
  * a raw `.bin`, 2352-byte MODE1 sectors, with or without its `.cue`;
  * a `.zip` that holds one `.bin` or `.iso` (read in place).

  For example, the redump dumps of the discs are good images:
  `Contract J.A.C.K. (Europe) (Disc 1)` (redump ID 69798) and
  `Contract J.A.C.K. (Europe) (Disc 2)` (redump ID 69799). Any correct copy
  of the discs is good: the build does not check the image as a whole. It
  recognises each disc by its volume label and size, and the update by its
  size and SHA-256, and it checks each file that it installs against
  `build/retail-files.txt`.

  `make retail` (every build runs it) installs the game from them into
  `out/retail/contract-jack-eu-1.1/` the first time, as the discs' setup and
  then the update's setup do (`build/discs.py`; it runs neither).
  `build/retail-files.txt` is the list of the installed files: for each
  one, its size, its SHA-256 and the byte ranges of a disc image or of the
  update that it is read from. It holds no game data. Without the files,
  `make` stops with a message that tells you what to supply. To build
  without them, see "The CI build: without the retail game" below.
* **The submodules**: `git submodule update --init`.
  * `ext/toolchains/`, the compilers: Visual C++ .NET 2003 (13.10.3077, the
    compiler every retail binary names), the DirectX 8.1 SDK, and VC6's
    for the one object of `SndDrv.dll` it built. See `ext/toolchains/README.md`.
  * `ext/tools/`, the reconstruction tools, shared with nolfsrc and nolf2src.
  * `ext/lithtools/` (fetched shallow), for its `lithrez`: `build/lithrez.sh`
    builds it (CMake and Ninja in the build image, without its Qt GUI)
    into `out/lithrez/`, and step 1b packs `assets/rez/` into
    `cjacksrc.rez` with it.
  * `ext/ffmpeg`, for the modern builds only: FFmpeg (n8.1.3, fetched at
    depth 1), which `build/ext.sh` builds, with Zig's C compiler in the
    build image, into the modern build's Bink player, `binkw32.dll`
    (`out/ext/`, about 15 MB of libraries and 100 MB of Zig's cache).
* About 9 GB of disk: 3.4 GB for the docker image, 1.6 GB for the installed
  retail game in `out/retail/`, 1 GB for the two disc images in `isos/`
  (none if they are hard links), and a game directory in `out/` for each
  build (the retail files the build does not change are hard links to
  `out/retail/`), with its build tree, Wine prefix and archives.

## What `make` does

1. Checks the compilers are in `ext/toolchains/` and that `ext/tools/` and
   `ext/lithtools/` are there.
2. Builds the docker image `cjacksrc-build` from `docker/Dockerfile` if
   needed (a few minutes, once).
3. `make retail`, in a container: the first time, installs the retail game
   from your disc images and update into `out/retail/contract-jack-eu-1.1/`
   (`build/discs.py install`, about half a minute); every time, checks the
   installed files against `build/retail-files.txt` (the result is
   remembered in `out/.retail-verified` while the files are unchanged). See
   `build/retail.sh`. `make clean` removes the install with the rest of
   `out/`; the next build installs it again.
4. Runs `build/all.sh` in a throwaway container (`--rm --init`, named
   `cjacksrc-build`), as your user, with the checkout mounted at `/repo`.

`build/all.sh` then:

| Step | What | Output |
|---|---|---|
| 1. resources | the game data from the retail game: the `.rez` archives (the retail game DLLs inside them zeroed), the movies, the shipped `autoexec.cfg` and default profile (`build/retail.py` says which) | `out/cjack-legacy-release/` |
| 1b. assets | the free 1.1 update's data, committed in `assets/rez/` (`assets/README.md`: what its `Update_v1x1.rez` carries besides the game DLLs), packed by lithtools' `lithrez` with a fixed time, so the archive is the same bytes on every build; it loads where the update's archive did, after the discs' archives and before `custom/` | `out/cjack-legacy-release/cjacksrc.rez` |
| 2. third-party runtime | Bink (`binkw32.dll`) and the Microsoft C++ and MFC 7.1 runtime DLLs from the retail game: licensed binaries with no source. The modern builds take only the Microsoft runtime, and our `binkw32.dll` on FFmpeg, which `build/ext.sh` builds from `src/modern/binkw32/` and `ext/ffmpeg` (`MODERN.md` X-1) | `out/cjack-legacy-release/` |
| 2b. checks | `assets/art/` against the retail binaries' resources (`build/appres.py check`), and `assets/rez/` against the retail `Update_v1x1.rez` (`build/retailextract.py assets check`): the committed retail data must be the retail game's (`make art-check` does the same) | |
| 3. compile | `build/compile.sh`: every compile and link, by `build/build.mk`, of every workspace in the tree (`WORKSPACES`: `ltmsg`, `snddrv`, `GameSpy`, the game's `TO2.dsw` with the launcher and the dedicated server, the engine's `Engine.dsw`); first the launcher's and the server's art, which their resource scripts compile, from `assets/art/` (`build/appres.py install`) | `src/*/built/` |
| 4. assemble | the built binaries into the game directory; the game DLLs go in `custom/`, last in the rez stack (`cjackcmds.txt`). A binary whose source is not here yet is left out and named | `out/cjack-legacy-release/` |
| 5. audit | every PE file in the game directory listed with its origin (`MANIFEST.txt`); the build fails if one is unaccounted for, or if a `.rez` archive still holds one | |
| 6. package | the game directory as a compressed tar, whole (`-private`), and without the retail game's files plus the scripts that install them from the player's own disc images (`-public`; below) | `out/cjack-legacy-release-private.tar.gz`, `-public.tar.gz` |

## Other targets

```sh
make progress     # score the build against the retail binaries, function by
                  #   function; fails if a function recorded as byte-identical
                  #   in progress/identical.txt no longer is
make progress-update   # record the score in progress/ and its README.md, and the
                  #   hashes that make progress-ci checks in progress/hashes/
make progress-ci  # the check without the retail game, against progress/hashes/
make ci           # what CI runs: make NODISCS=1, then make progress-ci
make reference    # the retail binaries and their function tables, in out/reference/
make retail-ranges # build/retail-ranges.txt again, from the retail game
make art          # assets/art/ again, from the retail binaries
make art-check    # assets/art/ and assets/rez/ against the retail game
make shell        # a shell in the build container, at /repo
make clean        # remove out/ and every build output in the source tree
make distclean    # clean, and remove the docker image
```

`make progress` scores what the last `make` built (it compiles nothing); the
retail images it compares against are extracted into `out/reference/` the
first time. `progress/README.md` describes the scoring.

For the one-object loop of reconstruction, `build/env.sh` gives `run_cl`,
`run_link`, `run_lib` and `run_rc` (the build's own tools and environment;
`ext/tools/guides/`).

## Variant builds: debug and modern

`make` builds the legacy release game, the only build `make progress` ever
scores. `make debug` (`CJACKSRC_DEBUG`: symbols, logging), `make modern`
(`CJACKSRC_MODERN`: the fixes and features of the modern build) and `make
modern-debug` (both) build the same source with those defines into
`out/cjack-legacy-debug/`, `out/cjack-modern-release/` and
`out/cjack-modern-debug/`. Each is `build/variant.sh <variant>`: the source
is copied into `out/build-<variant>/` and built there by the same
`build/all.sh`, so the release build's outputs are never touched; its
header has the details. The modern builds also build and install our Bink
player (`build/ext.sh`, once, into `out/ext/`). The release build compiles the source with its
`CJACKSRC_MODERN`/`CJACKSRC_DEBUG` blocks resolved away (`ext/tools/releasesrc.py`).

## Archives: private and public

Every game directory is packaged twice by `build/package.sh`:

* `out/<directory>-private.tar.gz` (about 0.8 GB): the whole directory,
  the retail game's data included. For your own machines, and for others
  developing on the build.
* `out/<directory>-public.tar.gz` (about 5 MB): the same without anything that came
  from the discs -- every file `MANIFEST.txt` lists as `data` or
  `THIRD-PARTY`; it keeps `cjacksrc.rez`, the free 1.1 update's data
  (origin `asset`) -- and with three scripts that install those files from
  the player's own disc images of *Contract J.A.C.K.* (the European or the
  USA release): `linux-install.sh`, `windows-install.bat` and
  `mac-install.command` (`build/mkinstall.py`). They check every file they
  write against its SHA-256, so the result is the private archive's
  directory, byte for byte. Its `SHA256SUMS` lists every file of the
  archive (our files only): `sha256sum -c SHA256SUMS` passes right after
  unpacking. Its `RETAIL.sha256` lists the retail files that the scripts
  copy, as their `--prepare` leaves them (but `autoexec.cfg` and
  `Profiles/Default.prf`, which the game rewrites): their `--verify`, or
  `sha256sum -c RETAIL.sha256`, checks them. The one to give to other
  people. `docs/INSTALL.md` is the guide for players, with the manual
  install from an installed game.

`LICENSE_NOTES.md` says what each holds and under whose terms.

Nothing is installed or run from the discs. Contract J.A.C.K.'s setup
stores its files compressed in InstallShield 6 cabinets that span both
discs (`data1.hdr`, `data1.cab` and `data2.cab` on disc 1, `data3.cab` on
disc 2). `build/retail-files.txt` records, for each release, where every
byte the game needs is on the discs (the cabinets lie at other offsets on
the USA discs). `build/mkinstall.py` writes the scripts' list from it and
from `build/retail-ranges.txt` alone: it needs no disc image and no retail
game. A script then needs no InstallShield or ISO 9660 code, only an
inflater: it recognises each image by its size and SHA-256, and copies
each retail file as it is. Then it does what its `--prepare` does: it
reads the directory of each `.rez` archive and writes zeros over the
retail game DLLs in it, found by name. On Linux `python3`'s zlib inflates (bash and
coreutils do the rest); on Windows, PowerShell 5.1's .NET
`DeflateStream`; on a Mac, Perl's `Compress::Raw::Zlib`. An image is a
plain `.iso`, a raw `.bin` (or its `.cue`) or a `.zip` of one, converted to
a temporary `.iso` first.

`build/retail-ranges.txt` is metadata of the retail game, and no game data:
where the retail game DLLs are in the archives, and the SHA-256 of each
such archive after they are zeroed. `make retail-ranges` writes it again
from the retail game. A build with the retail game checks it in step 1.
The scripts do not use its ranges: `build/mkinstall.py` uses it as a
check. The entries that the directory of each archive gives must be at
these ranges, the retail archive in `out/retail/`, zeroed by its
directory, must give the SHA-256 of the list, and each file of a game
directory built with the retail game must be what the scripts write and
`--prepare` leaves. `build/mkinstall.py` also compares the table of
retail files in `docs/INSTALL.md` with its data, and stops if they are
different (`--write-doc` writes the table again).

`CJACKSRC_ARCHIVES` says which archives to write (default `private
public`): `make CJACKSRC_ARCHIVES=public` (or any variant target) writes
only the public one. `IMAGE_BUILD=0` makes the targets use the docker image
as it is instead of building it.

### The CI build: without the retail game

The GitHub Actions workflow `.github/workflows/ci.yml` runs on every push to
`master`, every `v*` tag and every pull request. It has no disc images and
no retail data. It builds the four variants, each in a job of its own named
for the variant, with `CJACKSRC_ARCHIVES=public`:

```sh
make NODISCS=1               # cjack-legacy-release, then make progress-ci
make NODISCS=1 debug         # cjack-legacy-debug
make NODISCS=1 modern        # cjack-modern-release
make NODISCS=1 modern-debug  # cjack-modern-debug
```

Each job uploads its public archive, `out/<name>-public.tar.gz`, as a
workflow artifact. A push to `master` puts the two modern archives on the
pre-release "nightly", and a `v*` tag on a release of that tag (the
workflow's header has the details). The CI never makes a private archive.

`make NODISCS=1 [variant]` (`build/all.sh` with `CJACKSRC_NODISCS=1`)
compiles every binary as `make` does. The binaries are the same as in a
build with the retail game, because the retail art that they are compiled
with is committed (`assets/art/`). These are the differences:

* Steps 1 and 2 copy no game data and no Bink or Microsoft runtime. They
  write only the manifest's rows of those files, from
  `build/retail-files.txt`. The modern build makes its Bink player as
  always.
* Step 2b does not occur: `make progress` and every build with the retail
  game check `assets/art/` and `assets/rez/`.
* The game directory is `out/<name>-nodiscs/`, with `NOT-PLAYABLE.txt` in
  it. It does not play: `linux-run.sh`, `linux-server.sh` and
  `build/playtest.sh` refuse it.
* Step 6 makes only the public archive, `out/<name>-public.tar.gz`. This is
  the playable form. Unpack it and run its install script with your disc
  images.

The public archive is the same as that of a build with the retail game:
the same files, and the same install scripts.

`make progress-ci` is described in `progress/README.md`, "The check without
the retail game". `make ci` runs the legacy release build and that check on
your own machine, also when you have the disc images. The steps of the
workflow are the make targets above, so a run can be done again locally:

```sh
git submodule update --init ext/tools ext/toolchains ext/lithtools ext/ffmpeg
make image                                  # (CI: the image from its layer cache, IMAGE_BUILD=0)
export CJACKSRC_ARCHIVES=public
make NODISCS=1 && make progress-ci
make NODISCS=1 debug && make NODISCS=1 modern && make NODISCS=1 modern-debug
ls out/*-public.tar.gz
```

The job "prepare" writes the docker image's layer cache once, which the
builds only read. The submodules are fetched over HTTPS at depth 1.
