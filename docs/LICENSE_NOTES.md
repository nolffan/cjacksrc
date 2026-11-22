# What is whose

Contract J.A.C.K.'s source was never released. What is here is either
Monolith Productions' code from the sources it did release (NOLF2's game
code, the LithTech Jupiter engine), brought to what the retail Contract
J.A.C.K. binaries are, or reconstructed from those binaries -- Monolith's
code in substance either way.

| Path | Whose | Terms |
|---|---|---|
| `src/Engine/sdk/`, `src/libs/` | **Monolith Productions**: the LithTech Jupiter SDK headers and Monolith's shared libraries, as the *No One Lives Forever 2* source code release (version 1.3) carries them (by way of nolf2src), changed where Contract J.A.C.K. differs | Monolith's terms for that release; `src/Engine/sdk/Legal.txt` is its legal notice. Work out those terms before distributing anything built from it. |
| `src/Engine/snddrv/`, `src/libs/ltmem/` | nolf2src's reconstruction of NOLF2's sound driver `SndDrv.dll` (and of what it links of `ltmem`), brought to Contract J.A.C.K.'s: **Monolith Productions'** code in substance. `eax.h` and `eaxguid/` restate what the driver uses of **Creative Labs'** EAX 2.0 interface | as Monolith's code above |
| `src/Engine/ltmsg/` | `ltmsg.rc` is a reconstruction of the retail `ltmsg.dll`'s resources (Monolith's engine messages, the same as NOLF2's) | as Monolith's code above |
| `src/Game/Libs/GameSpy/*.cpp`, `*.h` | **Monolith Productions**' `Game\Libs\GameSpy`, the wrapper `GameSpy.dll` is: no source of it was ever released; reconstructed from the retail `GameSpy.dll` (1.1) so that it compiles back to it. `WinSync.h` is Monolith's synchronisation classes from the LithTech Jupiter tree (`runtime/shared/src/sys/win/winsync.h`), which the retail code shows the wrapper used | as Monolith's code above |
| `src/Game/Libs/GameSpy/GameSpySDK/` | **GameSpy Industries / IGN Entertainment**: the GameSpy SDK's C source as IGN released it in 2011 under a BSD licence, from the snapshot mirrored at github.com/nitrocaster/GameSpy (commit `d1deb2d1a951`; serverbrowsing 2.07.00, December 2007). Only the modules `GameSpy.dll` links are kept, each with its `changelog.txt`; they are rolled back toward the July-October 2003 versions the retail image was built from, and the 2007 `common/` layer is replaced by a 2003-style `nonport.h`/`nonport.c`, written for this project | the three-clause BSD licence in `GameSpySDK/LICENSE.txt` (copyright IGN Entertainment, 2011): keep the notice with the source and reproduce it with binaries |
| `src/Game/Libs/WONAPI/` | the part of **WON**'s client library (WONAPI, as Monolith's tree had it in `Game\Libs\WONAPI`) that `GameSpy.dll` links for its CD key check (`WONAPI::CDKey`, `CRC16`, `ByteBuffer`), written for this project from the retail image; WONAPI's own source is not in this repository | written for this project; no licence is declared |
| `src/Game/Launcher/`, `src/Game/ServerApp/` | **Monolith Productions**: NOLF2's launcher and dedicated server (its source release's `Launcher` and `ServerApp`), brought to Contract J.A.C.K.'s retail `ContractJack.exe` and `ContractJackServer.exe` (1.1); their resource scripts restate the retail images' dialogs, strings and version resources. Their art -- the launcher's bitmaps, sounds, icon and cursor, the server's icons and splash screen -- is the retail art, in `assets/art/` (below) | as Monolith's code above |
| `src/cjacksrc/` (but `mp3/minimp3/`), `build/`, `docker/`, `Makefile`, the documentation, `progress/` | written for this project (much of it adapted from nolfsrc and nolf2src) | no licence is declared |
| `src/modern/binkw32/` | written for this project: the modern build's Bink player (nolf2src's, itself adapted from nolfsrc's) | no licence is declared |
| `src/cjacksrc/mp3/minimp3/` | **minimp3** (github.com/lieff/minimp3, commit `ea99364f61c1`), the modern build's MP3 decoder, compiled into its `SndDrv.dll`. One change: the `<stdint.h>` types defined for Visual C++ .NET 2003, which has no `<stdint.h>` (marked in the file) | CC0 1.0 (public domain dedication), `minimp3/LICENSE` |
| `ext/ffmpeg` (submodule) | **FFmpeg**, upstream at github.com/FFmpeg/FFmpeg, pinned to n8.1.3 | LGPL-2.1-or-later as the modern build configures it (no GPL or non-free parts enabled); see its `LICENSE.md` |
| `ext/toolchains/` (submodule) | the compilers, assembled from public copies of the original media | see `ext/toolchains/README.md` |
| `ext/tools/` (submodule) | the reconstruction tools, written for these projects | see `ext/tools/README.md` |
| `ext/lithtools/` (submodule) | the LithTech development tools rebuilt for these projects; only its `lithrez` is built here, to pack `assets/rez/` | see `ext/lithtools/README.md` |
| `assets/rez/` | **Monolith Productions / Vivendi Universal Games**: the data of the free English 1.1 update (`contractjack_update_en_10_11.exe`), unchanged (`assets/README.md`) | the publishers'; included because the update was distributed freely for anyone to download |
| `assets/art/` | **Monolith Productions / Vivendi Universal Games**: the art that the retail launcher and dedicated server (1.1) carry in their resources, unchanged: the launcher's 76 bitmaps, 8 sounds, icon and cursor, and the server's splash bitmap and two icons (`assets/README.md`). Our `ContractJack.exe` and `ContractJackServer.exe` are compiled with it, as the retail ones are | the publishers'. It is committed so that a build without the retail game (the CI build) makes the same binaries as one with it; it is in every public archive anyway, compiled into the two programs |
| `build/retail-files.txt`, `build/retail-ranges.txt` | written for this project: metadata of the retail game (file names, sizes, SHA-256 values, byte offsets on the discs), no game data | no licence is declared |

