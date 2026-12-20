# Contract J.A.C.K., built from source

*Contract J.A.C.K.* (Monolith, 2003), built from source.

Monolith never released Contract J.A.C.K.'s source, as it did for *No One
Lives Forever 2*. This project reconstructs it: the game code from NOLF2's
source release (Contract J.A.C.K. was built from the same tree,
`C:\proj\to2\source\Game\`, as its binaries' strings show), and the
engine from the LithTech Jupiter engine source (the 2006 distribution of
the same engine line, built with the same compiler), each brought to what
the retail binaries are, function by function. As for
[nolfsrc](https://github.com/nolffan/nolfsrc) and
[nolf2src](https://github.com/nolffan/nolf2src), the aim is two builds:

- **legacy**: Contract J.A.C.K. (Europe) at its last update, 1.1, rebuilt
  so that it compiles back to the retail binaries byte for byte, as far as
  that can be done -- with the compiler Monolith used, Visual C++ .NET 2003
  (13.10.3077), under Wine;
- **modern**: the same source with fixes and new features (`CJACKSRC_MODERN`).

Compiling back to the retail bytes means compiling the retail game's bugs as
well; their fixes go behind `CJACKSRC_MODERN`, into the modern build only, so
the legacy build keeps matching the retail one.

<p align="center">
  <img src="screenshots/00-main-menu.jpg" alt="The main menu" width="49%">
  <img src="screenshots/01-scene-one.jpg" alt="Two gangsters in suits in a room: &quot;Shut your hole before I shovel dirt in it, Marvin.&quot;" width="49%">
  <img src="screenshots/02-shooting.jpg" alt="A gunfight in an apartment, seen over a submachine gun" width="49%">
  <img src="screenshots/03-car.jpg" alt="A blue car in a garage, seen over a submachine gun" width="49%">
  <img src="screenshots/04-malta.jpg" alt="Malta: ruins with broken columns, seen over a pistol" width="49%">
  <img src="screenshots/05-dimitri.jpg" alt="A cut-scene: Dimitri, with an eye patch: &quot;Bravo. You've passed the test.&quot;" width="49%">
  <img src="screenshots/06-damage.jpg" alt="Soldiers in a snowy yard at night; the screen edges are red because the player is hit" width="49%">
  <img src="screenshots/07-machine-gun.jpg" alt="A snowy dock at night with a crane, seen over a submachine gun" width="49%">
</p>

<p align="center"><sub>The modern build at 3840x2160.</sub></p>

Every binary of the game is built from source: the engine (`Lithtech.exe`,
`server.dll`, `SndDrv.dll`, `ltmsg.dll`), the GameSpy services
(`GameSpy.dll`), the launcher and the dedicated server (`ContractJack.exe`,
`ContractJackServer.exe`), and the game itself (`CShell.dll`,
`Object.lto`, `ClientFx.fxd`, `CRes.dll`, `SRes.dll`). The game plays, in
single player and with a client joining the dedicated server.

**No game data of the discs is included.** The repository holds two sets
of retail files, unchanged (`assets/README.md`): the free 1.1 update's
data (`assets/rez/`), and the art that the retail launcher and dedicated
server are compiled with (`assets/art/`), so that a build without the
discs makes the same binaries. The release needs only the player's two
discs.

## Progress

Every function of the retail binaries is written, and most compile to the
retail bytes exactly. What is left is mostly the compiler's choices rather
than the game's logic:

- **near** functions do what the retail ones do, but differ in register
  allocation, instruction order or layout;
- **unplaced** functions (all in the engine) are ours with no retail
  counterpart to pair with: duplicate copies, start-up code and fragments;
- `Lithtech.exe`'s icons and cursors do not yet match the retail resources.

How much of each binary compiles to exactly the bytes of the retail game,
function by function, and how the scoring works:
[`progress/README.md`](progress/README.md). `docs/PLAN.md` has the
history, package by package.

## Build

You need Linux with docker, the submodules, and your own discs:

1. Fetch the submodules: `git submodule update --init`. `ext/toolchains/`
   is the compilers (`ext/toolchains/README.md`); `ext/tools/` is the
   build's helpers and the reconstruction tools; `ext/lithtools/` is our
   LithTech tools, whose `lithrez` packs the 1.1 update's data,
   `assets/rez/`, into `cjacksrc.rez`; `ext/ffmpeg` (FFmpeg n8.1.3) is
   what the modern build's Bink player is built on (`build/ext.sh`).
2. Put your images of the two European discs (redump's `Contract J.A.C.K.
   (Europe) (Disc 1)`, redump ID 69798, and `(Disc 2)`, redump ID 69799,
   or any correct copy of them) and your copy of the free English 1.1
   update, `contractjack_update_en_10_11.exe`, in `isos/` (hard links are
   good), or set `CJACKSRC_ISOS=<directory>`. `make retail`, which every
   build runs, installs the retail game from them into `out/retail/` once
   (`docs/BUILDING.md`, "What you need").
3. Run

```sh
make            # out/cjack-legacy-release/ and its -private / -public .tar.gz
make test       # optional: the game to its main menu under Xvfb and Wine
make modern     # optional: the modern build, in out/cjack-modern-release/
make progress   # optional: score the build against the retail binaries
make NODISCS=1  # the same binaries without the discs (as CI builds), and the public archive
make help       # everything else
```

[`docs/BUILDING.md`](docs/BUILDING.md) explains the build in detail, with
the private and public archives and their install scripts ("Archives:
private and public").

## Play

See [`docs/INSTALL.md`](docs/INSTALL.md): install the public archive, and
play. What the modern build changes is listed in
[`CHANGELOG.md`](CHANGELOG.md), and in detail in
[`docs/MODERN.md`](docs/MODERN.md): widescreen, window and borderless
modes, frame rates up to unlimited, field of view, antialiasing and
anisotropic filtering, controllers through XInput, Bink on FFmpeg, the
speech's MP3 decoded in `SndDrv.dll`, a developer console (the key left
of 1), settings in a file beside the game, and fixes for the retail bugs in
[`docs/RETAIL_BUGS.md`](docs/RETAIL_BUGS.md).
[`docs/VARIABLES.md`](docs/VARIABLES.md) and
[`docs/CONSOLE.md`](docs/CONSOLE.md) list the console variables and
commands.

## Contributing

The remaining work is functions that are written but not yet
byte-identical. `ext/tools/guides/` explains the method. `make progress`
(after `make`) shows where things stand, and fails on a change that breaks
a function that matched before. The CI has no retail game: it builds
without it and checks the build against the hashes that `make
progress-update` records (`make ci`; `progress/README.md` and
`docs/BUILDING.md`, "The CI build"). It cannot find new matches, so run
`make progress-update` with your discs before you send a change.
[`docs/LICENSE_NOTES.md`](docs/LICENSE_NOTES.md) gives the sources of the
code, and their owners.

## Credits

This project uses the work of others:

- **Monolith Productions**, for *Contract J.A.C.K.* and for the source
  code of *No One Lives Forever 2* (version 1.3), from which `src/Game/`
  starts; and, with LithTech, Inc. (later Touchdown Entertainment), for the
  LithTech Jupiter engine, from which `src/Engine/` starts
  ([`docs/LICENSE_NOTES.md`](docs/LICENSE_NOTES.md)).
- **[nolfsrc](https://github.com/nolffan/nolfsrc)** and
  **[nolf2src](https://github.com/nolffan/nolf2src)**, the same project
  for the two *No One Lives Forever* games: the method, the tools, the
  Bink player, and many of the modern build's designs.
- **GameSpy Industries / IGN Entertainment**, for the GameSpy SDK, which
  IGN released in 2011 under a BSD licence. `GameSpy.dll` is built on it.
- **FFmpeg** (<https://ffmpeg.org>), on which the modern build's Bink
  player is built.
- **Wine**, which runs the game on Linux.
- **redump.org**, for the verified disc images that the install scripts
  check.