The game code (`src/Game/`, from NOLF2's source release) and the engine
(`src/Engine/runtime/`, from the LithTech Jupiter engine source) are being
brought in by the packages of `docs/PLAN.md`; each adds its row here when
it lands.

What a build puts in a game directory, by origin (`MANIFEST.txt` in the
directory lists every file; `build/retailextract.py audit` every binary):

| | Whose | From |
|---|---|---|
| everything built (`MANIFEST.txt`: `built`) | built here from the source above | `src/` |
| the game data: `.rez` archives, movies, configs | Monolith Productions / Vivendi Universal Games | the retail game (the retail game DLLs inside the archives are zeroed) |
| `cjacksrc.rez` (`MANIFEST.txt`: `asset`) | Monolith Productions / Vivendi Universal Games: the free 1.1 update's data | `assets/rez/`, packed by lithrez |
| `binkw32.dll` (Bink), the Microsoft C++ and MFC 7.1 runtime DLLs | RAD Game Tools, Microsoft | the retail game |
| `binkw32.dll` in the modern build | built here: our player (`src/modern/binkw32/`) statically linked with FFmpeg (LGPL-2.1-or-later) | `build/ext.sh`, from `ext/ffmpeg` |
| `SndDrv.dll` in the modern build | built here as above, with minimp3 (CC0) compiled in | `src/Engine/snddrv/`, `src/cjacksrc/mp3/` |
| the art inside the built `ContractJack.exe` and `ContractJackServer.exe` (their bitmap, wave, icon and cursor resources) | Monolith Productions / Vivendi Universal Games | `assets/art/`, taken unchanged out of the retail images of the two programs (`build/appres.py`) |

The modern build's `binkw32.dll` is FFmpeg (LGPL-2.1-or-later), statically
linked with our player. The LGPL asks that whoever receives it can rebuild
it against a modified FFmpeg, which `build/ext.sh` and the source here
allow.

## The archives

Each game directory is packaged twice (`build/package.sh`; `BUILDING.md`).
This says what each holds; it is not legal advice and grants nothing.

**`<directory>-private.tar.gz`** is the whole game directory, the retail
game's data and the third-party runtime included. Those are Monolith
Productions' and Vivendi Universal Games', RAD Game Tools' and Microsoft's,
under the terms the retail game came with: the private archive is for your
own machines, and for others developing on the build who have the game, not
for handing out.

**`<directory>-public.tar.gz`** holds only what the build made and the
project's own files: the binaries built here (`.pdb` and `.map` too, for
the debug builds; in the modern builds, our `binkw32.dll`, FFmpeg's code
under the LGPL-2.1-or-later, whose source is `src/modern/binkw32/` and
`ext/ffmpeg`, rebuilt by `build/ext.sh`, and `SndDrv.dll` with minimp3, CC0),
`linux-install.sh`, `windows-install.bat`, `mac-install.command`,
`cjackcmds.txt`, `MANIFEST.txt` and `SHA256SUMS`, and `cjacksrc.rez`, the
free 1.1 update's data (above). It has no `.rez` archive of the discs, no
movie, setting or profile of the retail game, no RAD Bink and no Microsoft
runtime DLL. The launcher and the dedicated server built here carry the
retail game's art in their resources (`assets/art/`), as the retail
programs do. The install scripts copy the rest from the player's own disc
images of Contract J.A.C.K. (the European or the USA release) into the
directory, on the player's machine; nothing of them is in the archive, and
the scripts carry no InstallShield or Microsoft code (they inflate with
python3's zlib, .NET's DeflateStream or Perl's Compress::Raw::Zlib). So the public archive
is the one meant for other people -- but its binaries are built from
Monolith's code, whose terms no licence here overrides: work them out
before distributing it. The GitHub Actions workflow
(`.github/workflows/ci.yml`) makes only public archives, and it has no
retail data: it builds without the retail game (`BUILDING.md`, "The CI
build").

## The retail data in this repository

The repository holds no game data of the discs. It holds these retail
files, all unchanged:

* `assets/rez/`: the data of the free 1.1 update (4 files, 0.4 MB).
* `assets/art/`: the art of the retail launcher and dedicated server
  (92 files, 5.9 MB).

`build/retail-files.txt` and `build/retail-ranges.txt` hold only metadata
of the retail game. A build with the retail game checks that `assets/`
is the retail game's (`make art-check`).
